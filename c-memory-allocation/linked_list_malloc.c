/*
 * Example: a singly linked list.
 * Each node is allocated with malloc() and released with free().
 */

#include <stdio.h>
#include <stdlib.h>

struct node {
	int value;
	struct node *next;
};

static int insert_front(struct node **head, int value)
{
	struct node *new_node = malloc(sizeof *new_node);
	if (new_node == NULL) {
		return 0;
	}

	new_node->value = value;
	new_node->next = *head;
	*head = new_node;
	return 1;
}

static int delete_value(struct node **head, int value)
{
	struct node **link = head;

	/* link points to the pointer that references the current node. */
	while (*link != NULL && (*link)->value != value) {
		link = &(*link)->next;
	}

	if (*link == NULL) {
		return 0;
	}

	struct node *removed = *link;
	*link = removed->next;
	free(removed);
	return 1;
}

static void print_list(const struct node *head)
{
	for (const struct node *current = head; current != NULL;
	     current = current->next) {
		printf("%d -> ", current->value);
	}
	puts("NULL");
}

static void free_list(struct node *head)
{
	while (head != NULL) {
		struct node *next = head->next;
		free(head);
		head = next;
	}
}

int main(void)
{
	struct node *list = NULL;
	const int values[] = {1, 4, 2};

	for (size_t i = 0; i < sizeof values / sizeof values[0]; ++i) {
		if (!insert_front(&list, values[i])) {
			perror("malloc");
			free_list(list);
			return EXIT_FAILURE;
		}
	}

	print_list(list);
	(void)delete_value(&list, 2);
	print_list(list);

	free_list(list);
	return EXIT_SUCCESS;
}
