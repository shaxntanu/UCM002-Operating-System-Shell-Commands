/*
 * wait_example.c
 * 
 * Demonstrates wait() system call for parent-child synchronization
 * Shows how parent waits for child to complete
 * Compile: gcc wait_example.c -o wait_example
 * Run: ./wait_example
 */

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <time.h>

int main() {
    printf("=== wait() System Call Demonstration ===\n\n");
    
    printf("Parent PID: %d\n", getpid());
    printf("Creating child process...\n\n");
    
    pid_t pid = fork();
    
    if (pid < 0) {
        printf("ERROR: fork() failed!\n");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        printf("----------------------------------------\n");
        printf("CHILD PROCESS:\n");
        printf("  PID: %d\n", getpid());
        printf("  PPID: %d\n", getppid());
        printf("----------------------------------------\n");
        printf("Child: Starting work...\n");
        
        // Simulate some work
        for (int i = 1; i <= 3; i++) {
            printf("Child: Working... step %d/3\n", i);
            sleep(1);
        }
        
        printf("Child: Work complete!\n");
        printf("Child: Exiting with status 42\n");
        printf("----------------------------------------\n\n");
        
        exit(42);  // Exit with status 42
    }
    else {
        // Parent process
        printf("========================================\n");
        printf("PARENT PROCESS:\n");
        printf("  PID: %d\n", getpid());
        printf("  Child PID: %d\n", pid);
        printf("========================================\n");
        printf("Parent: Child is running (PID %d)\n", pid);
        printf("Parent: Waiting for child to finish...\n\n");
        
        // Wait for child to complete
        int status;
        pid_t terminated_pid = wait(&status);
        
        printf("========================================\n");
        printf("Parent: Child has terminated!\n");
        printf("  Terminated PID: %d\n", terminated_pid);
        
        // Check how child terminated
        if (WIFEXITED(status)) {
            int exit_status = WEXITSTATUS(status);
            printf("  Child exited normally\n");
            printf("  Exit status: %d\n", exit_status);
        }
        else if (WIFSIGNALED(status)) {
            printf("  Child terminated by signal: %d\n", 
                   WTERMSIG(status));
        }
        else {
            printf("  Child terminated abnormally\n");
        }
        
        printf("========================================\n\n");
        
        printf("Parent: Continuing after child finished...\n");
        printf("Parent: No zombie process created!\n");
    }
    
    printf("\n=== Demonstration Complete ===\n\n");
    
    printf("Key Points:\n");
    printf("  1. wait() blocks parent until child terminates\n");
    printf("  2. wait() returns child's PID\n");
    printf("  3. Exit status is stored in status variable\n");
    printf("  4. WIFEXITED() checks if child exited normally\n");
    printf("  5. WEXITSTATUS() extracts exit status code\n");
    printf("  6. wait() prevents zombie processes\n\n");
    
    return 0;
}
