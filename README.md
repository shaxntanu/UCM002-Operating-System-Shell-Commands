# Operating System Shell Commands

Shell commands and Operating Systems lab topics, organized into lab-wise modules.

## Repository Structure

This repository is organized into labs, each covering specific shell commands and concepts:

- **Lab 1**: Basic navigation, file listing, and paths with spaces
- **Lab 2**: cat command, file operations, and redirection
- **Lab 3**: System calls and process management
- **Lab 4**: Threads and concurrent programming
- **Lab 5**: CPU scheduling algorithms
- **Lab 6**: Banker's Algorithm and deadlock avoidance
- **Lab 7**: Orphan and zombie processes
- **Lab 8**: Inter-process communication with ordinary pipes
- **Lab 9**: Inter-process communication with message queues
- **Lab 10**: Additional shell commands and Bash programming
- **all-pdfs/**: The ten original source PDFs used for these labs

## Labs Overview

### Lab 1: Basic Shell Commands and Navigation
- pwd, cd, ls commands
- Directory navigation (cd .., cd ~)
- Listing files with options (`ls -l`, `ls -a`, `ls -lS`, `ls -R`, `ls -t`, and more)
- Logical and physical paths (`pwd -L`, `pwd -P`)
- Handling paths with spaces (quoting and escaping)
- Manual pages (man)
- Clear screen

### Lab 2: cat Command and Redirection
- Displaying file contents
- Concatenating multiple files
- `cat` display options (`-n`, `-b`, `-s`, `-A`, `-E`, `-T`)
- Creating files with cat >
- Appending with cat >>
- Standard input and output (stdin/stdout)
- Redirection operators (>, >>)
- EOF signal (Ctrl+D)

### Lab 3: System Calls and Process Management
- mkdir - Creating directories
- chmod - File permissions (777, 755, 644, etc.)
- fork() - Process creation
- getpid() and getppid() - Process identification
- wait() - Parent-child synchronization
- C programming examples for each system call
- GCC setup, source editing, compilation, and execution

### Lab 4: Threads
- pthread_create() - Creating threads
- pthread_join() - Waiting for threads
- pthread_t - Thread identifiers
- Thread function format
- Concurrent programming basics
- C programming examples with pthread library

### Lab 5: CPU Scheduling
- FCFS (First Come, First Served)
- Non-preemptive SJF (Shortest Job First)
- Non-preemptive Priority scheduling
- Round Robin scheduling with a time quantum
- Gantt chart and waiting/turnaround time calculations

### Lab 6: Banker's Algorithm
- Calculate the Need matrix
- Find a safe sequence
- Grant a safe request or reject and roll back an unsafe request

### Lab 7: Orphan and Zombie Processes
- Observe a child after its parent exits
- Inspect a zombie before the parent calls `waitpid()`

### Lab 8: Inter-Process Communication with Pipes
- Create a pipe and communicate from parent to child
- Close unused descriptors and read until end-of-file
- Compare ordinary pipes with named FIFOs

### Lab 9: Inter-Process Communication with Message Queues
- Create a System V message queue
- Send and receive typed messages
- Inspect queues with `ipcs` and remove them with `ipcrm`

### Lab 10: Shell Commands and Programming
- `expr`, `locate`, `type`, `ping`, `help`, and command chaining
- Vim editing keys, permissions, paths, and session commands
- Bash input, arithmetic, decisions, loops, and string comparison
- Nine small Bash script examples

## PDF-to-Lab Coverage

| Source PDF | Covered in |
|------------|------------|
| [Banker_s Algorithm.pdf](all-pdfs/Banker_s%20Algorithm.pdf) | [Lab 6](lab6/) |
| [Basic commands.pdf](all-pdfs/Basic%20commands.pdf) | [Lab 1](lab1/), [Lab 2](lab2/), [Lab 3](lab3/) |
| [Fork().pdf](all-pdfs/Fork%28%29.pdf) | [Lab 3](lab3/) |
| [LAB Basic Commands.pdf](all-pdfs/LAB%20Basic%20Commands.pdf) | [Lab 1](lab1/), [Lab 3](lab3/), [Lab 10](lab10/) |
| [msg queues.pdf](all-pdfs/msg%20queues.pdf) | [Lab 9](lab9/) |
| [Orphan and Zombie.pdf](all-pdfs/Orphan%20and%20Zombie.pdf) | [Lab 7](lab7/) |
| [PIPE.pdf](all-pdfs/PIPE.pdf) | [Lab 8](lab8/) |
| [Scheduling algorithms.pdf](all-pdfs/Scheduling%20algorithms.pdf) | [Lab 5](lab5/) |
| [Shell Programming.pdf](all-pdfs/Shell%20Programming.pdf) | [Lab 10](lab10/) |
| [Threads.pdf](all-pdfs/Threads.pdf) | [Lab 4](lab4/) |

## Quick Start

Navigate to any lab and run the demo script:

```bash
# Lab 1
cd lab1/scripts
bash lab1_demo.sh

# Lab 2
cd lab2/scripts
bash lab2_demo.sh

# Lab 3
cd lab3/scripts
bash lab3_demo.sh
```

For Lab 3, you can also compile and run individual C programs:

```bash
cd lab3/programs
make              # Compile all programs
./fork_example    # Run specific example
make clean        # Clean up compiled files
```

For Lab 4, compile and run thread programs:

```bash
cd lab4/programs
make              # Compile all programs
./thread1         # Run specific example (must use -pthread flag)
make clean        # Clean up compiled files
```

For Lab 5, compile and run the CPU scheduler:

```bash
cd lab5/programs
make
./cpu_scheduling
make clean
```

For Labs 6 through 9, compile and run the C examples from each lab's `programs` directory:

```bash
cd lab6/programs
make
./bankers
make clean
```

Use the same `make`, run, and `make clean` pattern in `lab7/programs`, `lab8/programs`, and
`lab9/programs`. Lab 7's zombie example pauses for 15 seconds so it can be inspected from a
second terminal.

Run a Lab 10 Bash example from the repository root:

```bash
bash lab10/scripts/fibonacci.sh
```

## Repository Structure

```
Operating-System-Shell-Commands/
├── README.md                    # This file
├── lab1/                        # Basic commands and navigation
│   ├── README.md
│   ├── commands/
│   └── scripts/
├── lab2/                        # cat, file display, and redirection
│   ├── README.md
│   ├── commands/
│   └── scripts/
├── lab3/                        # System calls and process management
│   ├── README.md
│   ├── commands/
│   ├── programs/
│   └── scripts/
├── lab4/                        # Threads
│   ├── README.md
│   ├── commands/
│   └── programs/
├── lab5/                        # CPU scheduling
│   ├── README.md
│   └── programs/
├── lab6/                        # Banker's Algorithm
│   ├── README.md
│   ├── commands/
│   └── programs/
├── lab7/                        # Orphan and zombie processes
│   ├── README.md
│   ├── commands/
│   └── programs/
├── lab8/                        # Ordinary pipes
│   ├── README.md
│   ├── commands/
│   └── programs/
├── lab9/                        # System V message queues
│   ├── README.md
│   ├── commands/
│   └── programs/
├── lab10/                       # Shell commands and Bash programming
│   ├── README.md
│   ├── commands/
│   └── scripts/
└── all-pdfs/                    # Original PDF source material, unchanged
    ├── Banker_s Algorithm.pdf
    ├── Basic commands.pdf
    ├── Fork().pdf
    ├── LAB Basic Commands.pdf
    ├── msg queues.pdf
    ├── Orphan and Zombie.pdf
    ├── PIPE.pdf
    ├── Scheduling algorithms.pdf
    ├── Shell Programming.pdf
    └── Threads.pdf
```

## Shell → Kernel → Hardware

When you run a command, it goes through multiple layers:

```
User (types command)
    ↓
Shell (command-line interface: bash, zsh, etc.)
    ↓
Program/Command (ls, cat, pwd, etc.)
    ↓
Kernel (core of Operating System)
    ↓
Hardware / File System
```

**How it works:**

**User** enters a command like `ls -l`

**Shell** is the command-line interface that:
- Reads and parses the command
- Handles quoting and escaping
- Handles redirection (`>`, `>>`)
- Locates and executes the program

**Program/Command** performs the requested operation:
- Commands like `ls`, `cat`, `pwd` are programs
- The shell starts these programs

**Kernel** is the core of the operating system:
- Manages CPU, memory, processes
- Controls file system operations
- Manages hardware access
- Provides system calls for programs

**Hardware/File System**:
- Physical storage devices
- CPU, memory, I/O devices
- Kernel provides controlled access to these resources

**Example:** When you run `cat hello.c`:
1. You type the command
2. Shell parses it and finds the `cat` program
3. Shell starts `cat` with `hello.c` as an argument
4. `cat` asks the kernel to read the file
5. Kernel reads data from the file system/disk
6. Data flows back: Hardware → Kernel → cat → Shell → Terminal

---

For detailed lab-wise documentation and examples, navigate to the respective lab folders.
