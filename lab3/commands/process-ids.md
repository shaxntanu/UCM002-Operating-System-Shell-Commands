# getpid() and getppid() - Get Process IDs

## Aim

To understand process identification in Linux and use `getpid()` and `getppid()` system calls to retrieve process IDs.

## System Calls

```c
#include <unistd.h>
#include <sys/types.h>

pid_t getpid(void);   // Get current process ID
pid_t getppid(void);  // Get parent process ID
```

## Description

Every process in Linux has a unique identifier called a **Process ID (PID)**. These system calls allow a process to discover its own PID and its parent's PID.

### getpid()
Returns the **Process ID** of the calling process.

### getppid()
Returns the **Parent Process ID** (PPID) of the calling process - the PID of the process that created it.

## Process ID (PID)

- Unique integer assigned to each process
- Assigned by the kernel when process is created
- Used to identify and manage processes
- Can be used with other system calls (kill, wait, etc.)

## Parent Process ID (PPID)

- PID of the process that created the current process
- Every process (except init/systemd) has a parent
- When parent dies, child is adopted by init (PID 1)

## Return Values

Both functions always succeed:

- **getpid()**: Returns current process PID (always positive)
- **getppid()**: Returns parent process PID (always positive)

## Basic Example

```c
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t my_pid = getpid();
    pid_t parent_pid = getppid();
    
    printf("My Process ID: %d\n", my_pid);
    printf("My Parent's Process ID: %d\n", parent_pid);
    
    return 0;
}
```

**Sample output:**
```
My Process ID: 12345
My Parent's Process ID: 11234
```

## Example with fork()

```c
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    printf("Before fork:\n");
    printf("PID: %d, PPID: %d\n\n", getpid(), getppid());
    
    pid_t pid = fork();
    
    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        printf("Child process:\n");
        printf("  My PID: %d\n", getpid());
        printf("  My PPID: %d\n", getppid());
    }
    else {
        // Parent process
        printf("Parent process:\n");
        printf("  My PID: %d\n", getpid());
        printf("  My PPID: %d\n", getppid());
        printf("  Child's PID: %d\n", pid);
    }
    
    return 0;
}
```

**Sample output:**
```
Before fork:
PID: 5000, PPID: 4500

Parent process:
  My PID: 5000
  My PPID: 4500
  Child's PID: 5001

Child process:
  My PID: 5001
  My PPID: 5000
```

Notice:
- Child's PPID (5000) equals Parent's PID
- Child has a different PID (5001) from parent

## Process Hierarchy

```
Shell (PID: 1234)
    ↓ (spawns)
Parent (PID: 5000, PPID: 1234)
    ↓ (fork)
Child (PID: 5001, PPID: 5000)
```

## Complete Example Program

See [programs/getpid_example.c](../programs/getpid_example.c) for a complete demonstration showing:
- Current process ID
- Parent process ID
- Process IDs in parent and child after fork
- Clear output formatting

## Viewing Process Information

### Using ps command:
```bash
ps -f
```

Output:
```
UID    PID  PPID  C STIME TTY      TIME CMD
user  5000  1234  0 10:30 pts/0   00:00 ./myprogram
user  5001  5000  0 10:30 pts/0   00:00 ./myprogram
```

Shows:
- **PID**: Process ID
- **PPID**: Parent Process ID
- **CMD**: Command name

### Using pstree command:
```bash
pstree -p
```

Shows process tree with PIDs:
```
bash(1234)───myprogram(5000)───myprogram(5001)
```

## Use Cases

### 1. Logging and debugging:
```c
printf("[PID %d] Starting task...\n", getpid());
```

### 2. Creating unique filenames:
```c
char filename[50];
sprintf(filename, "/tmp/process_%d.log", getpid());
```

### 3. Process communication:
```c
pid_t parent = getppid();
// Send signal to parent
kill(parent, SIGUSR1);
```

### 4. Identifying process role:
```c
if (fork() == 0) {
    printf("Child PID: %d, Parent PID: %d\n", 
           getpid(), getppid());
}
```

## Special PIDs

- **PID 0**: Scheduler/swapper (kernel process)
- **PID 1**: init or systemd (first user-space process)
  - Parent of orphaned processes
  - Always running
  - Cannot be killed

When a process's parent dies, the process is adopted by PID 1:

```c
// Parent exits quickly
if (fork() == 0) {
    sleep(5);
    printf("My PPID is now: %d\n", getppid());  // Likely 1
}
```

## Process States

You can check process information:

```bash
# View process details
ps -p <PID> -f

# View all processes with tree structure
ps -ef --forest

# Real-time process monitoring
top

# Detailed process info
cat /proc/<PID>/status
```

## Comparison Table

| Function | Returns | Description |
|----------|---------|-------------|
| `getpid()` | Current process PID | Who am I? |
| `getppid()` | Parent process PID | Who created me? |
| `fork()` | Child PID (in parent) or 0 (in child) | Create new process |

## Error Handling

These functions **cannot fail** and always return valid PIDs. No error checking needed:

```c
// No need to check for errors
pid_t my_pid = getpid();
pid_t parent_pid = getppid();
```

However, be aware that PPID can change if parent dies (process gets adopted by init).

## Practical Examples

### Example 1: Unique temporary file
```c
pid_t pid = getpid();
char tmpfile[100];
snprintf(tmpfile, sizeof(tmpfile), "/tmp/app_%d.tmp", pid);
FILE *fp = fopen(tmpfile, "w");
```

### Example 2: Parent-child identification
```c
pid_t child_pid = fork();

if (child_pid == 0) {
    // Child
    printf("I am child, PID=%d, my parent is PID=%d\n",
           getpid(), getppid());
}
else {
    // Parent
    printf("I am parent, PID=%d, my child is PID=%d\n",
           getpid(), child_pid);
}
```

### Example 3: Process logging
```c
void log_message(const char *msg) {
    printf("[%d] %s\n", getpid(), msg);
}

int main() {
    log_message("Starting application");
    log_message("Processing data");
    log_message("Exiting");
}
```

## Related System Calls

- `fork()`: Create child process
- `getuid()`: Get user ID
- `getgid()`: Get group ID
- `getsid()`: Get session ID
- `getpgid()`: Get process group ID

## Compilation and Execution

```bash
# Compile
gcc getpid_example.c -o getpid_example

# Run
./getpid_example

# Check PIDs while running
ps -f | grep getpid_example
```

## Summary

```c
pid_t my_pid = getpid();      // Current process ID
pid_t parent_pid = getppid(); // Parent process ID
```

Key points:
- Every process has a unique PID
- `getpid()` returns current process ID
- `getppid()` returns parent process ID
- These calls never fail
- Useful for logging, debugging, and IPC
- Child's PPID equals parent's PID
- Orphaned processes are adopted by init (PID 1)
