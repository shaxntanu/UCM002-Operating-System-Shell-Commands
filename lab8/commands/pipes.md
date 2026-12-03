# Inter-Process Communication with Ordinary Pipes

A pipe is a one-way byte-stream channel between processes. A common pattern is to create
the pipe before `fork()`, so the parent and child inherit file descriptors for its two ends.

## Pipe descriptors and system calls

```c
int fd[2];
pipe(fd);
```

- `fd[0]` is the read end.
- `fd[1]` is the write end.
- `fork()` creates the child process.
- `write()` sends bytes and `read()` receives them.
- `close()` releases an unused end. Closing every unused copy is necessary for readers to
  observe end-of-file.
- `wait()` or `waitpid()` lets the parent collect the child's status.

## Parent-to-child example

The included program follows this sequence:

1. The parent creates a pipe with `pipe(fd)`.
2. The parent calls `fork()`.
3. The child closes `fd[1]` and reads from `fd[0]` until end-of-file.
4. The parent closes `fd[0]`, writes a message to `fd[1]`, and closes it.
5. The parent waits for the child to exit.

Build and run it from the repository root:

```bash
cd lab8/programs
make
./pipe_demo
make clean
```

The message is sent as bytes; an ordinary pipe does not preserve message boundaries. A
successful `read()` may return fewer bytes than requested, so the example reads until the
writer closes its end.

## Ordinary pipe and named FIFO

| Ordinary pipe | Named FIFO |
|---------------|------------|
| Created with `pipe()` | Created with `mkfifo()` or the `mkfifo` command |
| Usually shared by related processes, often after `fork()` | Unrelated processes can open the same filesystem path |
| Exists through open file descriptors | Has a name in the filesystem |
| Usually one-way | Usually one-way |

For example, the shell command `mkfifo demo.fifo` creates a named FIFO called `demo.fifo`.
Remove that FIFO with `rm demo.fifo` after the processes using it have closed it.
