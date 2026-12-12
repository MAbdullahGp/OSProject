# Build Log — Group 7 (`nexusos`, Linux 6.12.121-G7-nexusos)

**Members:**
- Muhammad Abdullah (242744) — Area 1: Kernel Build, Boot Banner & System Calls
- Muhammad Akhtar (242756) — Area 2: Process Scheduler (`RR_TIMESLICE`, `schedinfo.ko`, `schedtest`)
- Muhammad Faizan Khan (242840) — Area 3 & 4: Memory Management (`memstat.ko`, `memtest`) & Device Driver (`/dev/group7`, `group_dev.ko`, `devtest`)

## Commands Run
1. **Install Dependencies**:
   ```bash
   sudo apt-get update
   sudo apt-get install -y build-essential libncurses-dev bison flex libssl-dev libelf-dev bc dwarves git curl wget xz-utils
   ```
2. **Download & Extract Kernel**:
   ```bash
   wget https://cdn.kernel.org/pub/linux/kernel/v6.x/linux-6.12.121.tar.xz
   tar -xf linux-6.12.121.tar.xz
   ```
3. **Configure Kernel**:
   ```bash
   cp /boot/config-$(uname -r) .config
   yes "" | make localmodconfig
   scripts/config --disable SYSTEM_TRUSTED_KEYS --disable SYSTEM_REVOCATION_KEYS --disable DEBUG_INFO_BTF
   make olddefconfig
   ```
4. **Build & Install Kernel**:
   ```bash
   make -j$(nproc)
   sudo make modules_install install
   ```
5. **Build Loadable Modules & Test Programs**:
   ```bash
   gcc -Wall -O2 area1_syscalls/syscall_test.c -o area1_syscalls/syscall_test
   (cd area2_scheduler && make KDIR=/home/osproject/kernel-build/linux-6.12.121)
   (cd area3_memory && make KDIR=/home/osproject/kernel-build/linux-6.12.121)
   (cd area4_device && make KDIR=/home/osproject/kernel-build/linux-6.12.121)
   ```

## Errors Met & Fixes
- **System Keyring / Certificate Error**: Disabled `CONFIG_SYSTEM_TRUSTED_KEYS`, `CONFIG_SYSTEM_REVOCATION_KEYS`, and `CONFIG_DEBUG_INFO_BTF` via `scripts/config` before `make olddefconfig`.
- **Module `M=$(PWD)` in sub-make**: Invoking `make -C area2_scheduler` from parent directory caused `M=$(PWD)` to expand to the parent directory. Fixed by running `(cd areaX && make KDIR=...)`.
