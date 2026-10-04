#include <stdio.h>
#include <unistd.h>

int main()
{
    int pid = fork();
    if (pid == 0)
    {
        printf("I am Child\n");
        printf("My PID = %d\n", getpid());
    }
    else
    {
        printf("I am Parent\n");
        printf("My PID = %d\n", getpid());
    }
    return 0;
}
