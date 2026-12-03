# Lab 8: Inter-Process Communication with Pipes

An ordinary pipe passes a byte stream between related processes. This example creates a
pipe, forks a child, writes a message from the parent, and reads it in the child.

## File descriptors

```text
fd[0] = read end
fd[1] = write end
```

Each process closes the end it does not use. The parent closes its write end after sending
the message, so the child sees end-of-file and can finish reading.

## Build and run

```bash
cd lab8/programs
make
./pipe_demo
make clean
```

## Files

- [Pipes guide](commands/pipes.md) - system calls, data flow, and named FIFO comparison
- [pipe_demo.c](programs/pipe_demo.c) - parent-to-child communication
- [Makefile](programs/Makefile) - build and cleanup targets
