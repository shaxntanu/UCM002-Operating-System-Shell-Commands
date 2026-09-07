# fork() - Create Child Process

## Aim

To understand process creation in Linux using the `fork()` system call and observe parent-child process behavior.

## System Call

```c
#include <unistd.h>

pid_t fork(void);
```

## Description

The `fork()` system call creates a new process by duplicating the calling process. The new process is called the **child process**, and the calling process is the **parent process**.

After `fork()`:
- Both parent and child execute the code after the `fork()` call
- Both processes run concurrently (at the same time)
- They have separate memory spaces (changes in one don't affect the other)

## Return Values

`fork()` returns different values to the parent and child:

### In Parent Process:
- Returns **child's PID** (a positive number)
- This allows the parent to identify and manage the child

### In Child Process:
- Returns **0**
- This allows the child to identify itself

### On Error:
- Returns **-1**
- No child process is created
- Check `errno` for the error reason

## Return Value Summary

| Return Value | Meaning | Process |
|--------------|---------|---------|
| **-1** | Error occurred | Parent (no child created) |
| **0** | Success | Child process |
| **> 0** | Success (child's PID) | Parent process |

## How fork() Works

```
Before fork():
    
    [Parent Process]
         PID: 1234

After fork():

    [Parent Process]        [Child Process]
         PID: 1234              PID: 5678
    fork() returns 5678    fork() returns 0
```

Both processes continue from the same point in the code, but they can execute different logic based on the return value.

## Basic Example

```c
#include <stdio.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();
    
    if (pid < 0) {
        // Error
        printf("Fork failed!\n");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        printf("I am the child process\n");
        printf("My PID: %d\n", getpid());
    }
    else {
        // Parent process
        printf("I am the parent process\n");
        printf("My PID: %d\n", getpid());
        printf("My child's PID: %d\n", pid);
    }
    
    return 0;
}
```

## Execution Flow

```
Program starts
    ↓
main() begins
    ↓
fork() is called
    ↓
    ├─→ Parent Process (pid > 0)
    │       - Receives child's PID
    │       - Executes parent code
    │
    └─→ Child Process (pid == 0)
            - Receives 0
            - Executes child code
```

Both processes continue executing concurrently after the fork point.

## Complete Example Program

See [programs/fork_example.c](../programs/fork_example.c) for a complete demonstration with:
- Error handling
- Clear output showing parent and child
- Process IDs displayed
- Different execution paths

## Key Concepts

### 1. Process Duplication
After `fork()`, the child process is an almost exact copy of the parent:
- Same code
- Same data (initially)
- Same open files
- Same current directory

### 2. Independent Execution
After fork, parent and child:
- Run independently
- Have separate memory (copy-on-write)
- Can execute different code paths
- Run concurrently (order is unpredictable)

### 3. Checking fork() Result

Always check all three cases:

```c
pid_t pid = fork();

if (pid < 0) {
    // Error handling
    perror("fork");
    exit(1);
}
else if (pid == 0) {
    // Child process code
    printf("Child running\n");
}
else {
    // Parent process code
    printf("Parent running, child PID: %d\n", pid);
}
```

## Common Use Cases

### 1. Creating worker processes:
```c
for (int i = 0; i < 5; i++) {
    if (fork() == 0) {
        // Child does work
        do_work(i);
        exit(0);
    }
}
```

### 2. Executing different programs:
```c
pid_t pid = fork();
if (pid == 0) {
    execl("/bin/ls", "ls", "-l", NULL);
    exit(1);
}
```

### 3. Parallel processing:
```c
if (fork() == 0) {
    process_half_of_data();
    exit(0);
} else {
    process_other_half_of_data();
    wait(NULL);
}
```

## Important Notes

### Order of execution is unpredictable:
After `fork()`, either parent or child can run first. Never assume a specific order.

### Memory is copied:
Changes to variables in one process don't affect the other:

```c
int x = 10;
pid_t pid = fork();

if (pid == 0) {
    x = 20;  // Only affects child's copy
    printf("Child x = %d\n", x);  // Prints 20
}
else {
    printf("Parent x = %d\n", x);  // Still prints 10
}
```

### File descriptors are shared:
Open files are shared (same file offset):

```c
FILE *fp = fopen("output.txt", "w");
fork();
// Both processes write to the same file
```

## Common Errors

### Fork bomb (avoid!):
```c
// DANGEROUS - Don't do this!
while(1) {
    fork();
}
// Creates exponentially growing processes, crashes system
```

### Not checking return value:
```c
// BAD - No error checking
fork();

// GOOD
if (fork() < 0) {
    perror("fork");
    exit(1);
}
```

### Memory leaks after fork:
```c
char *mem = malloc(1000);
fork();
// Both processes have a copy of the pointer
// Both should free their copy
free(mem);
```

## Process Tree Example

```c
fork();       // Creates 1 child  (2 total processes)
fork();       // Each creates 1 child (4 total processes)
fork();       // Each creates 1 child (8 total processes)
```

Result: 8 processes running!

```
        [Parent]
       /        \
    [Child1]  [Child2]
    /    \     /    \
  [C3]  [C4] [C5]  [C6]
```

## Related System Calls

- `getpid()`: Get current process ID
- `getppid()`: Get parent process ID
- `wait()`: Wait for child to terminate
- `exec()`: Replace process image with new program
- `exit()`: Terminate process

## Compilation and Execution

```bash
# Compile
gcc fork_example.c -o fork_example

# Run
./fork_example
```

## Summary

```c
pid_t pid = fork();

if (pid < 0) {
    // Error - fork failed
}
else if (pid == 0) {
    // Child process
    // fork() returned 0
}
else {
    // Parent process
    // fork() returned child's PID
}
```

Key points:
- Creates a new process (child)
- Returns different values to parent and child
- Both processes run concurrently
- Child is a copy of parent
- Always check return value for errors
- Use with `wait()` to prevent zombie processes
