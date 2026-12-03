#include <stdlib.h>
#include <string.h>
#include "store.h"

void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

static node_t *node_create(session_t *s)
{
	node_t *n = (node_t *)malloc(sizeof(*n));
	if (!n)
		return NULL;
	n->sess = s;
	n->next = NULL;
	return n;
}
/*
 * store_add prend la propriété de s : en cas d'échec (entrées invalides,
 * doublon, échec de node_create), elle détruit s avec session_destroy ;
 * en cas de réussite, s appartient au store, qui le détruira plus tard. (task 3)
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (!st || !s || !s->id)
	{
		session_destroy(s); /* Ajout */
		return 0;
	}

	cur = st->head;
	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s); /* Ajout */
			return 0;
		}
		cur = cur->next;
	}

	n = node_create(s);
	if (!n)
	{
		session_destroy(s); /* Ajout */
		return 0;
	}

	n->next = st->head;
	st->head = n;
	return 1;
}

session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return NULL;

	cur = st->head;
	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0)
			return cur->sess;
		cur = cur->next;
	}
	return NULL;
}

int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

	if (!st || !id)
		return 0;

	prev = NULL;
	cur = st->head;

	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0) {
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;
			/*
			* Si out est non NULL : la propriété de la session est transférée à
			* l'appelant, le store ne la détruit pas (c'est l'appelant qui devra
			* appeler session_destroy).
			* Si out est NULL : personne ne peut la récupérer, le store la détruit. (task 4) */
			if (out != NULL)
				*out = cur->sess;
			else /* Ajout d'un else. */
				session_destroy(cur->sess);
			free(cur);
			return 1;
		}
		prev = cur;
		cur = cur->next;
	}

	return 0;
}
/*
 * store_destroy libère tous les noeuds et toutes les sessions du store,
 * puis remet head à NULL : le store est vide, réutilisable, et l'appeler
 * plusieurs fois est sans danger. (task 5) */
void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (!st)
		return;

	cur = st->head;
	while (cur) {
		next = cur->next;

		session_destroy(cur->sess);

		free(cur);

		cur = next;
	}
	st->head = NULL;
}
