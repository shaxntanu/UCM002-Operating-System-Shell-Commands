# Makefile for Lab 4 Programs
# Compile all C programs for threads

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
PTHREAD_FLAG = -pthread
TARGETS = normal thread1 thread1_numbers two hello_goodbye counting

.PHONY: all clean

all: $(TARGETS)

normal: normal.c
	$(CC) $(CFLAGS) -o normal normal.c

thread1: thread1.c
	$(CC) $(CFLAGS) -o thread1 thread1.c $(PTHREAD_FLAG)

thread1_numbers: thread1_numbers.c
	$(CC) $(CFLAGS) -o thread1_numbers thread1_numbers.c $(PTHREAD_FLAG)

two: two.c
	$(CC) $(CFLAGS) -o two two.c $(PTHREAD_FLAG)

hello_goodbye: hello_goodbye.c
	$(CC) $(CFLAGS) -o hello_goodbye hello_goodbye.c $(PTHREAD_FLAG)

counting: counting.c
	$(CC) $(CFLAGS) -o counting counting.c $(PTHREAD_FLAG)

clean:
	rm -f $(TARGETS)
	rm -f *.o

help:
	@echo "Lab 4 Makefile"
	@echo ""
	@echo "Usage:"
	@echo "  make         - Compile all programs"
	@echo "  make clean   - Remove compiled programs"
	@echo "  make help    - Show this help message"
	@echo ""
	@echo "Programs:"
	@echo "  normal            - Normal C program (no threads)"
	@echo "  thread1           - First thread demonstration"
	@echo "  thread1_numbers   - Thread printing 1 to 5"
	@echo "  two               - Two threads demonstration"
	@echo "  hello_goodbye     - Hello/Goodbye threads"
	@echo "  counting          - Thread counting example"
	@echo ""
	@echo "Note: All pthread programs are compiled with -pthread flag"

