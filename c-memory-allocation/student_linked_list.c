/*
 * Store student records in a singly linked list.
 * Demonstrates allocating, searching, updating, deleting, and freeing nodes.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int id;
	char last_name[50];
	char first_name[50];
	char group[20];
	float average;
} Student;

typedef struct Node {
	Student student;
	struct Node *next;
} Node;

static int add_student(Node **head, Student student)
{
	Node *node = malloc(sizeof *node);
	if (node == NULL) {
		perror("malloc");
		return 0;
	}
	node->student = student;
	node->next = *head;
	*head = node;
	return 1;
}

static Node *find_student(Node *head, int id)
{
	for (Node *current = head; current != NULL; current = current->next) {
		if (current->student.id == id) {
			return current;
		}
	}
	return NULL;
}

static int update_average(Node *head, int id, float new_average)
{
	Node *student = find_student(head, id);
	if (student == NULL) {
		return 0;
	}
	student->student.average = new_average;
	return 1;
}

static int delete_student(Node **head, int id)
{
	Node **link = head;
	while (*link != NULL && (*link)->student.id != id) {
		link = &(*link)->next;
	}
	if (*link == NULL) {
		return 0;
	}

	Node *removed = *link;
	*link = removed->next;
	free(removed);
	return 1;
}

static void print_students(const Node *head)
{
	for (const Node *current = head; current != NULL; current = current->next) {
		printf("ID: %d, Name: %s %s, Group: %s, Average: %.2f\n",
		       current->student.id,
		       current->student.last_name,
		       current->student.first_name,
		       current->student.group,
		       current->student.average);
	}
}

static void free_students(Node **head)
{
	while (*head != NULL) {
		Node *next = (*head)->next;
		free(*head);
		*head = next;
	}
}

int main(void)
{
	Node *students = NULL;
	const Student sample[] = {
		{1, "Popescu", "Ana", "3131A", 9.25f},
		{2, "Ionescu", "Mihai", "3131A", 8.70f},
		{3, "Stan", "Ioana", "3131B", 9.80f}
	};

	for (size_t i = 0; i < sizeof sample / sizeof sample[0]; ++i) {
		if (!add_student(&students, sample[i])) {
			free_students(&students);
			return EXIT_FAILURE;
		}
	}

	puts("Initial list:");
	print_students(students);

	if (!update_average(students, 2, 9.10f)) {
		fprintf(stderr, "Student with ID 2 was not found.\n");
	}
	puts("\nAfter updating the average for student ID 2:");
	print_students(students);

	if (!delete_student(&students, 1)) {
		fprintf(stderr, "Student with ID 1 was not found.\n");
	}
	puts("\nAfter deleting student ID 1:");
	print_students(students);

	free_students(&students);
	return EXIT_SUCCESS;
}
