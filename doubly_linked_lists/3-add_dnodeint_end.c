#include "lists.h"

/**
 * add_dnodeint_end - Adds a new node to the end of a dlistint_t list.
 * @head: Pointer to the pointer to the head of the dlistint_t list.
 * @n: Integer value to store in the new node.
 *
 * Return: The address of the new element, or NULL.
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *newnode;
	dlistint_t *temp;

	if (head == NULL)
		return (NULL);
	newnode = malloc(sizeof(dlistint_t));
	if (newnode == NULL)
		return (NULL);
	newnode->n = n;
	newnode->next = NULL;
	if (*head == NULL)
	{
		newnode->prev = NULL;
		*head = newnode;
		return (newnode);
	}
	temp = *head;
		while (temp->next != NULL)
			temp = temp->next;
	temp->next = newnode;
	newnode->prev = temp;
	return (newnode);
}
