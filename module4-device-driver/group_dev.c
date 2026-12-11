#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include "group_ioctl.h"

static int group_number = 1;

module_param(group_number, int, 0444);
MODULE_PARM_DESC(group_number, "Group number");

static dev_t dev_number;
static struct cdev group_cdev;
static struct class *group_class;
static struct device *group_device;

static char device_name[32];

#define BUFFER_SIZE 2048

static char device_buffer[BUFFER_SIZE];
static size_t data_size;
static DEFINE_MUTEX(buffer_lock);


static int group_open(struct inode *inode,
                      struct file *file)
{
    printk(KERN_INFO "NexusOS: Device opened\n");
    return 0;
}

static int group_release(struct inode *inode,
                         struct file *file)
{
    printk(KERN_INFO "NexusOS: Device closed\n");
    return 0;
}

static ssize_t group_read(struct file *file,
                          char __user *buf,
                          size_t count,
                          loff_t *offset)
{
    ssize_t ret;

    if (mutex_lock_interruptible(&buffer_lock))
        return -ERESTARTSYS;

    ret = simple_read_from_buffer(buf, count,
                                  offset,
                                  device_buffer,
                                  data_size);

    mutex_unlock(&buffer_lock);

    return ret;
}

static ssize_t group_write(struct file *file,
                           const char __user *buf,
                           size_t count,
                           loff_t *offset)
{
    ssize_t ret;

    if (mutex_lock_interruptible(&buffer_lock))
        return -ERESTARTSYS;

    ret = simple_write_to_buffer(device_buffer,
                                 BUFFER_SIZE,
                                 offset, buf, count);

    if (ret > 0) {
        if (*offset > data_size)
            data_size = *offset;
    }

    mutex_unlock(&buffer_lock);

    return ret;
}

static long group_ioctl(struct file *file,
                        unsigned int cmd,
                        unsigned long arg)
{
    int bytes;
    long ret = 0;

    if (mutex_lock_interruptible(&buffer_lock))
        return -ERESTARTSYS;

    switch (cmd) {
    case GROUP_CLEAR:
        memset(device_buffer, 0, BUFFER_SIZE);
        data_size = 0;
        break;

    case GROUP_GET_COUNT:
        bytes = (int)data_size;

        if (copy_to_user((int __user *)arg,
                         &bytes, sizeof(bytes)))
            ret = -EFAULT;
        break;

    default:
        ret = -ENOTTY;
        break;
    }

    mutex_unlock(&buffer_lock);
    return ret;
}


static const struct file_operations group_fops = {
    .owner = THIS_MODULE,
    .open = group_open,
    .release = group_release,
    .read = group_read,
    .write = group_write,
    .unlocked_ioctl = group_ioctl,
    .llseek = no_llseek,
};


static int __init group_dev_init(void)
{
    int ret;

    if (group_number < 1)
        return -EINVAL;

    snprintf(device_name, sizeof(device_name),
             "group%d", group_number);

    ret = alloc_chrdev_region(&dev_number, 0, 1,
                              device_name);

    if (ret < 0)
        return ret;

    cdev_init(&group_cdev, &group_fops);
    group_cdev.owner = THIS_MODULE;

    ret = cdev_add(&group_cdev, dev_number, 1);

    if (ret < 0) {
        goto unregister_device;
    }

        group_class = class_create(THIS_MODULE,
                               device_name);

    if (IS_ERR(group_class)) {
        ret = PTR_ERR(group_class);
        goto delete_cdev;
    }

    group_device = device_create(group_class,
                                 NULL,
                                 dev_number,
                                 NULL,
                                 "%s", device_name);

    if (IS_ERR(group_device)) {
        ret = PTR_ERR(group_device);
        goto destroy_class;
    }

    printk(KERN_INFO
           "NexusOS: /dev/%s created\n",
           device_name);

    printk(KERN_INFO
           "NexusOS: Major=%d Minor=%d\n",
           MAJOR(dev_number),
           MINOR(dev_number));

    return 0;

destroy_class:
    class_destroy(group_class);

delete_cdev:
    cdev_del(&group_cdev);

unregister_device:
    unregister_chrdev_region(dev_number, 1);

    return ret;
}

static void __exit group_dev_exit(void)
{
    device_destroy(group_class, dev_number);
    class_destroy(group_class);
     cdev_del(&group_cdev);
    unregister_chrdev_region(dev_number, 1);

    printk(KERN_INFO
           "NexusOS: /dev/%s removed\n",
           device_name);
}

module_init(group_dev_init);
module_exit(group_dev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Ameen Bilal");
MODULE_DESCRIPTION("NexusOS Character Device Driver");
MODULE_VERSION("1.1");
