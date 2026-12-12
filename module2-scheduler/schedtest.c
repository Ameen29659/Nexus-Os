#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <time.h>

static void worker(int niceval, int priority)
{
    cpu_set_t cpus;
    struct sched_param param = {0};
    struct timespec start, now;
    volatile unsigned long count = 0;

    CPU_ZERO(&cpus);
    CPU_SET(0, &cpus);

    if (sched_setaffinity(0, sizeof(cpus), &cpus))
        perror("CPU affinity");

    if (priority > 0) {
        param.sched_priority = priority;
        if (sched_setscheduler(0, SCHED_RR, &param)) {
            perror("SCHED_RR");
            exit(1);
        }
    } else {
        if (setpriority(PRIO_PROCESS, 0, niceval)) {
            perror("setpriority");
            exit(1);
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &start);

    do {
        for (int i = 0; i < 100000; i++)
            count++;

        clock_gettime(CLOCK_MONOTONIC, &now);
    } while (now.tv_sec - start.tv_sec < 5);

    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);

    double cpu = usage.ru_utime.tv_sec +
                 usage.ru_utime.tv_usec / 1000000.0 +
                 usage.ru_stime.tv_sec +
                 usage.ru_stime.tv_usec / 1000000.0;

    printf("PID=%d Nice=%d RR=%d CPU=%.2fs Share=%.1f%%\n",
           getpid(), niceval, priority, cpu, cpu / ((now.tv_sec - start.tv_sec) + (now.tv_nsec - start.tv_nsec) / 1e9) * 100);
    exit(0);
}

int main(void)
{
    printf("DOOM-CORE OS - Group 1 Scheduler Test\n");
    printf("Testing nice values 0, 5 and 10\n");
    fflush(stdout);

    for (int i = 0; i < 3; i++) {
        if (fork() == 0)
            worker(i * 5, 0);
    }

    while (wait(NULL) > 0);

    printf("\nTesting SCHED_RR priorities 10 and 20\n");
    fflush(stdout);

    if (fork() == 0)
        worker(0, 10);

    if (fork() == 0)
        worker(0, 20);

    while (wait(NULL) > 0);

    return 0;
}
