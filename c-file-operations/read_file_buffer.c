#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

/*
 * Read a regular file into a dynamically allocated buffer.
 * On success, store its size in length; the caller must free the buffer.
 * Return NULL on failure.
 */
static char *read_file(const char *filename, size_t *length)
{
	struct stat file_info;
	int fd = open(filename, O_RDONLY);
	if (fd == -1) {
		return NULL;
	}
	if (fstat(fd, &file_info) == -1) {
		int saved_errno = errno;
		close(fd);
		errno = saved_errno;
		return NULL;
	}
	if (!S_ISREG(file_info.st_mode) || file_info.st_size < 0 ||
	    (uintmax_t)file_info.st_size >= SIZE_MAX) {
		close(fd);
		errno = EINVAL;
		return NULL;
	}

	size_t capacity = (size_t)file_info.st_size;
	char *buffer = malloc(capacity + 1);
	if (buffer == NULL) {
		int saved_errno = errno;
		close(fd);
		errno = saved_errno;
		return NULL;
	}

	size_t total = 0;
	while (total < capacity) {
		ssize_t count = read(fd, buffer + total, capacity - total);
		if (count == 0) {
			break;
		}
		if (count == -1) {
			if (errno == EINTR) {
				continue;
			}
			int saved_errno = errno;
			free(buffer);
			close(fd);
			errno = saved_errno;
			return NULL;
		}
		total += (size_t)count;
	}
	if (close(fd) == -1) {
		int saved_errno = errno;
		free(buffer);
		errno = saved_errno;
		return NULL;
	}

	buffer[total] = '\0';
	*length = total;
	return buffer;
}

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		return 1;
	}

	size_t length;
	char *buffer = read_file(argv[1], &length);
	if (buffer == NULL) {
		perror("read_file");
		return 1;
	}

	if (fwrite(buffer, 1, length, stdout) != length) {
		perror("fwrite");
		free(buffer);
		return 1;
	}
	free(buffer);
	return 0;
}
