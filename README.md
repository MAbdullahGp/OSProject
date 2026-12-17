# nexusos — Custom Linux Kernel (Group 7)

**OS Lab Final Semester Project (CLO-2)**  
**Title:** Design, Customization and Recompilation of the Linux Kernel  
**OS Name:** `nexusos` | **Kernel Version:** `6.12.121-G7-nexusos`

---

## Group Information

**Group Number:** **7**

| Member Name | Roll No. | Area Ownership |
| :--- | :--- | :--- |
| **Muhammad Abdullah** | **242744** | **Area 1:** Kernel Build, Boot Banner & Custom System Calls |
| **Muhammad Akhtar** | **242756** | **Area 2:** Process Scheduler (`SCHED_RR` time slice, `/proc/schedinfo_g7`, `schedtest`) |
| **Muhammad Faizan Khan** | **242840** | **Area 3 & 4:** Memory Management (`/proc/memstat_g7`, `memtest`) & Device Driver (`/dev/group7`, `devtest`) |

---

## Group-Specific Parameters (`G = 7`)

| Parameter | Formula / Specification | Value |
| :--- | :--- | :--- |
| **Kernel Version** | `EXTRAVERSION = -G7-nexusos` | `6.12.121-G7-nexusos` |
| **Boot Banner** | Printed in `start_kernel()` (`dmesg`) | `OS Name: nexusos \| Group: 7 \| Members: 242744, 242756, 242840` |
| **`SCHED_RR` Time Slice** | `((7 mod 4) + 1) × 50 ms` | `200 ms` |
| **Memory Warning Threshold** | `64 + 8 × (7 mod 5) MB` | `80 MB` per process |
| **Character Device & Buffer** | `/dev/group7`, `((7 mod 4) + 1) KB` | `4096 bytes` (4 KB) |

---

## Repository Structure

```text
nexusos-project/
├── kernel_changes/          # Modified Linux 6.12.121 kernel source files
│   ├── Makefile             # EXTRAVERSION = -G7-nexusos
│   ├── init/main.c          # Custom boot banner in start_kernel()
│   ├── include/linux/       # Syscall prototypes & RR_TIMESLICE (200 ms)
│   ├── arch/x86/            # syscall_64.tbl entries (463, 464, 465)
│   └── kernel/              # group7_syscalls.c & kernel/Makefile
├── area1_syscalls/          # Area 1 userspace test program
│   ├── syscall_test.c       # Tests syscalls 463, 464, and 465
│   └── syscall_test
├── area2_scheduler/         # Area 2 loadable kernel module & benchmark
│   ├── schedinfo.c          # /proc/schedinfo_g7 (PID, COMM, NICE, POLICY, NVCSW, NIVCSW)
│   ├── schedtest.c          # 5 CPU-bound workers pinned to CPU 0
│   └── Makefile
├── area3_memory/            # Area 3 loadable kernel module & test program
│   ├── memstat.c            # /proc/memstat_g7 with 80 MB RSS warning & VMA listing
│   ├── memtest.c            # Allocates memory in 30 MB steps up to 120 MB
│   └── Makefile
├── area4_device/            # Area 4 character device driver & test program
│   ├── group_dev.c          # /dev/group7 (4 KB buffer, mutex, ioctl, wait queue, /proc/group7_stats)
│   ├── devtest.c            # Concurrent writer test, readback, and ioctl verification
│   └── Makefile
├── run_all_tests.sh         # Automated post-reboot verification script
├── BUILDLOG.md              # Step-by-step build commands and fixes
├── PROJECT_REPORT.txt       # Full project report and git branch history
└── test_log.txt             # Saved output from run_all_tests.sh
```

---

## Implemented Areas

### Area 1 — Kernel Build, Boot Banner & Custom System Calls
- Configured and compiled Linux **6.12.121 LTS** with `EXTRAVERSION = -G7-nexusos`.
- Added a custom `nexusos` boot banner in `init/main.c`.
- Added three custom system calls in `kernel/group7_syscalls.c` (registered in `syscall_64.tbl`):
  - `463` — `sys_get_proc_info_g7`: returns calling process info (`pid`, `ppid`, `uid`, `state`, `prio`, `comm`).
  - `464` — `sys_group7_info`: returns Group 7 metadata (`group_id`, `os_name`, `rr_timeslice_ms`, `mem_threshold_mb`, `dev_buf_kb`, `members`).
  - `465` — `sys_get_pid_info_g7` *(bonus)*: returns process info for a specified `pid_t`.

### Area 2 — Process Scheduler
- Updated `RR_TIMESLICE` in `include/linux/sched/rt.h` from `100 ms` to `200 ms`.
- Built `schedinfo.ko` exposing `/proc/schedinfo_g7` with optional filtering parameters (`filter_policy`, `min_nice`, `max_nice`).
- Built `schedtest` to spawn 5 CPU-bound workers (`nice -5, 0, 10` and `SCHED_RR` priorities `10, 20`) pinned to CPU 0 and report CPU time and share %.

### Area 3 — Memory Management
- Built `memstat.ko` exposing `/proc/memstat_g7` for system RAM stats and per-PID memory details (Virtual Size, Resident Pages, Memory Areas, Minor/Major Faults, and up to 32 VMAs).
- Logs a `pr_warn()` alert when process RSS exceeds `80 MB` (configurable via `threshold_mb`).
- Built `memtest` to allocate and touch memory in `30 MB` increments up to `120 MB`.

### Area 4 — Device Driver & I/O
- Built `group_dev.ko` registering `/dev/group7` with a `4096`-byte buffer, mutex locking, `ioctl` commands (`GROUP7_IOC_CLEAR`, `GROUP7_IOC_GET_COUNT`), blocking reads via `wait_queue_head_t`, and `/proc/group7_stats`.
- Built `devtest` to verify concurrent writes, readback, `ioctl` operations, and `/proc/group7_stats`.

---

## Building & Running Tests

For full kernel build steps and troubleshooting notes, see [BUILDLOG.md](BUILDLOG.md) and [PROJECT_REPORT.txt](PROJECT_REPORT.txt).

### Build Modules & Test Programs
```bash
gcc -Wall -O2 area1_syscalls/syscall_test.c -o area1_syscalls/syscall_test
(cd area2_scheduler && make KDIR=/home/osproject/kernel-build/linux-6.12.121)
(cd area3_memory && make KDIR=/home/osproject/kernel-build/linux-6.12.121)
(cd area4_device && make KDIR=/home/osproject/kernel-build/linux-6.12.121)
```

### Run Full Verification (after booting into `6.12.121-G7-nexusos`)
```bash
./run_all_tests.sh
```
Results are saved to `test_log.txt`.
