#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/sched/signal.h>
#include <linux/rcupdate.h>

static struct proc_dir_entry *entry;

static int schedinfo_show(struct seq_file *m, void *v)
{
    struct task_struct *task;

    seq_puts(m, "DOOM-CORE OS - Group 1 Scheduler\n");
    seq_puts(m, "PID\tNAME\tNICE\tPOLICY\tVOL_CS\tINVOL_CS\n");

    rcu_read_lock();

    for_each_process(task) {
        seq_printf(m, "%d\t%s\t%d\t%u\t%lu\t%lu\n",
                   task_pid_nr(task),
                   task->comm,
                   task_nice(task),
                   task->policy,
                   task->nvcsw,
                   task->nivcsw);
    }

    rcu_read_unlock();
    return 0;
}

static int __init schedinfo_init(void)
{
    entry = proc_create_single("schedinfo_g1", 0444,
                               NULL, schedinfo_show);

    if (!entry)
        return -ENOMEM;

     pr_info("DOOM-CORE: Scheduler module loaded\n");
    return 0;
}

static void __exit schedinfo_exit(void)
{
    proc_remove(entry);
    pr_info("DOOM-CORE: Scheduler module unloaded\n");
}

module_init(schedinfo_init);
module_exit(schedinfo_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Group 1");
MODULE_DESCRIPTION("DOOM-CORE OS Process Scheduler");
