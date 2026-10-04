#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int pid = fork();
    if (pid == 0)
    {
        printf("Child is running\n");
    }
    else
    {
        wait(NULL);
        printf("Parent is running\n");
    }
    return 0;
}
