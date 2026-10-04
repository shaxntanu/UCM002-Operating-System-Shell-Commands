# Lab 4: Threads

Introduction to threads in C using the pthread library.

## Overview

A thread is like a worker. A program can have one worker or many workers. If we create two workers, both can do different jobs.

```
      PROGRAM
         |
    ---------------
    |             |
Worker 1      Worker 2
Thread 1      Thread 2
```

## Experiments Covered

### Basic Threading Concepts
- **pthread_create()** - Create a thread
- **pthread_join()** - Wait for a thread to finish
- **pthread_t** - Thread identifier
- **void *work(void *arg)** - Thread function format

## Quick Reference

| Function | Purpose | Key Point |
|----------|---------|-----------|
| `pthread_create()` | Start a thread | CREATE = START |
| `pthread_join()` | Wait for thread | JOIN = WAIT |
| `pthread_t` | Thread variable | Holds thread identifier |

## Compilation

All pthread programs must be compiled with the `-pthread` flag:

```bash
gcc program.c -o program -pthread
```

## Running the Examples

### Compile programs:
```bash
cd lab4/programs
gcc normal.c -o normal
gcc thread1.c -o thread1 -pthread
gcc two.c -o two -pthread
```

### Run programs:
```bash
./normal
./thread1
./two
```

### Using Makefile:
```bash
cd lab4/programs
make              # Compile all programs
make clean        # Clean up compiled files
```

## Key Concepts

### 1. Thread Creation
```c
pthread_t t;
pthread_create(&t, NULL, work, NULL);
```

### 2. Thread Function
```c
void *work(void *arg)
{
    // Thread's job
    return NULL;
}
```

### 3. Waiting for Thread
```c
pthread_join(t, NULL);
```

### 4. Thread Execution Order

When multiple threads are created, the OS scheduler decides which thread runs first. The order is **not fixed** and can vary between executions.

## Important Notes

### pthread Library
All thread programs must:
1. Include `<pthread.h>`
2. Compile with `-pthread` flag
3. Use the standard thread function format: `void *work(void *arg)`

### Thread Independence
- Threads run independently
- The OS decides when each thread gets CPU time
- Output order from multiple threads is unpredictable
- Both threads are independent workers

## Documentation

Detailed documentation is available in the `commands/` directory:

- [threads-tutorial.md](commands/threads-tutorial.md) - Step-by-step threads tutorial (from Threads PDF)

C program examples are in the `programs/` directory.

## Summary

**Key Points:**
- `pthread_create()` = Start the worker
- `pthread_join()` = Wait for the worker  
- Threads allow concurrent execution
- The OS scheduler controls thread execution order
- Always compile with `-pthread` flag

