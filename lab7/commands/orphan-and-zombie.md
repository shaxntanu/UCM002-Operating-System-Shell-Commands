# Orphan and Zombie Processes

An orphan and a zombie describe different relationships between a child process and its
parent.

| State | What happened | How it ends |
|-------|---------------|-------------|
| Orphan | The parent exits while the child is still running | The system reparents the child; it exits normally later |
| Zombie | The child exits while the parent has not collected its status | The parent calls `wait()` or `waitpid()` to reap it |

An orphan is still running. A zombie has already stopped running and retains a process-table
entry until it is reaped. A zombie is not removed by sending it a signal; its parent must
collect the exit status or itself terminate.

## Observe an orphan

Build and run the example:

```bash
cd lab7/programs
make orphan
./orphan
```

The parent prints its ID and exits. The child sleeps briefly, then prints its own ID and the
ID of its current parent. The new parent is commonly PID 1, but a service manager or system
subreaper may adopt it instead.

## Observe a zombie

Start the example:

```bash
make zombie
./zombie
```

While the parent is sleeping, note the child PID printed by the program. In a second
terminal, inspect it before the 15-second delay ends:

```bash
ps -o pid,ppid,state,cmd -p CHILD_PID
```

Replace `CHILD_PID` with the number printed by the program. A zombie appears with state `Z`
and often a command label ending in `<defunct>`. The parent then calls `waitpid()`, collects
the exit status, and the zombie entry disappears.

To list zombie states visible to your account, you can also use:

```bash
ps -el | grep ' Z'
```

This can display zombies from unrelated programs too. Do not leave a parent process sleeping
indefinitely; the lab example uses a fixed delay and reaps its child automatically.
