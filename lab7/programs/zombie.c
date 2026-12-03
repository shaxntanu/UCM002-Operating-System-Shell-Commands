#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        printf("Child PID: %ld\n", (long)getpid());
        puts("Child exits now.");
        fflush(stdout);
        _exit(EXIT_SUCCESS);
    }

    printf("Parent PID: %ld\n", (long)getpid());
    printf("Child PID: %ld\n", (long)pid);
    puts("Parent waits 15 seconds before collecting the child status.");
    fflush(stdout);
    unsigned int remaining = 15;
    while (remaining > 0) {
        remaining = sleep(remaining);
    }

    int status;
    pid_t result;
    do {
        result = waitpid(pid, &status, 0);
    } while (result < 0 && errno == EINTR);

    if (result < 0) {
        perror("waitpid");
        return 1;
    }

    puts("Parent collected the child status; the zombie entry is gone.");
    return 0;
}
