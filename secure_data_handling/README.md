# Secure Data Handling Lab

Un petit magasin de sessions en mémoire écrit en C, piloté par une interface en ligne de commande. Le code de départ semblait correct mais contenait plusieurs **failles de gestion mémoire aux conséquences de sécurité** (free invalide, fuites, pointeurs pendants, double free, use-after-free). L'objectif du projet était de les trouver et de les corriger en rendant explicites et cohérents **la propriété (ownership), la durée de vie et le nettoyage** de la mémoire.

## Structure du projet

| Fichier | Rôle | Modifié ? |
|---|---|---|
| `main.c` | CLI : lit les commandes sur stdin et appelle l'API du store | Non |
| `store.h` / `store.c` | Store en liste chaînée (`store_t`, `node_t`) : ajout, lecture, suppression, destruction | `store.c` uniquement |
| `session.h` / `session.c` | Objet session (`session_t`) : création, mise à jour des données, destruction | `session.c` uniquement |
| `Makefile` | Compilation avec des options strictes | Non |

### Modèle de données

```
store_t ──► node_t ──► node_t ──► NULL
              │          │
              ▼          ▼
          session_t  session_t
           ├─ id    (tas, appartient à la session)
           └─ data  (tas, appartient à la session)
```

Pour chaque session, il y a 3 blocs alloués sur le tas (`session_t`, `id`, `data`), plus 1 `node_t` qui appartient au store.

## Compilation et exécution

```sh
make          # ou : make re
./secure_store
```

Compilé avec :

```
gcc -std=gnu89 -Wall -Wextra -Werror -pedantic
```

### Commandes du CLI

Une commande par ligne sur l'entrée standard :

| Commande | Sortie |
|---|---|
| `ADD <id> <uid> <data>` | `OK` / `NO` |
| `GET <id>` | `FOUND <id> <uid> <data_len>` / `NOTFOUND` |
| `SET <id> <data>` | `OK` / `NO` |
| `DEL <id>` | `OK` / `NO` |
| `CLEAR` | `OK` |
| `EXIT` | quitte le programme |

## Règles d'ownership

1. **`session_create`** renvoie une session *autonome* : elle possède sa propre copie de `id` et de `data`. Elle ne dépend jamais de la mémoire de l'appelant.
2. **`store_add`** prend la propriété de la session qu'elle reçoit.
   - En cas de réussite, le store en est propriétaire et la détruira plus tard.
   - En cas d'échec (entrées invalides, id en doublon, échec d'allocation du nœud), `store_add` la détruit : rien n'est orphelin.
3. **`store_delete`** retire le nœud de la liste, puis :
   - si `out != NULL` : la propriété est **transférée** à l'appelant, le store ne détruit pas la session ;
   - si `out == NULL` : le store détruit la session.

   Dans les deux cas, le nœud lui-même est libéré par le store.
4. **`store_destroy`** libère tous les nœuds et toutes les sessions, puis met `head = NULL` : le store est vide, réutilisable, et l'appel peut être répété sans danger.

Chaque bloc alloué a un seul propriétaire et est libéré exactement une fois.

## Bugs trouvés et corrigés

### `session.c`

| Fonction | Bug | Correction |
|---|---|---|
| `session_create` | `id` stocké comme le pointeur de l'appelant (qui visait le buffer d'entrée du CLI), puis libéré dans `session_destroy` : free invalide, et l'id changeait quand le buffer était écrasé | Allocation et copie de `id` (`strlen + 1` octets) : la session en est propriétaire |
| `session_create` | Fuite de la session quand l'allocation de `data` échouait | Chaque chemin d'échec libère tout ce qui est déjà alloué |
| `session_create` | `id == NULL` faisait planter la fonction | Refusé avant toute allocation |
| `session_create` | `memcpy` avec une source `NULL` si `data == NULL` | Protégé : aucune donnée n'est stockée dans ce cas |
| `session_set_data` | `s->data = realloc(...)` écrasait le seul pointeur vers l'ancien bloc en cas d'échec (pointeur perdu, fuite) et mettait `data_len = 0` alors que l'opération avait échoué | Pointeur temporaire `tmp`, vérifié avant d'être affecté. En cas d'échec, la session reste inchangée et la fonction renvoie `0` |
| `session_set_data` | `data == NULL` avec `data_len > 0` provoquait un `memcpy` au comportement indéfini | Refusé avant le `realloc` ; le cas « clear » (`data_len == 0`) fonctionne toujours |

### `store.c`

| Fonction | Bug | Correction |
|---|---|---|
| `store_add` | Une session refusée (doublon, entrées invalides, échec de `node_create`) n'était jamais libérée : fuite de 3 blocs par refus | `session_destroy(s)` avant chaque `return 0` d'échec |
| `store_delete` | La session était donnée à l'appelant via `out` **et** détruite : use-after-free et double free possible | `if / else` sur `out` : transférer la propriété *ou* détruire, jamais les deux |
| `store_destroy` | Analysée : déjà correcte (sauvegarde `next` avant `free`, tolère `NULL`, remet `head` à `NULL`) | Aucun changement fonctionnel |

## Validation

Analyse dynamique avec Valgrind sur des scénarios mélangés (insertions, doublons, mises à jour de tailles croissantes et décroissantes, suppressions en tête / au milieu / en queue, ids inexistants, `CLEAR` répétés, `EXIT` avec un store non vide) :

```sh
valgrind --leak-check=full -s ./secure_store < scenario.txt
```

Résultat attendu :

```
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts
```
