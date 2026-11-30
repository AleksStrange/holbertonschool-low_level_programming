#include "lists.h"

/**
 * dlistint_len - Returns the number of elements
 * in a doubly linked list of type dlistint_t.
 * @h: Pointer to the head of the doubly linked list.
 *
 * Return: The number of nodes.
 */
size_t dlistint_len(const dlistint_t *h)
{
	size_t num = 0;

	while (h != NULL)
	{
		num++;
		h = h->next;
	}
	return (num);
}
