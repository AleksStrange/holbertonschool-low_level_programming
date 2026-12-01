# C - Hash Tables

Ce dossier contient l'implémentation d'une table de hachage en langage C utilisant la résolution des collisions par chaînage (listes chaînées) et l'algorithme de hachage `djb2`.

## Description des fichiers

* **`hash_tables.h`** : Fichier d'en-tête contenant les définitions des structures (`hash_node_t`, `hash_table_t`), les inclusions de bibliothèques standard et tous les prototypes des fonctions du projet.

* **`0-hash_table_create.c`** : Alloue et initialise une nouvelle table de hachage d'une taille donnée.

* **`1-djb2.c`** : Implémente la fonction de hachage `hash_djb2` permettant de transformer une chaîne de caractères en un entier non signé.

* **`2-key_index.c`** : Calcule l'index d'une clé dans le tableau de la table de hachage à partir de `hash_djb2` et de la taille du tableau.

* **`3-hash_table_set.c`** : Ajoute un nouvel élément (paire clé/valeur) dans la table de hachage ou met à jour sa valeur si la clé existe déjà.

* **`4-hash_table_get.c`** : Recherche une clé dans la table de hachage et retourne la valeur associée (ou `NULL` si elle est introuvable).

* **`5-hash_table_print.c`** : Affiche l'ensemble des paires clé/valeur de la table de hachage dans l'ordre du tableau puis des listes chaînées.

* **`6-hash_table_delete.c`** : Supprime la table de hachage et libère proprement toute la mémoire allouée (clés, valeurs, nœuds, tableau et structure).
