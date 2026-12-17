#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	if (argc != 3) {
		fprintf(stderr, "Usage: %s <file> <size-in-megabytes>\n", argv[0]);
		return 1;
	}

	errno = 0;
	char *end;
	uintmax_t megabytes = strtoumax(argv[2], &end, 10);
	if (errno != 0 || *argv[2] == '\0' || *end != '\0' || megabytes == 0 ||
	    megabytes > (uintmax_t)INT64_MAX / (1024 * 1024)) {
		fprintf(stderr, "Invalid file size.\n");
		return 1;
	}
	off_t size = (off_t)(megabytes * 1024 * 1024);

	/* Create a sparse file by writing one zero byte at the requested end. */
	int fd = open(argv[1], O_WRONLY | O_CREAT | O_EXCL, 0666);
	if (fd == -1) {
		perror("open");
		return 1;
	}
	if (lseek(fd, size - 1, SEEK_SET) == (off_t)-1) {
		perror("lseek");
		close(fd);
		return 1;
	}
	char zero = '\0';
	if (write(fd, &zero, 1) != 1) {
		perror("write");
		close(fd);
		return 1;
	}
	if (close(fd) == -1) {
		perror("close");
		return 1;
	}
	return 0;
}
