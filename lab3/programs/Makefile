# Makefile for Lab 3 Programs
# Compile all C programs for system calls and process management

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGETS = mkdir_example chmod_example fork_example getpid_example wait_example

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
