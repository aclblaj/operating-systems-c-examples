#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/uio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	if (argc < 3) {
		fprintf(stderr, "Usage: %s <file> <text> [text ...]\n", argv[0]);
		return EXIT_FAILURE;
	}

	int item_count = argc - 2;
	struct iovec *vectors = calloc((size_t)item_count * 2, sizeof *vectors);
	if (vectors == NULL) {
		perror("calloc");
		return EXIT_FAILURE;
	}
	char newline = '\n';
	for (int i = 0; i < item_count; ++i) {
		vectors[2 * i].iov_base = argv[i + 2];
		vectors[2 * i].iov_len = strlen(argv[i + 2]);
		vectors[2 * i + 1].iov_base = &newline;
		vectors[2 * i + 1].iov_len = 1;
	}

	/* Replace the destination contents with the supplied lines. */
	int fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0666);
	if (fd == -1) {
		perror("open");
		free(vectors);
		return EXIT_FAILURE;
	}
	ssize_t expected = 0;
	for (int i = 0; i < item_count * 2; ++i) {
		expected += (ssize_t)vectors[i].iov_len;
	}
	ssize_t written = writev(fd, vectors, item_count * 2);
	free(vectors);
	if (written != expected) {
		if (written == -1) perror("writev");
		else fprintf(stderr, "writev wrote fewer bytes than expected.\n");
		close(fd);
		return EXIT_FAILURE;
	}
	if (close(fd) == -1) {
		perror("close");
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}
