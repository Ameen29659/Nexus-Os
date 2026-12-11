#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include "group_ioctl.h"

#define DEVICE "/dev/group1"

static int writer(const char *msg)
{
    int i, fd;
    size_t len = strlen(msg);

    for (i = 0; i < 100; i++) {
        fd = open(DEVICE, O_WRONLY);

        if (fd < 0) {
            perror("writer open");
            return 1;
        }

        if (write(fd, msg, len) != (ssize_t)len) {
            perror("writer write");
            close(fd);
            return 1;
        }

        close(fd);
    }

    return 0;
}

static int concurrent_test(void)
{
    pid_t pid;
    int status, result;

    fflush(stdout);
    pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0)
        _exit(writer("Process B"));

    result = writer("Process A");

    if (waitpid(pid, &status, 0) < 0)
        return 1;

    if (result || !WIFEXITED(status) ||
        WEXITSTATUS(status) != 0)
        return 1;

    printf("[PASS] Both writers completed\n");

    return 0;
}

int main(void)
{
    int fd, bytes;
    ssize_t n;
    char buffer[2049];
    const char *msg = "Hello from NexusOS";

    fd = open(DEVICE, O_RDWR);

    if (fd < 0) {
        perror("open");
        return 1;
    }

    printf("[PASS] Device opened\n");

        if (ioctl(fd, GROUP_CLEAR) < 0) {
        perror("ioctl clear");
        return 1;
    }

    printf("[PASS] Buffer cleared\n");

    n = write(fd, msg, strlen(msg));

    if (n != (ssize_t)strlen(msg)) {
        fprintf(stderr, "Write failed\n");
        return 1;
    }

    printf("[PASS] Written: %zd bytes\n", n);

    if (ioctl(fd, GROUP_GET_COUNT, &bytes) < 0) {
        perror("ioctl count");
        return 1;
    }

    printf("Stored byte count: %d\n", bytes);

    if (bytes != (int)strlen(msg))
        return 1;

    close(fd);
       fd = open(DEVICE, O_RDWR);

    if (fd < 0) {
        perror("reopen");
        return 1;
    }

    n = read(fd, buffer, sizeof(buffer) - 1);

    if (n < 0) {
        perror("read");
        return 1;
    }

    buffer[n] = '\0';
    printf("Read data: %s\n", buffer);

    if (n != (ssize_t)strlen(msg) ||
        strcmp(buffer, msg) != 0)
        return 1;

    printf("[PASS] Read verification\n");

    if (ioctl(fd, GROUP_CLEAR) < 0 ||
        ioctl(fd, GROUP_GET_COUNT, &bytes) < 0) {
        perror("ioctl");
        return 1;
    }

    printf("Byte count after clear: %d\n", bytes);

    if (bytes != 0)
        return 1;

    close(fd);

    printf("[PASS] All basic tests passed\n");

     printf("\nStarting concurrent test...\n");

    if (concurrent_test() != 0) {
        fprintf(stderr, "Concurrent test failed\n");
        return 1;
    }

    return 0;
}
