# NexusOS Build Log

## Phase 1 - Environment Preparation

Date: 11 December 2026

### System Verification

Commands:
- lsb_release -a
- uname -r
- uname -m
- free -h
- nproc
- df -h /

Results:
- Ubuntu 20.04.4 LTS
- Existing kernel: 5.13.0-30-generic
- Architecture: x86_64
- RAM: 3.8 GiB
- CPU cores: 2

### Dependency Installation

Commands:
- sudo apt update
- sudo apt install -y build-essential libncurses-dev bison flex libssl-dev libelf-dev bc dwarves git wget curl xz-utils

Problem:
The unattended-upgrade process held the dpkg
package manager locks and blocked installation.

Solution:
- Inspected running processes and package logs.
- Attempted graceful process termination.
- Stopped automatic update timers.
- Force-stopped the unresponsive process.
- A replacement updater acquired the locks.
- Troubleshot the automatic update services.
- Retried dependency installation.

Result:
GCC, Make, Git and Pahole verified successfully.

### Swap Configuration

Commands:
- sudo fallocate -l 4G /swapfile_nexus
- s
