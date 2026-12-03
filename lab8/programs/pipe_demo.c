#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int write_all(int fd, const char *data, size_t length)
{
    size_t written = 0;
    while (written < length) {
        ssize_t result = write(fd, data + written, length - written);
        if (result < 0 && errno == EINTR) {
            continue;
        }
        if (result <= 0) {
            return -1;
        }
        written += (size_t)result;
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
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        close(fd[0]);
        close(fd[1]);
        return 1;
    }

    if (pid == 0) {
        close(fd[1]);
        char buffer[128];
        ssize_t bytes;

        puts("Child received:");
        while (1) {
            bytes = read(fd[0], buffer, sizeof(buffer));
            if (bytes < 0 && errno == EINTR) {
                continue;
            }
            if (bytes == 0) {
                break;
            }
            if (bytes < 0) {
                perror("read");
                close(fd[0]);
                return 1;
            }
            if (fwrite(buffer, 1, (size_t)bytes, stdout) != (size_t)bytes) {
                perror("fwrite");
                close(fd[0]);
                return 1;
            }
        }

        close(fd[0]);
        return 0;
    }

    close(fd[0]);
    const char message[] = "Hello Child! This message is from Parent.\n";
    int write_result = write_all(fd[1], message, sizeof(message) - 1);
    if (write_result < 0) {
        perror("write");
    }
    close(fd[1]);

    if (wait_for_child(pid) < 0 || write_result < 0) {
        return 1;
    }
    puts("Parent completed after the child exited.");
    return 0;
}
