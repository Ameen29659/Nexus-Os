#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/syscall.h>

struct nexus_process_info {
    int pid;
    int ppid;
    unsigned int uid;
    int priority;
    char name[16];
};

struct nexus_system_info {
    uint64_t uptime_seconds;
    uint64_t total_ram_mb;
    uint64_t free_ram_mb;
    uint32_t cpu_cores;
    uint32_t group_number;
};

int main(void)
{
    struct nexus_process_info p = {0};
    struct nexus_system_info s = {0};

    printf("================================\n");
    printf("       DOOM-CORE OS - G1\n");
    printf("       SYSTEM CALL TEST\n");
    printf("================================\n");

    if (syscall(449, &p) != 0) {
        perror("System call 449 failed");
        return 1;
    }

    printf("\n[PASS] System Call 449\n");
    printf("Process ID   : %d\n", p.pid);
    printf("Parent PID   : %d\n", p.ppid);
    printf("User ID      : %u\n", p.uid);
    printf("Priority     : %d\n", p.priority);
     printf("Process Name : %s\n", p.name);

    if (syscall(450, &s) != 0) {
        perror("System call 450 failed");
        return 1;
    }

    printf("\n[PASS] System Call 450\n");
    printf("Uptime       : %llu seconds\n",
           (unsigned long long)s.uptime_seconds);
    printf("Total RAM    : %llu MB\n",
           (unsigned long long)s.total_ram_mb);
    printf("Free RAM     : %llu MB\n",
           (unsigned long long)s.free_ram_mb);
    printf("CPU Cores    : %u\n", s.cpu_cores);
    printf("Group Number : %u\n", s.group_number);

    printf("\nBoth system calls passed!\n");
    return 0;
}
