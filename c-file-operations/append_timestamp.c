#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		return 1;
	}

	time_t now = time(NULL);
	struct tm *local_time = localtime(&now);
	if (local_time == NULL) {
		perror("localtime");
		return 1;
	}
	char timestamp[64];
	if (strftime(timestamp, sizeof timestamp, "%Y-%m-%d %H:%M:%S\n", local_time) == 0) {
		fprintf(stderr, "Could not format the current time.\n");
		return 1;
	}

	/* Append the timestamp, creating the file if it does not exist. */
	int fd = open(argv[1], O_WRONLY | O_CREAT | O_APPEND, 0666);
	if (fd == -1) {
		perror("open");
		return 1;
	}
	size_t length = strlen(timestamp);
	size_t written = 0;
	while (written < length) {
		ssize_t count = write(fd, timestamp + written, length - written);
		if (count == -1) {
			perror("write");
			close(fd);
			return 1;
		}
		written += (size_t)count;
	}
	if (close(fd) == -1) {
		perror("close");
		return 1;
	}
	return 0;
}
