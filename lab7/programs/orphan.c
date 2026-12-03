#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main(void)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        sleep(3);
        printf("Child PID: %ld\n", (long)getpid());
        printf("Current parent PID: %ld\n", (long)getppid());
        return 0;
    }

    printf("Parent PID: %ld\n", (long)getpid());
    printf("Child PID: %ld\n", (long)pid);
    puts("Parent exits; the child is still running.");
    fflush(stdout);
    return 0;
}
