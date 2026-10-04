# Makefile for Lab 3 Programs
# Compile all C programs for system calls and process management

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGETS = mkdir_example chmod_example fork_example getpid_example wait_example \
          hello fork1 fork2 pid ppid wait fork_tree

.PHONY: all clean

all: $(TARGETS)

mkdir_example: mkdir_example.c
	$(CC) $(CFLAGS) -o mkdir_example mkdir_example.c

chmod_example: chmod_example.c
	$(CC) $(CFLAGS) -o chmod_example chmod_example.c

fork_example: fork_example.c
	$(CC) $(CFLAGS) -o fork_example fork_example.c

getpid_example: getpid_example.c
	$(CC) $(CFLAGS) -o getpid_example getpid_example.c

wait_example: wait_example.c
	$(CC) $(CFLAGS) -o wait_example wait_example.c

# Tutorial examples from Fork PDF
hello: hello.c
	$(CC) $(CFLAGS) -o hello hello.c

fork1: fork1.c
	$(CC) $(CFLAGS) -o fork1 fork1.c

fork2: fork2.c
	$(CC) $(CFLAGS) -o fork2 fork2.c

pid: pid.c
	$(CC) $(CFLAGS) -o pid pid.c

ppid: ppid.c
	$(CC) $(CFLAGS) -o ppid ppid.c

wait: wait.c
	$(CC) $(CFLAGS) -o wait wait.c

fork_tree: fork_tree.c
	$(CC) $(CFLAGS) -o fork_tree fork_tree.c

clean:
	rm -f $(TARGETS)
	rm -f *.o
	rm -rf test_dir private_dir dir_* test_file.txt

help:
	@echo "Lab 3 Makefile"
	@echo ""
	@echo "Usage:"
	@echo "  make         - Compile all programs"
	@echo "  make clean   - Remove compiled programs and test files"
	@echo "  make help    - Show this help message"
	@echo ""
	@echo "Programs:"
	@echo "  mkdir_example   - mkdir() system call demo"
	@echo "  chmod_example   - chmod() system call demo"
	@echo "  fork_example    - fork() system call demo"
	@echo "  getpid_example  - getpid()/getppid() demo"
	@echo "  wait_example    - wait() system call demo"
	@echo ""
	@echo "Tutorial Programs (from Fork PDF):"
	@echo "  hello           - Simple hello program"
	@echo "  fork1           - Basic fork demonstration"
	@echo "  fork2           - Fork return value"
	@echo "  pid             - Process ID demonstration"
	@echo "  ppid            - Parent process ID"
	@echo "  wait            - Parent-child synchronization"
	@echo "  fork_tree       - Multiple fork process tree"
