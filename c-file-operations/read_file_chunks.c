#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	unsigned char buffer[4096];
	ssize_t bytes_read;

	if (argc != 2) {
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		return 1;
	}

	/* Read the file in chunks until end-of-file. */
	int fd = open(argv[1], O_RDONLY);
	if (fd == -1) {
		perror("open");
		return 1;
	}

	while ((bytes_read = read(fd, buffer, sizeof buffer)) > 0) {
		if (fwrite(buffer, 1, (size_t)bytes_read, stdout) != (size_t)bytes_read) {
			perror("fwrite");
			close(fd);
			return 1;
		}
	}
	if (bytes_read == -1) {
		perror("read");
		close(fd);
		return 1;
	}
	if (close(fd) == -1) {
		perror("close");
		return 1;
	}
	return 0;
}
