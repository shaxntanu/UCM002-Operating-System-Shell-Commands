#include <stdio.h>

#define PROCESS_COUNT 3
#define RESOURCE_COUNT 4

static void calculate_need(int need[PROCESS_COUNT][RESOURCE_COUNT],
                           const int max[PROCESS_COUNT][RESOURCE_COUNT],
                           const int allocation[PROCESS_COUNT][RESOURCE_COUNT])
{
    for (int process = 0; process < PROCESS_COUNT; process++) {
        for (int resource = 0; resource < RESOURCE_COUNT; resource++) {
            need[process][resource] =
                max[process][resource] - allocation[process][resource];
        }
    }
}

static void print_vector(const char *label, const int values[RESOURCE_COUNT])
{
    printf("%s: [", label);
    for (int resource = 0; resource < RESOURCE_COUNT; resource++) {
        printf("%d%s", values[resource],
               resource == RESOURCE_COUNT - 1 ? "" : ", ");
    }
    puts("]");
}

static void print_matrix(const char *label,
                         const int matrix[PROCESS_COUNT][RESOURCE_COUNT])
{
    printf("\n%s matrix (columns A B C D):\n", label);
    for (int process = 0; process < PROCESS_COUNT; process++) {
        printf("P%d: ", process);
        for (int resource = 0; resource < RESOURCE_COUNT; resource++) {
            printf("%d%s", matrix[process][resource],
                   resource == RESOURCE_COUNT - 1 ? "" : " ");
        }
        putchar('\n');
    }
}

static int can_finish(const int need[RESOURCE_COUNT],
                      const int work[RESOURCE_COUNT])
{
    for (int resource = 0; resource < RESOURCE_COUNT; resource++) {
        if (need[resource] > work[resource]) {
            return 0;
        }
    }
    return 1;
}

static int find_safe_sequence(
    const int available[RESOURCE_COUNT],
    const int allocation[PROCESS_COUNT][RESOURCE_COUNT],
    const int need[PROCESS_COUNT][RESOURCE_COUNT],
    int sequence[PROCESS_COUNT])
{
    int work[RESOURCE_COUNT];
    int finished[PROCESS_COUNT] = {0};
    int count = 0;

    for (int resource = 0; resource < RESOURCE_COUNT; resource++) {
        work[resource] = available[resource];
    }

    while (count < PROCESS_COUNT) {
        int found = 0;

        for (int process = 0; process < PROCESS_COUNT; process++) {
            if (!finished[process] && can_finish(need[process], work)) {
                for (int resource = 0; resource < RESOURCE_COUNT; resource++) {
                    work[resource] += allocation[process][resource];
                }
                finished[process] = 1;
                sequence[count++] = process;
                found = 1;
            }
        }

        if (!found) {
            return 0;
        }
    }

    return 1;
}

static void print_sequence(const int sequence[PROCESS_COUNT])
{
    printf("Safe sequence: ");
    for (int i = 0; i < PROCESS_COUNT; i++) {
        printf("P%d%s", sequence[i], i == PROCESS_COUNT - 1 ? "\n" : " -> ");
    }
}

static int request_resources(int process,
                             const int request[RESOURCE_COUNT],
                             int available[RESOURCE_COUNT],
                             int allocation[PROCESS_COUNT][RESOURCE_COUNT],
                             int need[PROCESS_COUNT][RESOURCE_COUNT])
{
    printf("\nP%d requests [", process);
    for (int resource = 0; resource < RESOURCE_COUNT; resource++) {
        printf("%d%s", request[resource],
               resource == RESOURCE_COUNT - 1 ? "" : ", ");
    }
    puts("]");

    for (int resource = 0; resource < RESOURCE_COUNT; resource++) {
        if (request[resource] > need[process][resource]) {
            puts("Request denied: it exceeds this process's remaining need.");
            return 0;
        }
        if (request[resource] > available[resource]) {
            puts("Request cannot be granted now: resources are unavailable.");
            return 0;
        }
    }

    for (int resource = 0; resource < RESOURCE_COUNT; resource++) {
        available[resource] -= request[resource];
        allocation[process][resource] += request[resource];
        need[process][resource] -= request[resource];
    }

    int sequence[PROCESS_COUNT];
    if (find_safe_sequence(available, allocation, need, sequence)) {
        puts("Request granted. The resulting state is safe.");
        print_sequence(sequence);
        return 1;
    }

    for (int resource = 0; resource < RESOURCE_COUNT; resource++) {
        available[resource] += request[resource];
        allocation[process][resource] -= request[resource];
        need[process][resource] += request[resource];
    }

    puts("Request denied. The temporary state was unsafe; allocation was rolled back.");
    return 0;
}

int main(void)
{
    int available[RESOURCE_COUNT] = {1, 1, 1, 1};
    int allocation[PROCESS_COUNT][RESOURCE_COUNT] = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 1}
    };
    const int max[PROCESS_COUNT][RESOURCE_COUNT] = {
        {2, 0, 0, 0},
        {2, 2, 1, 1},
        {1, 0, 1, 1}
    };
    int need[PROCESS_COUNT][RESOURCE_COUNT];
    int choice;

    calculate_need(need, max, allocation);

    puts("Banker's Algorithm");
    print_vector("Available (A B C D)", available);
    print_matrix("Allocation", allocation);
    print_matrix("Max", max);
    print_matrix("Need", need);

    int sequence[PROCESS_COUNT];
    if (find_safe_sequence(available, allocation, need, sequence)) {
        puts("\nInitial state is safe.");
        print_sequence(sequence);
    } else {
        puts("\nInitial state is unsafe.");
        return 1;
    }

    puts("\nRequest cases:");
    puts("1. P0 requests [1, 0, 0, 0] (safe case)");
    puts("2. P1 requests [1, 0, 0, 0] (unsafe case)");
    printf("Choose 1 or 2: ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        fputs("Invalid choice. Enter 1 or 2.\n", stderr);
        return 1;
    }

    const int request[RESOURCE_COUNT] = {1, 0, 0, 0};
    const int process = choice == 1 ? 0 : 1;
    request_resources(process, request, available, allocation, need);
    print_vector("Final Available (A B C D)", available);
    return 0;
}
