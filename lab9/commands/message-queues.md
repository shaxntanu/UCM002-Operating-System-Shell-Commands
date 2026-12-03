# Inter-Process Communication with Message Queues

A System V message queue is an operating-system-managed IPC channel. A sender places a
typed message in the queue, and a receiver reads a matching message.

## Main system calls

| Call | Purpose |
|------|---------|
| `msgget()` | Create or access a message queue |
| `msgsnd()` | Send a message |
| `msgrcv()` | Receive a message, optionally selecting its type |
| `msgctl()` | Control or remove a queue |
| `fork()` | Create a child process for the example |
| `wait()` / `waitpid()` | Let the parent collect the child's status |

A System V message structure begins with a `long` message type:

```c
struct message {
    long msg_type;
    char msg_text[128];
};
```

The size passed to `msgsnd()` and `msgrcv()` counts the message text bytes and excludes the
leading `long` type field.

## Example flow

The included program uses `msgget(IPC_PRIVATE, IPC_CREAT | 0600)` to create a private queue
that only the owner can access. The parent sends a type-1 message with `msgsnd()`. The child
receives type 1 with `msgrcv()`. After the child exits, the parent removes the queue with
`msgctl(..., IPC_RMID, ...)`.

Build and run it:

```bash
cd lab9/programs
make
./message_queue
make clean
```

The queue is removed automatically by the program. If a failed or interrupted run leaves a
queue behind, inspect the queue list and remove only a queue you own and recognize.

## Inspect and remove queues

```bash
ipcs -q
ipcs -q -i QUEUE_ID
ipcrm -q QUEUE_ID
```

Replace `QUEUE_ID` with the ID shown by `ipcs`. The last command permanently removes that
queue, so check the ID before using it. Do not remove queues belonging to unrelated
programs.

## Message queue and ordinary pipe

| Ordinary pipe | Message queue |
|---------------|---------------|
| Uses `pipe()`, `read()`, and `write()` | Uses `msgget()`, `msgrcv()`, and `msgsnd()` |
| Transfers a byte stream | Stores separate messages with types |
| Commonly used between related processes | Can be shared with other processes that have queue access |
