#include "hash_tables.h"

/**
 * key_index - Gives you the index of a key.
 * @key: The key.
 * @size: The size of the array of the hash table.
 *
 * Return: Index at wich the key should be stred in the array.
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	return (hash_djb2(key) % size);
}
