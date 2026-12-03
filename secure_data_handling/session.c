#include <stdlib.h>
#include <string.h>
#include "session.h"

session_t *session_create(const char *id, unsigned int uid, const unsigned char *data, size_t data_len)
{
	session_t *s;
	/* Création d'une variable local (idlen) pour éviter
	de calculer deux fois strlen. (Task 1) */
	size_t idlen;

	/* Ajout du la verif de "id == NULL". (task 1) */
	if (id == NULL)
		return (NULL);

	/* Calcule de strlen qu'une seul fois. (task 1) */
	idlen = strlen(id);

	s = (session_t *)malloc(sizeof(*s));
	if (!s)
		return NULL;

	/* s->id = (char *)id; ----> ligne de base,
	Ajout d'un malloc et un memcpy à la place et
	remplacement des strlen(id) par idlen. (task 1) */
	s->id = malloc(sizeof(char) * (idlen + 1));
	if (s->id == NULL)
	{
		free(s);
		return (NULL);
	}
	memcpy(s->id, id, (idlen + 1));
	/* Fin de l'ajout */

	s->uid = uid;
	/* Ajout de la condition "data != NULL". (task 1) */
	if (data_len > 0 && data != NULL) {
		s->data = (unsigned char *)malloc(data_len);
		if (!s->data) {
			/* Ajout des deux prochains free. (task 1) */
			free(s->id);
			free(s);
			return NULL;
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	} else {
		s->data = NULL;
		s->data_len = 0;
	}

	return s;
}

int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (!s)
		return 0;

	if (data_len == 0) {
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return 1;
	}
	/* Verif si data est NULL. (task 2) */
	if (data == NULL)
		return (0);

	tmp = (unsigned char *)realloc(s->data, data_len);
	/* Ajout d'une verification de si realloc reussi
	et du return si il echoue. (task 2). */
	if (tmp == NULL)
		return (0);
	s->data = tmp;
	/* On enleve le if car tmp est déja vérifier plus haut (task 2). */

	/* if (!s->data) {
		s->data_len = 0;
		return 0;
	} */

	memcpy(s->data, data, data_len);
	s->data_len = data_len;
	return 1;
}

void session_destroy(session_t *s)
{
	if (!s)
		return;

	free(s->id);

	free(s->data);
	free(s);
}
