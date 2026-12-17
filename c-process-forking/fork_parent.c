/*
 * The parent starts two child programs: ./build/child_sleep and
 * ./build/child_cpu_work. It prints the
 * current time five times, waiting five seconds between reports, then waits
 * for both children to finish.
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define REPORT_COUNT 5
#define SLEEP_SECONDS 5

static int wait_for_child(pid_t child_pid, const char *child_name)
{
	int status;
	pid_t result;

	do {
		result = waitpid(child_pid, &status, 0);
	} while (result == -1 && errno == EINTR);

	if (result == -1) {
		perror("waitpid");
		return 1;
	}

	printf("%s (PID %ld) has finished", child_name, (long)child_pid);
	if (WIFEXITED(status)) {
		printf(" with exit status %d.\n", WEXITSTATUS(status));
		return WEXITSTATUS(status) == 0 ? 0 : 1;
	}

	puts(" after being terminated abnormally.");
	return 1;
}

int main(void)
{
	pid_t child1 = fork();
	if (child1 == -1) {
		perror("fork for child 1");
		return EXIT_FAILURE;
	}
	if (child1 == 0) {
		execl("./build/child_sleep", "child_sleep", (char *)NULL);
		perror("exec ./build/child_sleep");
		_exit(127);
	}

	pid_t child2 = fork();
	if (child2 == -1) {
		perror("fork for child 2");
		(void)wait_for_child(child1, "Child 1");
		return EXIT_FAILURE;
	}
	if (child2 == 0) {
		execl("./build/child_cpu_work", "child_cpu_work", (char *)NULL);
		perror("exec ./build/child_cpu_work");
		_exit(127);
	}

	printf("Parent: child 1 PID=%ld, child 2 PID=%ld\n",
	       (long)child1, (long)child2);
	for (int i = 0; i < REPORT_COUNT; ++i) {
		sleep(SLEEP_SECONDS);
		if (system("date") == -1) {
			perror("system");
		}
	}

	int child1_failed = wait_for_child(child1, "Child 1");
	int child2_failed = wait_for_child(child2, "Child 2");
	return child1_failed || child2_failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
