#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int status;

	puts("Running the system command: ls -a");
	status = system("ls -a");

	if (status == -1) {
		perror("system");
		return 1;
	}

	return status == 0 ? 0 : 1;
}
