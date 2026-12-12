
#include <linux/kernel.h>
#include <linux/syscalls.h>
#include <linux/sched.h>
#include <linux/cred.h>
#include <linux/uaccess.h>
#include <linux/uidgid.h>
#include <linux/mm.h>
#include <linux/timekeeping.h>
#include <linux/cpumask.h>


struct nexus_process_info {
    int pid;
    int ppid;
    unsigned int uid;
    int priority;
    char name[16];
};

SYSCALL_DEFINE1(nexus_process_info,
                struct nexus_process_info __user *, info)
{
    struct nexus_process_info data = {0};

    data.pid = task_tgid_vnr(current);
    data.ppid = task_ppid_nr(current);
    data.uid = from_kuid_munged(current_user_ns(),
                               current_uid());
    data.priority = current->prio;

    get_task_comm(data.name, current);

    if (copy_to_user(info, &data, sizeof(data)))
        return -EFAULT;

    return 0;
}


struct nexus_system_info {
    __u64 uptime_seconds;
    __u64 total_ram_mb;
    __u64 free_ram_mb;
    __u32 cpu_cores;
    __u32 group_number;
};

SYSCALL_DEFINE1(nexus_system_info,
                struct nexus_system_info __user *, info)
{
    struct nexus_system_info data = {0};
    struct sysinfo mem;

    si_meminfo(&mem);

    data.uptime_seconds = ktime_get_boottime_seconds();

    data.total_ram_mb =
        ((__u64)mem.totalram * mem.mem_unit) >> 20;

    data.free_ram_mb =
        ((__u64)mem.freeram * mem.mem_unit) >> 20;

    data.cpu_cores = num_online_cpus();
    data.group_number = 1;

    if (copy_to_user(info, &data, sizeof(data)))
        return -EFAULT;

    return 0;
}

