/*
 * fork_example.c
 * 
 * Demonstrates process creation using fork() system call
 * Shows parent and child process execution paths
 * Compile: gcc fork_example.c -o fork_example
 * Run: ./fork_example
 */

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>

int main() {
    printf("=== fork() System Call Demonstration ===\n\n");
    
    printf("Before fork():\n");
    printf("  Current Process ID: %d\n", getpid());
    printf("  Parent Process ID: %d\n", getppid());
    printf("\n");
    
    printf("Calling fork()...\n\n");
    
    // Create a new process
    pid_t pid = fork();
    
    // Check fork() return value
    if (pid < 0) {
        // Error occurred
        printf("ERROR: fork() failed!\n");
        return 1;
    }
    else if (pid == 0) {
        // Child process (fork returned 0)
        printf("----------------------------------------\n");
        printf("CHILD PROCESS:\n");
        printf("  fork() returned: %d\n", pid);
        printf("  My PID: %d\n", getpid());
        printf("  My Parent's PID: %d\n", getppid());
        printf("  I am the child process!\n");
        printf("----------------------------------------\n");
        
        // Child does some work
        printf("\nChild: Doing some work...\n");
        sleep(1);
        printf("Child: Work complete!\n");
        printf("Child: Exiting...\n\n");
        
        exit(0);  // Child exits
    }
    else {
        // Parent process (fork returned child's PID)
        printf("========================================\n");
        printf("PARENT PROCESS:\n");
        printf("  fork() returned: %d (child's PID)\n", pid);
        printf("  My PID: %d\n", getpid());
        printf("  My Parent's PID: %d\n", getppid());
        printf("  I am the parent process!\n");
        printf("  My child's PID is: %d\n", pid);
        printf("========================================\n");
        
        // Parent does some work
        printf("\nParent: Continuing execution...\n");
        printf("Parent: Child process is running concurrently\n");
        printf("Parent: Waiting for child to finish...\n");
        
        // Wait for child (covered in wait_example.c)
        sleep(2);
        
        printf("Parent: Child should be done by now\n");
        printf("Parent: Exiting...\n\n");
    }
    
    printf("=== Demonstration Complete ===\n");
    printf("(This message may appear twice - once from parent, once from child)\n\n");
    
    return 0;
}
