#!/bin/bash
set -e

LOG_FILE="/home/osproject/nexusos-project/test_log.txt"
exec > >(tee "$LOG_FILE") 2>&1

echo "=========================================="
echo " Group 7 (nexusos) Full Verification Log"
echo " Date: $(date)"
echo "=========================================="

echo -e "\n[1] Kernel Version (uname -r):"
uname -r

echo -e "\n[2] Boot Banner (dmesg):"
sudo dmesg | grep -A 3 -B 1 "nexusos" || true

echo -e "\n[3] Area 1: Custom System Calls Test:"
/home/osproject/nexusos-project/area1_syscalls/syscall_test

echo -e "\n[4] Area 2: Scheduler Module & schedtest:"
sudo insmod /home/osproject/nexusos-project/area2_scheduler/schedinfo.ko || true
head -n 15 /proc/schedinfo_g7
sudo /home/osproject/nexusos-project/area2_scheduler/schedtest

echo -e "\n[5] Area 3: Memory Management Module & memtest:"
sudo insmod /home/osproject/nexusos-project/area3_memory/memstat.ko || true
/home/osproject/nexusos-project/area3_memory/memtest
sudo dmesg | grep "memstat_g7" | tail -n 5 || true

echo -e "\n[6] Area 4: Device Driver (/dev/group7) & devtest:"
sudo insmod /home/osproject/nexusos-project/area4_device/group_dev.ko || true
/home/osproject/nexusos-project/area4_device/devtest

echo -e "\n=========================================="
echo " All tests completed! Log saved to $LOG_FILE"
echo "=========================================="
