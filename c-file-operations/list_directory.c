#define _POSIX_C_SOURCE 200809L
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static const char *get_file_type(const char *path)
{
	struct stat info;
	if (lstat(path, &info) == -1) {
		return "unknown";
	}
	if (S_ISLNK(info.st_mode)) return "symbolic link";
	if (S_ISDIR(info.st_mode)) return "directory";
	if (S_ISCHR(info.st_mode)) return "character device";
	if (S_ISBLK(info.st_mode)) return "block device";
	if (S_ISFIFO(info.st_mode)) return "FIFO";
	if (S_ISSOCK(info.st_mode)) return "socket";
	if (S_ISREG(info.st_mode)) return "regular file";
	return "unknown";
}

int main(int argc, char *argv[])
{
	const char *dir_path = argc == 2 ? argv[1] : ".";
	if (argc > 2) {
		fprintf(stderr, "Usage: %s [directory]\n", argv[0]);
		return EXIT_FAILURE;
	}
	DIR *dir = opendir(dir_path);
	if (dir == NULL) {
		perror("opendir");
		return EXIT_FAILURE;
	}

	struct dirent *entry;
	while ((entry = readdir(dir)) != NULL) {
		size_t needed = strlen(dir_path) + strlen(entry->d_name) + 2;
		char *entry_path = malloc(needed);
		if (entry_path == NULL) {
			perror("malloc");
			closedir(dir);
			return EXIT_FAILURE;
		}
		int length = snprintf(entry_path, needed, "%s%s%s", dir_path,
		                      dir_path[strlen(dir_path) - 1] == '/' ? "" : "/",
		                      entry->d_name);
		if (length < 0 || (size_t)length >= needed) {
			fprintf(stderr, "Could not build an entry path.\n");
			free(entry_path);
			closedir(dir);
			return EXIT_FAILURE;
		}
		printf("%-18s: %s\n", get_file_type(entry_path), entry_path);
		free(entry_path);
	}
	if (closedir(dir) == -1) {
		perror("closedir");
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}
