#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(void)
{
	char buffer[4096];
	FILE *pipe = popen("ls -l", "r");
	if (pipe == NULL) {
		perror("popen");
		return EXIT_FAILURE;
	}

	/* Copy command output to standard output until the pipe reaches EOF. */
	size_t bytes_read;
	while ((bytes_read = fread(buffer, 1, sizeof buffer, pipe)) > 0) {
		if (fwrite(buffer, 1, bytes_read, stdout) != bytes_read) {
			perror("fwrite");
			pclose(pipe);
			return EXIT_FAILURE;
		}
	}
	if (ferror(pipe)) {
		perror("fread");
		pclose(pipe);
		return EXIT_FAILURE;
	}

	int status = pclose(pipe);
	if (status == -1) {
		perror("pclose");
		return EXIT_FAILURE;
	}
	if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
		fprintf(stderr, "The command did not exit successfully.\n");
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}
