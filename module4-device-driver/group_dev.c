#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

static int __init group_dev_init(void)
{
    printk(KERN_INFO "NexusOS: Device driver loaded\n");
    return 0;
}

static void __exit group_dev_exit(void)
{
    printk(KERN_INFO "NexusOS: Device driver unloaded\n");
}

module_init(group_dev_init);
module_exit(group_dev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Ameen Bilal");
MODULE_DESCRIPTION("NexusOS Character Device Driver");
MODULE_VERSION("1.0");
