#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
static void fork_example(void)
{
	pid_t p;
	p = fork();
	if (p < 0)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}
	// The child process receives 0 from fork().
	else if (p == 0)
		printf("Hello from child! PID=%ld, parent PID=%ld\n",
		       (long)getpid(), (long)getppid());

	// The parent receives the child's PID from fork().
	else
		printf("Hello from parent! PID=%ld, child PID=%ld\n",
		       (long)getpid(), (long)p);
}
int main(void)
{
	fork_example();
	return EXIT_SUCCESS;
}

