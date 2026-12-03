# Lab 7: Orphan and Zombie Processes

This lab demonstrates two process states using short-lived parent and child programs:

- An **orphan** continues running after its parent exits. The operating system reparents it
  to PID 1 or to a system subreaper.
- A **zombie** has exited, but its parent has not yet collected its exit status with
  `wait()` or a related call. It remains in the process table until it is reaped.

## Build and run

```bash
cd lab7/programs
make
./orphan
./zombie
make clean
```

The orphan example waits three seconds in the child so it can report its new parent ID. The
zombie example leaves the child unreaped for 15 seconds so it can be inspected from another
terminal, then calls `waitpid()` and exits. Both demonstrations clean up on their own.

## Files

- [Orphan and zombie guide](commands/orphan-and-zombie.md) - process-state definitions and observation steps
- [orphan.c](programs/orphan.c) - parent exits before the child
- [zombie.c](programs/zombie.c) - parent reaps the child after a short delay
- [Makefile](programs/Makefile) - build and cleanup targets
