#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

struct message {
    long msg_type;
    char msg_text[128];
};

static int remove_queue(int queue_id)
{
    if (msgctl(queue_id, IPC_RMID, NULL) == -1) {
        perror("msgctl(IPC_RMID)");
        return -1;
    }
    return 0;
}

static int wait_for_child(pid_t child)
{
    int status;
    pid_t result;
    do {
        result = waitpid(child, &status, 0);
    } while (result < 0 && errno == EINTR);

    if (result < 0) {
        perror("waitpid");
        return -1;
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        fputs("Child process did not finish successfully.\n", stderr);
        return -1;
    }
    return 0;
}

int main(void)
{
    int queue_id = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
    if (queue_id == -1) {
        perror("msgget");
        return 1;
    }
    printf("Created message queue %d.\n", queue_id);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        remove_queue(queue_id);
        return 1;
    }

    if (pid == 0) {
        struct message received;
        ssize_t bytes = msgrcv(queue_id, &received, sizeof(received.msg_text), 1, 0);
        if (bytes < 0) {
            perror("msgrcv");
            return 1;
        }
        if ((size_t)bytes >= sizeof(received.msg_text)) {
            fputs("Received message is too large to terminate safely.\n", stderr);
            return 1;
        }

        received.msg_text[bytes] = '\0';
        printf("Child received: %s\n", received.msg_text);
        return 0;
    }

    struct message outgoing = {.msg_type = 1};
    const char text[] = "Hello Child! Message sent through a message queue.";
    memcpy(outgoing.msg_text, text, sizeof(text));

    if (msgsnd(queue_id, &outgoing, sizeof(text), 0) == -1) {
        perror("msgsnd");
        remove_queue(queue_id);
        wait_for_child(pid);
        return 1;
    }
    puts("Parent sent a type-1 message.");

    if (wait_for_child(pid) < 0) {
        remove_queue(queue_id);
        return 1;
    }
    if (remove_queue(queue_id) < 0) {
        return 1;
    }

    puts("Parent removed the message queue.");
    return 0;
}
