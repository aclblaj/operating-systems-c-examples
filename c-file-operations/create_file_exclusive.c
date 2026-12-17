#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		return 1;
	}

	/* Create a new file readable and writable by the owner and group. */
	mode_t mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH;
	int fd = open(argv[1], O_WRONLY | O_CREAT | O_EXCL, mode);
	if (fd == -1) {
		perror("open");
		return 1;
	}

	if (close(fd) == -1) {
		perror("close");
		return 1;
	}
	return 0;
}
