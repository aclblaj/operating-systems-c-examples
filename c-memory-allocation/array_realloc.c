/*
 * Example: resize an array with realloc().
 * The original pointer is preserved if reallocation fails.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	size_t count = 3;
	int *values = malloc(count * sizeof *values);
	if (values == NULL) {
		perror("malloc");
		return EXIT_FAILURE;
	}

	for (size_t i = 0; i < count; ++i) {
		values[i] = (int)(i + 1);
	}

	const size_t new_count = 6;
	if (new_count > SIZE_MAX / sizeof *values) {
		fprintf(stderr, "The requested array is too large.\n");
		free(values);
		return EXIT_FAILURE;
	}

	/* Use a temporary pointer so the original block is not lost. */
	int *resized = realloc(values, new_count * sizeof *values);
	if (resized == NULL) {
		perror("realloc");
		free(values);
		return EXIT_FAILURE;
	}
	values = resized;

	/* New elements are not initialized automatically by realloc(). */
	for (size_t i = count; i < new_count; ++i) {
		values[i] = (int)(i + 1);
	}

	for (size_t i = 0; i < new_count; ++i) {
		printf("%d%s", values[i], i + 1 == new_count ? "\n" : " ");
	}

	free(values);
	return EXIT_SUCCESS;
}
