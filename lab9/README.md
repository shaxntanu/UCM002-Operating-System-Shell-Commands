# Lab 9: Inter-Process Communication with Message Queues

System V message queues let processes exchange typed messages through a queue managed by
the operating system. This example creates a queue, forks a child, sends one message from
the parent, receives it in the child, then removes the queue.

## Build and run

```bash
cd lab9/programs
make
./message_queue
make clean
```

The program creates its queue with owner-only permissions and removes it after the child
finishes. The guide also documents `ipcs` and `ipcrm` for inspecting or removing queues.

## Files

- [Message queue guide](commands/message-queues.md) - API calls, cleanup, and shell commands
- [message_queue.c](programs/message_queue.c) - parent-to-child message example
- [Makefile](programs/Makefile) - build and cleanup targets
