# Lab 5: CPU Scheduling

This lab compares four CPU scheduling algorithms using a Gantt chart and per-process timing results.

## Algorithms

- **FCFS** - First Come, First Served
- **SJF** - Non-preemptive Shortest Job First
- **Priority** - Non-preemptive priority scheduling; a smaller number means higher priority
- **Round Robin** - Preemptive scheduling using a time quantum

## Build and run

```bash
cd lab5/programs
make
./cpu_scheduling
make clean
```

Enter each process's arrival time, burst time, and priority, then choose an algorithm. Round Robin also asks for a time quantum.
