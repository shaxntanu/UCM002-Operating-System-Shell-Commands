# Banker's Algorithm for Deadlock Avoidance

Banker's Algorithm decides whether a resource request can be granted while preserving a
safe path for all processes to finish.

## Resource data

The example has processes P0, P1, and P2, and resource types A, B, C, and D. The vectors and
matrices are:

```text
Available: [1, 1, 1, 1]

Allocation       Max              Need = Max - Allocation
P0 [1, 0, 0, 0]  P0 [2, 0, 0, 0]  P0 [1, 0, 0, 0]
P1 [0, 1, 0, 0]  P1 [2, 2, 1, 1]  P1 [2, 1, 1, 1]
P2 [0, 0, 1, 1]  P2 [1, 0, 1, 1]  P2 [1, 0, 0, 0]
```

Each vector lists the counts of A, B, C, and D, in that order.

## Safety check

The algorithm copies `Available` into a temporary `Work` vector. Whenever an unfinished
process has `Need <= Work` for every resource type, the algorithm marks it finished and adds
its currently allocated resources back to `Work`. Finding an order that finishes every
process proves that the state is safe.

For the initial data, one safe sequence is:

```text
P0 -> P1 -> P2
```

The program calculates `Need` and the sequence instead of assuming them.

## Check a request

For a process request, the program first checks:

```text
Request <= Need[process]
Request <= Available
```

If both conditions hold, it temporarily applies the request and runs the safety check. A
safe result keeps the allocation. An unsafe result restores the old `Available`,
`Allocation`, and `Need` values and rejects the request.

The program uses the same request vector `[1, 0, 0, 0]` for both cases:

| Menu choice | Request | Result |
|-------------|---------|--------|
| `1` | P0 requests one A | Granted; a safe sequence remains |
| `2` | P1 requests one A | Rejected; the temporary state is unsafe and rolled back |

Run the program again to start each case from the original resource data.

## Run it

```bash
cd lab6/programs
make
./bankers
make clean
```
