/*
 * Child process 2 prints its PID, its parent's PID, and the current time.
 * It then performs 30 work iterations, printing a dot after each one.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WORK_LIMIT 100000000
#define ITERATIONS 30

int main(void)
{
	printf("Child 2: PID=%ld, parent PID=%ld\n",
	       (long)getpid(), (long)getppid());
	fflush(stdout);

	if (system("date") == -1) {
		perror("system");
		return EXIT_FAILURE;
	}

	for (int i = 0; i < ITERATIONS; ++i) {
		for (volatile int j = 0; j < WORK_LIMIT; ++j) {
			/* Simulate a small amount of CPU work. */
		}
		putchar('.');
		fflush(stdout);
	}

	putchar('\n');
	return EXIT_SUCCESS;
}
