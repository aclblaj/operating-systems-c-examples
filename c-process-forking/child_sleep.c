/*
 * Child process 1 prints its PID, its parent's PID, and the current time.
 * It then waits for 30 seconds before exiting.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
	printf("Child 1: PID=%ld, parent PID=%ld\n",
	       (long)getpid(), (long)getppid());
	fflush(stdout);

	if (system("date") == -1) {
		perror("system");
		return EXIT_FAILURE;
	}

	sleep(30);
	return EXIT_SUCCESS;
}
