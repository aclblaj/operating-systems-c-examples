/*
 * Example: dynamically allocate a matrix with calloc().
 * Each row is allocated separately and freed before the array of row pointers.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	size_t rows;
	size_t columns;
	int **matrix;

	printf("Number of rows: ");
	if (scanf("%zu", &rows) != 1 || rows == 0) {
		fprintf(stderr, "Invalid dimension.\n");
		return EXIT_FAILURE;
	}
	printf("Number of columns: ");
	if (scanf("%zu", &columns) != 1 || columns == 0 ||
	    columns > SIZE_MAX / sizeof **matrix) {
		fprintf(stderr, "Invalid dimension.\n");
		return EXIT_FAILURE;
	}
	if (rows > SIZE_MAX / sizeof *matrix) {
		fprintf(stderr, "The matrix is too large.\n");
		return EXIT_FAILURE;
	}

	/* calloc initializes the row pointers to null pointers. */
	matrix = calloc(rows, sizeof *matrix);
	if (matrix == NULL) {
		perror("calloc");
		return EXIT_FAILURE;
	}

	for (size_t i = 0; i < rows; ++i) {
		matrix[i] = calloc(columns, sizeof *matrix[i]);
		if (matrix[i] == NULL) {
			perror("calloc");
			for (size_t j = 0; j < i; ++j) {
				free(matrix[j]);
			}
			free(matrix);
			return EXIT_FAILURE;
		}
	}

	/* Read each element and stop if the input is invalid. */
	for (size_t i = 0; i < rows; ++i) {
		for (size_t j = 0; j < columns; ++j) {
			printf("matrix[%zu][%zu] = ", i, j);
			if (scanf("%d", &matrix[i][j]) != 1) {
				fprintf(stderr, "Invalid value.\n");
				for (size_t k = 0; k < rows; ++k) {
					free(matrix[k]);
				}
				free(matrix);
				return EXIT_FAILURE;
			}
		}
	}

	puts("Entered matrix:");
	for (size_t i = 0; i < rows; ++i) {
		for (size_t j = 0; j < columns; ++j) {
			printf("%d ", matrix[i][j]);
		}
		putchar('\n');
	}

	/* Free the rows first, then the array of row pointers. */
	for (size_t i = 0; i < rows; ++i) {
		free(matrix[i]);
	}
	free(matrix);
	return EXIT_SUCCESS;
}
