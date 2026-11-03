#include <stdio.h>
#include <stdlib.h>
#define MAX 100
// Structure to store process information
struct Process {
 int pid;
 int at; // Arrival Time
 int bt; // Burst Time
 int priority;
 int ct; // Completion Time
 int wt; // Waiting Time
 int tat; // Turnaround Time
 int remaining; // Remaining Burst Time
};
// Structure to store Gantt Chart information
struct Segment {
 int pid;
 int start;
 int end;
};
// Display Gantt Chart
void displayGantt(struct Segment g[], int count) {
 printf("\nGantt Chart:\n");
 for (int i = 0; i < count; i++) {
 printf("| ");
 if (g[i].pid == -1)
 printf("IDLE ");
 else
 printf("P%d ", g[i].pid);
 }
 printf("|\n");
 if (count > 0) {
 printf("%d", g[0].start);
 for (int i = 0; i < count; i++) {
 printf("\t%d", g[i].end);
 }
 printf("\n");
 }
}
// Display process details and average times
void displayResults(struct Process p[], int n) {
 float totalWT = 0, totalTAT = 0;
 printf("\nProcess\tAT\tBT\tPriority\tCT\tWT\tTAT\n");
 for (int i = 0; i < n; i++) {
 printf("P%d\t%d\t%d\t%d\t\t%d\t%d\t%d\n",
 p[i].pid,
 p[i].at,
 p[i].bt,
 p[i].priority,
 p[i].ct,
 p[i].wt,
 p[i].tat);
 totalWT += p[i].wt;
 totalTAT += p[i].tat;
 }
 printf("\nAverage Waiting Time = %.2f",
 totalWT / n);
 printf("\nAverage Turnaround Time = %.2f\n",
 totalTAT / n);
}
// Add a segment to the Gantt Chart
void addSegment(struct Segment g[], int *count,
 int pid, int start, int end) {
 // Merge consecutive segments of the same process
 if (*count > 0 &&
 g[*count - 1].pid == pid &&
 g[*count - 1].end == start) {
 g[*count - 1].end = end;
 return;
 }
 g[*count].pid = pid;
 g[*count].start = start;
 g[*count].end = end;
 (*count)++;
}
// FCFS Scheduling
void FCFS(struct Process p[], int n) {
 struct Segment g[MAX * 2];
 int count = 0;
 int time = 0;
 // Sort processes by Arrival Time
 for (int i = 0; i < n - 1; i++) {
 for (int j = i + 1; j < n; j++) {
 if (p[i].at > p[j].at) {
 struct Process temp = p[i];
 p[i] = p[j];
 p[j] = temp;
 }
 }
 }
 for (int i = 0; i < n; i++) {
 if (time < p[i].at) {
 addSegment(g, &count, -1, time, p[i].at);
 time = p[i].at;
 }
 int start = time;
 time += p[i].bt;
 p[i].ct = time;
 p[i].tat = p[i].ct - p[i].at;
 p[i].wt = p[i].tat - p[i].bt;
 addSegment(g, &count, p[i].pid,
 start, time);
 }
 printf("\n--- FCFS Scheduling ---\n");
 displayGantt(g, count);
 displayResults(p, n);
}
// Non-Preemptive SJF Scheduling
void SJF(struct Process p[], int n) {
 struct Segment g[MAX * 2];
 int count = 0;
 int completed[MAX] = {0};
 int time = 0;
 int done = 0;
 while (done < n) {
 int index = -1;
 // Find shortest job among arrived processes
 for (int i = 0; i < n; i++) {
 if (!completed[i] && p[i].at <= time) {
 if (index == -1 || p[i].bt < p[index].bt) {
 index = i;
 }
 else if (p[i].bt == p[index].bt &&
 (p[i].at < p[index].at ||
 (p[i].at == p[index].at &&
 p[i].pid < p[index].pid))) {
 index = i;
 }
 }
 }
 // If no process has arrived, move time forward
 if (index == -1) {
 int next = -1;
 for (int i = 0; i < n; i++) {
 if (!completed[i] &&
 (next == -1 || p[i].at < p[next].at)) {
 next = i;
 }
 }
 addSegment(g, &count, -1, time, p[next].at);
 time = p[next].at;
 continue;
 }
 int start = time;
 time += p[index].bt;
 p[index].ct = time;
 p[index].tat = p[index].ct - p[index].at;
 p[index].wt = p[index].tat - p[index].bt;
 completed[index] = 1;
 done++;
 addSegment(g, &count, p[index].pid,
 start, time);
 }
 printf("\n--- SJF Scheduling ---\n");
 displayGantt(g, count);
 displayResults(p, n);
}
// Non-Preemptive Priority Scheduling
void Priority(struct Process p[], int n) {
 struct Segment g[MAX * 2];
 int count = 0;
 int completed[MAX] = {0};
 int time = 0;
 int done = 0;
 while (done < n) {
 int index = -1;
 // Find highest priority among arrived processes
 // Smaller priority number means higher priority
 for (int i = 0; i < n; i++) {
 if (!completed[i] && p[i].at <= time) {
 if (index == -1 || p[i].priority < p[index].priority) {
 index = i;
 }
 else if (p[i].priority == p[index].priority &&
 (p[i].at < p[index].at ||
 (p[i].at == p[index].at &&
 p[i].pid < p[index].pid))) {
 index = i;
 }
 }
 }
 // If no process has arrived, move time forward
 if (index == -1) {
 int next = -1;
 for (int i = 0; i < n; i++) {
 if (!completed[i] &&
 (next == -1 || p[i].at < p[next].at)) {
 next = i;
 }
 }
 addSegment(g, &count, -1, time, p[next].at);
 time = p[next].at;
 continue;
 }
 int start = time;
 time += p[index].bt;
 p[index].ct = time;
 p[index].tat = p[index].ct - p[index].at;
 p[index].wt = p[index].tat - p[index].bt;
 completed[index] = 1;
 done++;
 addSegment(g, &count, p[index].pid,
 start, time);
 }
 printf("\n--- Priority Scheduling ---\n");
 displayGantt(g, count);
 displayResults(p, n);
}
// Round Robin Scheduling
void RoundRobin(struct Process p[], int n, int quantum) {
 struct Segment *g;
 int count = 0;
 // Maximum possible execution segments
 int totalBT = 0;
 for (int i = 0; i < n; i++) {
 totalBT += p[i].bt;
 p[i].remaining = p[i].bt;
 }
 g = malloc((totalBT + n + 1) * sizeof(struct Segment));
 if (g == NULL) {
 printf("Memory allocation failed!\n");
 return;
 }
 // Circular ready queue
 int queue[MAX + 1];
 int front = 0, rear = 0;
 int time = 0;
 int completed = 0;
 int visited[MAX] = {0};
 // Add processes arriving at or before current time
 while (1) {
 int added = 0;
 for (int i = 0; i < n; i++) {
 if (!visited[i] && p[i].at <= time) {
 queue[rear] = i;
 rear = (rear + 1) % (MAX + 1);
 visited[i] = 1;
 added = 1;
 }
 }
 if (front != rear)
 break;
 if (!added) {
 int next = -1;
 for (int i = 0; i < n; i++) {
 if (!visited[i] &&
 (next == -1 || p[i].at < p[next].at)) {
 next = i;
 }
 }
 if (next == -1)
 break;
 addSegment(g, &count, -1, time, p[next].at);
 time = p[next].at;
 }
 }
 while (completed < n) {
 if (front == rear) {
 int next = -1;
 for (int i = 0; i < n; i++) {
 if (!visited[i] &&
 (next == -1 || p[i].at < p[next].at)) {
 next = i;
 }
 }
 if (p[next].at > time) {
 addSegment(g, &count, -1, time, p[next].at);
 time = p[next].at;
 }
 for (int i = 0; i < n; i++) {
 if (!visited[i] && p[i].at <= time) {
 queue[rear] = i;
 rear = (rear + 1) % (MAX + 1);
 visited[i] = 1;
 }
 }
 }
 int index = queue[front];
 front = (front + 1) % (MAX + 1);
 int start = time;
 // Execute for quantum or remaining burst time
 int execute;
 if (p[index].remaining > quantum)
 execute = quantum;
 else
 execute = p[index].remaining;
 time += execute;
 p[index].remaining -= execute;
 addSegment(g, &count, p[index].pid,
 start, time);
 // Add newly arrived processes first
 for (int i = 0; i < n; i++) {
 if (!visited[i] && p[i].at <= time) {
 queue[rear] = i;
 rear = (rear + 1) % (MAX + 1);
 visited[i] = 1;
 }
 }
 // Check whether current process is completed
 if (p[index].remaining == 0) {
 p[index].ct = time;
 p[index].tat = p[index].ct - p[index].at;
 p[index].wt = p[index].tat - p[index].bt;
 completed++;
 }
 else {
 // Give remaining CPU time in next round
 queue[rear] = index;
 rear = (rear + 1) % (MAX + 1);
 }
 }
 printf("\n--- Round Robin Scheduling ---\n");
 displayGantt(g, count);
 displayResults(p, n);
 free(g);
}
// Main Function
int main() {
 struct Process p[MAX];
 int n, choice, quantum;
 printf("====================================\n");
 printf(" CPU SCHEDULING ALGORITHMS\n");
 printf("====================================\n");
 printf("Enter number of processes: ");
 if (scanf("%d", &n) != 1) {
 printf("Invalid input!\n");
 return 1;
 }
 if (n <= 0 || n > MAX) {
 printf("Invalid number of processes!\n");
 return 1;
 }
 // Input process information
 for (int i = 0; i < n; i++) {
 p[i].pid = i + 1;
 printf("\nEnter Arrival Time of P%d: ", i + 1);
 if (scanf("%d", &p[i].at) != 1) {
 printf("Invalid input!\n");
 return 1;
 }
 printf("Enter Burst Time of P%d: ", i + 1);
 if (scanf("%d", &p[i].bt) != 1) {
 printf("Invalid input!\n");
 return 1;
 }
 printf("Enter Priority of P%d: ", i + 1);
 if (scanf("%d", &p[i].priority) != 1) {
 printf("Invalid input!\n");
 return 1;
 }
 if (p[i].at < 0 || p[i].bt <= 0) {
 printf("Invalid Arrival Time or Burst Time!\n");
 return 1;
 }
 }
 // Display menu
 printf("\n========== MENU ==========\n");
 printf("1. FCFS Scheduling\n");
 printf("2. SJF Scheduling\n");
 printf("3. Priority Scheduling\n");
 printf("4. Round Robin Scheduling\n");
 printf("==========================\n");
 printf("Enter your choice: ");
 if (scanf("%d", &choice) != 1) {
 printf("Invalid input!\n");
 return 1;
 }
 switch (choice) {
 case 1:
 FCFS(p, n);
 break;
 case 2:
 SJF(p, n);
 break;
 case 3:
 Priority(p, n);
 break;
 case 4:
 printf("Enter Time Quantum: ");
 if (scanf("%d", &quantum) != 1) {
 printf("Invalid input!\n");
 return 1;
 }
 if (quantum <= 0) {
 printf("Invalid Time Quantum!\n");
 return 1;
 }
 RoundRobin(p, n, quantum);
 break;
 default:
 printf("Invalid choice!\n");
 }
 return 0;
}
