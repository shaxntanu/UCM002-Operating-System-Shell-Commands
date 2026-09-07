/*
 * getpid_example.c
 * 
 * Demonstrates getpid() and getppid() system calls
 * Shows process IDs in parent and child processes
 * Compile: gcc getpid_example.c -o getpid_example
 * Run: ./getpid_example
 */

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>

int main() {
    printf("=== getpid() and getppid() Demonstration ===\n\n");
    
    // Before fork
    printf("BEFORE FORK:\n");
    printf("  Process ID (PID): %d\n", getpid());
    printf("  Parent Process ID (PPID): %d\n", getppid());
    printf("\n");
    
    printf("Creating child process...\n\n");
    
    pid_t pid = fork();
    
    if (pid < 0) {
        printf("ERROR: fork() failed!\n");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        printf("========================================\n");
        printf("CHILD PROCESS INFORMATION:\n");
        printf("========================================\n");
        printf("  fork() returned: 0\n");
        printf("  My PID (getpid()): %d\n", getpid());
        printf("  My PPID (getppid()): %d\n", getppid());
        printf("\n");
        printf("  Note: My PPID matches my parent's PID\n");
        printf("========================================\n\n");
        
        sleep(1);
        exit(0);
    }
    else {
        // Parent process
        printf("========================================\n");
        printf("PARENT PROCESS INFORMATION:\n");
        printf("========================================\n");
        printf("  fork() returned: %d (child's PID)\n", pid);
        printf("  My PID (getpid()): %d\n", getpid());
        printf("  My PPID (getppid()): %d\n", getppid());
        printf("\n");
        printf("  Child's PID: %d\n", pid);
        printf("  Note: Child's PID matches fork() return value\n");
        printf("========================================\n\n");
        
        sleep(2);
    }
    
    printf("=== Demonstration Complete ===\n\n");
    
    printf("Summary:\n");
    printf("  - getpid() returns current process ID\n");
    printf("  - getppid() returns parent process ID\n");
    printf("  - Child's PPID = Parent's PID\n");
    printf("  - fork() returns child's PID to parent, 0 to child\n\n");
    
    return 0;
}
