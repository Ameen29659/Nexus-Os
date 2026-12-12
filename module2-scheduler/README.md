# DOOM-CORE OS - Module 2
## Process Scheduling

Group: 1
Assigned member: Ali Huzaifa (242690)
Kernel: Linux 5.15.180-G1-DOOM-CORE

## Features
- Group-specific SCHED_RR time slice: 100 ms
- Process statistics through /proc/schedinfo_g1
- PID, name, nice value and scheduling policy
- Voluntary and involuntary context switches
- CPU scheduling test with nice and RR priorities
- Updated boot banner with group roll numbers

## Build and Test
make
sudo insmod schedinfo.ko
cat /proc/schedinfo_g1
gcc -O2 -Wall schedtest.c -o schedtest
sudo ./schedtest
sudo rmmod schedinfo

## Results
Kernel boot and scheduler module loading verified.
Lower nice values received more CPU time.
Higher RR priority received more CPU time.
Reported percentages are per-process CPU utilization.

## Kernel Changes
kernel-changes/kernel/sched/rt.c
kernel-changes/init/main.c
