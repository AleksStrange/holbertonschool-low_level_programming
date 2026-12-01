#include "hash_tables.h"

/**
 * hash_table_delete - Deletes a hash table.
 * @ht: The hash table.
 */
void hash_table_delete(hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *tmp;
	hash_node_t *next_node;

	if (ht == NULL)
		return;
	if (ht->array != NULL)
	{
		for (i = 0; i < ht->size; i++)
		{
			tmp = ht->array[i];
			while (tmp != NULL)
			{
				next_node = tmp->next;
				free(tmp->key);
				free(tmp->value);
				free(tmp);
				tmp = next_node;
			}
		}
		free(ht->array);
	}
	free(ht);
}
