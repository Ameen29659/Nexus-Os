#ifndef GROUP_IOCTL_H
#define GROUP_IOCTL_H

#include <linux/ioctl.h>

#define GROUP_MAGIC 'G'

#define GROUP_CLEAR _IO(GROUP_MAGIC, 1)
#define GROUP_GET_COUNT _IOR(GROUP_MAGIC, 2, int)

#endif
