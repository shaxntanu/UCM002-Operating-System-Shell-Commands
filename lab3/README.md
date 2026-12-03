# Lab 3: System Calls and Process Management

System calls for directory creation, file permissions, and process management in Linux.

## Experiments Covered

### Directory and File Operations
- **mkdir** - Create directories
- **chmod** - Change file permissions

### Process Management
- **fork()** - Create child processes
- **getpid()** - Get process ID
- **getppid()** - Get parent process ID
- **wait()** - Wait for child process termination

## Quick Reference

| Command/Function | Purpose | Example |
|------------------|---------|---------|
| `mkdir dir` | Create directory | `mkdir ABCD` |
| `mkdir -p dir/subdir` | Create nested directories | `mkdir -p test/subdir` |
| `mkdir --parents dir/subdir` | Long form of `mkdir -p` | `mkdir --parents test/subdir` |
| `mkdir --verbose dir` | Print each created directory | `mkdir --verbose testdir` |
| `chmod 755 file` | Change file permissions | `chmod 755 script.sh` |
| `fork()` | Create new process | Returns PID in parent, 0 in child |
| `getpid()` | Get current process ID | Returns current PID |
| `getppid()` | Get parent process ID | Returns parent PID |
| `wait()` | Wait for child process | Blocks until child exits |

## File Permissions

Linux file permissions use a 3-digit octal notation:

| Permission | Binary | Octal | Meaning |
|------------|--------|-------|---------|
| rwx | 111 | 7 | Read, write, execute |
| rw- | 110 | 6 | Read, write |
| r-x | 101 | 5 | Read, execute |
| r-- | 100 | 4 | Read only |
| -wx | 011 | 3 | Write, execute |
| -w- | 010 | 2 | Write only |
| --x | 001 | 1 | Execute only |
| --- | 000 | 0 | No permissions |

### Common Permission Patterns

- **755** (rwxr-xr-x): Owner can read/write/execute, others can read/execute (typical for scripts)
- **644** (rw-r--r--): Owner can read/write, others can read (typical for files)
- **777** (rwxrwxrwx): Everyone can do everything (insecure, avoid in production)

## Process Concepts

### fork()
Creates a new process by duplicating the calling process.

**Return values:**
- **< 0**: Error occurred
- **= 0**: Code executing in child process
- **> 0**: Code executing in parent process (returns child's PID)

### Process IDs
- **PID**: Unique identifier for each process
- **PPID**: Parent Process ID (PID of the parent)

### wait()
Makes parent process wait until child process terminates. Prevents zombie processes.

## Running the Examples

### Check or install the C build tools

```bash
gcc --version
sudo apt update
sudo apt install build-essential
```

Run the installation commands only if GCC is missing. See
[c-setup-and-compile.md](commands/c-setup-and-compile.md) for the full setup and compile
workflow.

### Compile C programs:
```bash
cd lab3/programs
gcc mkdir_example.c -o mkdir_example
gcc chmod_example.c -o chmod_example
gcc fork_example.c -o fork_example
gcc getpid_example.c -o getpid_example
gcc wait_example.c -o wait_example
```

### Run programs:
```bash
./mkdir_example
./chmod_example
./fork_example
./getpid_example
./wait_example
```

### Run demo script:
```bash
cd lab3/scripts
bash lab3_demo.sh
```

## Documentation

Detailed documentation for each command/system call is available in the `commands/` directory:

- [mkdir.md](commands/mkdir.md) - Creating Directories
- [chmod.md](commands/chmod.md) - File Permissions
- [fork.md](commands/fork.md) - Process Creation
- [fork-tutorial.md](commands/fork-tutorial.md) - Step-by-step fork() Tutorial (from Fork PDF)
- [process-ids.md](commands/process-ids.md) - getpid() and getppid()
- [wait.md](commands/wait.md) - Parent-Child Synchronization
- [c-setup-and-compile.md](commands/c-setup-and-compile.md) - Create, compile, and run a C program

C program examples are in the `programs/` directory.
