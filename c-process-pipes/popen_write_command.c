#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(void)
{
	/* Send text to gzip through a pipe; gzip writes the compressed file. */
	FILE *pipe = popen("gzip > text.gz", "w");
	if (pipe == NULL) {
		perror("popen");
		return EXIT_FAILURE;
	}

	if (fputs("Text that will be compressed\n"
	          "using the gzip utility.\n\n", pipe) == EOF) {
		perror("fputs");
		pclose(pipe);
		return EXIT_FAILURE;
	}

	int status = pclose(pipe);
	if (status == -1) {
		perror("pclose");
		return EXIT_FAILURE;
	}
	if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
		fprintf(stderr, "gzip did not exit successfully.\n");
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}
