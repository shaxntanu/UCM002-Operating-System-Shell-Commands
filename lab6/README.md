# Lab 6: Banker's Algorithm

This lab uses Banker's Algorithm to check whether a resource request leaves the system in a
safe state. The C example demonstrates one request that can be granted and one that must be
rejected.

## Terms and safety rule

- **Available**: instances of each resource type that are currently free.
- **Allocation**: resources currently assigned to each process.
- **Max**: the maximum resources each process may request.
- **Need**: the resources each process still needs to finish.

For each process and resource type:

```text
Need = Max - Allocation
```

The safety check starts with `Work = Available`. It repeatedly finds an unfinished process
whose `Need` is no greater than `Work`, treats that process as finished, and adds its
allocation back to `Work`. If every process can finish, the order forms a safe sequence. If
no unfinished process can proceed, the state is unsafe. An unsafe state means completion
cannot be guaranteed; it does not prove that a deadlock has already happened.

## Build and run

```bash
cd lab6/programs
make
./bankers
make clean
```

Choose case `1` for P0's request, which is granted because the system remains safe. Choose
case `2` for P1's request, which is rejected and rolled back because no safe sequence remains.

## Files

- [Banker's Algorithm guide](commands/bankers-algorithm.md) - matrices, safety checks, and request handling
- [bankers.c](programs/bankers.c) - menu-driven C implementation
- [Makefile](programs/Makefile) - build and cleanup targets
