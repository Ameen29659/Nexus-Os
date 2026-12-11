# NexusOS - Module 4

## Device Driver and I/O

- Developer: Ameen Bilal
- Group Number: 1
- Device Name: /dev/group1
- Buffer Capacity: 2048 bytes
- Testing Kernel: 5.13.0-30-generic
- Platform: Ubuntu 20.04.4 LTS
- Environment: VMware Workstation

## Objective

Implement a Linux character device driver
that supports communication between user
space and kernel space.

## Implemented Features

- Dynamic character device registration
- Open and release operations
- Buffered read and write operations
- Mutex-based synchronization
- GROUP_CLEAR IOCTL command
- GROUP_GET_COUNT IOCTL command
- Concurrent access using two processes
- Buffer overflow protection
- Invalid request handling
- Resource cleanup during module removal

## Build and Execute

```bash
make
sudo insmod group_dev.ko group_number=1
gcc -Wall -Wextra devtest.c -o devtest
gcc -Wall -Wextra error_test.c -o error_test
sudo ./devtest
sudo ./error_test
sudo rmmod group_dev
```

## Testing

All standalone functional tests passed
on the Ubuntu development kernel.

Final integration with the customized
NexusOS kernel is pending.

## Development Assistance

AI assistance was used for implementation
guidance, debugging and documentation.
