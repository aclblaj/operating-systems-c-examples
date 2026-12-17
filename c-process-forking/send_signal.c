/*
 * Send a signal to a process by PID.
 * Usage: ./send_signal PID [SIGNAL]
 * The default signal is SIGTERM.
 * Compile with: cc -std=c11 -Wall -Wextra -Wpedantic send_signal.c -o send_signal
 */

#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

static int parse_long(const char *text, long *value)
{
	char *end;
	errno = 0;
	long parsed = strtol(text, &end, 10);
	if (errno == ERANGE || end == text || *end != '\0') {
		return 0;
	}
	*value = parsed;
	return 1;
}

int main(int argc, char *argv[])
{
	long pid_value;
	long signal_value = SIGTERM;

	if (argc < 2 || argc > 3) {
		fprintf(stderr, "Usage: %s PID [SIGNAL]\n", argv[0]);
		return EXIT_FAILURE;
	}
	if (!parse_long(argv[1], &pid_value) || pid_value <= 0 || pid_value > INT_MAX) {
		fprintf(stderr, "Invalid PID.\n");
		return EXIT_FAILURE;
	}
	if (argc == 3 &&
	    (!parse_long(argv[2], &signal_value) || signal_value < 0 || signal_value > INT_MAX)) {
		fprintf(stderr, "Invalid signal number.\n");
		return EXIT_FAILURE;
	}

	if (kill((pid_t)pid_value, (int)signal_value) == -1) {
		perror("kill");
		return EXIT_FAILURE;
	}
	printf("Signal %ld was sent to process %ld.\n", signal_value, pid_value);
	return EXIT_SUCCESS;
}
