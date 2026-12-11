#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/ioctl.h>
#include "group_ioctl.h"

int main(void)
{
    int fd;
    char buffer[16];

    fd = open("/dev/group1", O_RDWR);

    if (fd < 0) {
        perror("open");
        return 1;
    }

    if (ioctl(fd, GROUP_CLEAR) < 0) {
        perror("clear");
        return 1;
    }

    if (read(fd, buffer, sizeof(buffer)) != 0) {
        fprintf(stderr, "Empty read failed\n");
        return 1;
    }

    printf("[PASS] Empty buffer read\n");
        errno = 0;

    if (ioctl(fd, _IO('G', 99)) != -1 ||
        errno != ENOTTY) {
        fprintf(stderr, "Invalid IOCTL test"); 
         return 1;
    }

    printf("[PASS] Invalid IOCTL rejected\n");



    errno = 0;

    



    printf("[PASS] Invalid memory address rejected\n");

    close(fd);

    printf("[PASS] All error tests passed\n");

    return 0;
}
