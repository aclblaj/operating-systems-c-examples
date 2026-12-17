#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
int main(void)
{
    for (int i = 0; i < 3; ++i) {
        if (fork() == -1) {
            perror("fork");
            return 1;
        }
    }

    printf("Hello from process PID=%ld, parent PID=%ld.\n",
           (long)getpid(), (long)getppid());
    return 0;
}
