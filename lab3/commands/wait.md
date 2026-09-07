# wait() - Wait for Child Process

## Aim

To understand parent-child process synchronization using the `wait()` system call and prevent zombie processes.

## System Call

```c
#include <sys/types.h>
#include <sys/wait.h>

pid_t wait(int *status);
```

## Description

The `wait()` system call makes a parent process wait until one of its child processes terminates. This is crucial for:
- Synchronizing parent and child processes
- Retrieving child's exit status
- Preventing zombie processes
- Ensuring proper cleanup

## Return Values

- **On success**: Returns the PID of the terminated child
- **On error**: Returns -1 (e.g., no child processes exist)
- **status**: (output parameter) Contains child's exit information

## Why wait() is Important

### Problem: Zombie Processes

When a child process terminates:
1. Child exits and becomes a **zombie**
2. Zombie still occupies an entry in the process table
3. Parent must call `wait()` to clean up the zombie
4. If parent never calls `wait()`, zombie remains until parent exits

### Solution: Call wait()

```c
pid_t pid = fork();

if (pid == 0) {
    // Child process
    printf("Child doing work...\n");
    exit(0);
}
else {
    // Parent waits for child
    wait(NULL);
    printf("Child finished, parent continues\n");
}
```

## Basic Usage

### Wait for any child:
```c
wait(NULL);  // Ignores exit status
```

### Get child's exit status:
```c
int status;
pid_t child_pid = wait(&status);

if (WIFEXITED(status)) {
    printf("Child exited with status: %d\n", 
           WEXITSTATUS(status));
}
```

## Status Macros

After `wait(&status)`, use these macros to examine the status:

| Macro | Purpose |
|-------|---------|
| `WIFEXITED(status)` | True if child exited normally |
| `WEXITSTATUS(status)` | Child's exit status (if exited normally) |
| `WIFSIGNALED(status)` | True if child killed by signal |
| `WTERMSIG(status)` | Signal that killed child |

## Simple Example

```c
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();
    
    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        printf("Child: I'm doing some work...\n");
        sleep(2);
        printf("Child: Work complete!\n");
        exit(0);
    }
    else {
        // Parent process
        printf("Parent: Waiting for child to finish...\n");
        wait(NULL);
        printf("Parent: Child has finished, continuing...\n");
    }
    
    return 0;
}
```

**Output:**
```
Parent: Waiting for child to finish...
Child: I'm doing some work...
Child: Work complete!
Parent: Child has finished, continuing...
```

## Example with Exit Status

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();
    
    if (pid == 0) {
        // Child exits with status 42
        printf("Child: Exiting with status 42\n");
        exit(42);
    }
    else {
        // Parent waits and checks status
        int status;
        pid_t child_pid = wait(&status);
        
        printf("Parent: Child %d terminated\n", child_pid);
        
        if (WIFEXITED(status)) {
            printf("Parent: Child exited normally\n");
            printf("Parent: Exit status = %d\n", 
                   WEXITSTATUS(status));
        }
    }
    
    return 0;
}
```

**Output:**
```
Child: Exiting with status 42
Parent: Child 12345 terminated
Parent: Child exited normally
Parent: Exit status = 42
```

## Multiple Children

### Wait for all children:
```c
int num_children = 5;

// Create children
for (int i = 0; i < num_children; i++) {
    if (fork() == 0) {
        printf("Child %d working...\n", i);
        sleep(i);
        exit(i);
    }
}

// Wait for all children
for (int i = 0; i < num_children; i++) {
    int status;
    pid_t pid = wait(&status);
    printf("Child %d finished with status %d\n", 
           pid, WEXITSTATUS(status));
}
```

## Complete Example Program

See [programs/wait_example.c](../programs/wait_example.c) for a complete demonstration with:
- Parent creating a child
- Child doing work and exiting
- Parent waiting for child
- Checking exit status
- Preventing zombie processes

## Blocking Behavior

`wait()` **blocks** the parent until a child terminates:

```c
if (fork() == 0) {
    sleep(5);  // Child sleeps 5 seconds
    exit(0);
}

printf("Parent: Before wait\n");
wait(NULL);  // Blocks here for 5 seconds
printf("Parent: After wait\n");
```

## Non-blocking Alternative: waitpid()

If you don't want to block:

```c
#include <sys/wait.h>

pid_t child_pid = fork();
if (child_pid == 0) {
    // Child
    exit(0);
}

// Parent - non-blocking check
int status;
pid_t result = waitpid(child_pid, &status, WNOHANG);

if (result == 0) {
    printf("Child still running\n");
}
else if (result == child_pid) {
    printf("Child finished\n");
}
```

## Zombie Process Demonstration

### Without wait() - Creates zombie:
```c
if (fork() == 0) {
    printf("Child exiting\n");
    exit(0);
}

// Parent doesn't wait
printf("Parent doing other things\n");
sleep(10);  // Child becomes zombie for 10 seconds

// Check with: ps aux | grep Z
```

### With wait() - No zombie:
```c
if (fork() == 0) {
    printf("Child exiting\n");
    exit(0);
}

// Parent waits - no zombie
wait(NULL);
printf("Child properly cleaned up\n");
```

## Error Handling

```c
pid_t result = wait(&status);

if (result == -1) {
    perror("wait");
    // Possible reasons:
    // - No child processes exist
    // - System error
}
```

## Common Patterns

### Pattern 1: Simple synchronization
```c
if (fork() == 0) {
    do_child_work();
    exit(0);
}
wait(NULL);  // Parent waits
```

### Pattern 2: Check exit status
```c
int status;
wait(&status);
if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
    printf("Success!\n");
}
```

### Pattern 3: Wait for specific child
```c
pid_t child = fork();
if (child == 0) {
    exit(0);
}

int status;
waitpid(child, &status, 0);  // Wait for specific child
```

### Pattern 4: Non-blocking check
```c
int status;
pid_t result = waitpid(-1, &status, WNOHANG);
if (result > 0) {
    printf("A child finished\n");
}
```

## Related System Calls

- `waitpid()`: Wait for specific child or use non-blocking
- `wait3()`: Wait and get resource usage
- `wait4()`: Like wait3 but for specific child
- `fork()`: Create child process
- `exit()`: Terminate process

## Practical Use Cases

### 1. Shell implementation:
```c
// Shell waits for command to complete
if (fork() == 0) {
    exec_command();
    exit(1);
}
wait(NULL);  // Shell waits
```

### 2. Parallel tasks:
```c
// Start multiple workers
for (int i = 0; i < 10; i++) {
    if (fork() == 0) {
        process_data(i);
        exit(0);
    }
}

// Wait for all workers
for (int i = 0; i < 10; i++) {
    wait(NULL);
}
```

### 3. Error detection:
```c
if (fork() == 0) {
    // Child attempts risky operation
    if (risky_operation() < 0) {
        exit(1);  // Failure
    }
    exit(0);  // Success
}

int status;
wait(&status);
if (WEXITSTATUS(status) != 0) {
    printf("Child failed\n");
}
```

## Compilation and Execution

```bash
# Compile
gcc wait_example.c -o wait_example

# Run
./wait_example

# Check for zombies while running
ps aux | grep defunct
```

## Summary

```c
// Basic wait
wait(NULL);

// With status
int status;
pid_t pid = wait(&status);

// Check how child terminated
if (WIFEXITED(status)) {
    int exit_code = WEXITSTATUS(status);
}
```

Key points:
- Parent waits for child to terminate
- Prevents zombie processes
- Blocks until child exits
- Returns child's PID and exit status
- Essential for proper parent-child synchronization
- Always use with `fork()` in parent process
