/*
 * Group 7 Custom System Calls Test Program (nexusos)
 * Owner: Muhammad Abdullah (242744)
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <errno.h>
#include <string.h>

#define SYS_get_proc_info_g7 463
#define SYS_group7_info      464
#define SYS_get_pid_info_g7  465

struct group7_proc_info {
	pid_t pid;
	pid_t ppid;
	uid_t uid;
	long state;
	int prio;
	char comm[16];
};

struct group7_sys_info {
	int group_id;
	int rr_timeslice_ms;
	int mem_threshold_mb;
	int dev_buf_kb;
	char os_name[32];
	char members[64];
};

int main(void)
{
	struct group7_proc_info pinfo;
	struct group7_sys_info sinfo;
	long ret;

	printf("=== Testing Group 7 Custom System Calls ===\n\n");

	/* 1. Test get_proc_info_g7 */
	ret = syscall(SYS_get_proc_info_g7, &pinfo);
	if (ret == 0) {
		printf("[PASS] get_proc_info_g7:\n");
		printf("  PID   : %d\n", pinfo.pid);
		printf("  PPID  : %d\n", pinfo.ppid);
		printf("  UID   : %u\n", pinfo.uid);
		printf("  State : %ld\n", pinfo.state);
		printf("  Prio  : %d\n", pinfo.prio);
		printf("  Comm  : %s\n\n", pinfo.comm);
	} else {
		printf("[FAIL] get_proc_info_g7 returned %ld (errno=%d: %s)\n",
		       ret, errno, strerror(errno));
	}

	/* 2. Test group7_info */
	ret = syscall(SYS_group7_info, &sinfo);
	if (ret == 0) {
		printf("[PASS] group7_info:\n");
		printf("  Group ID         : %d\n", sinfo.group_id);
		printf("  OS Name          : %s\n", sinfo.os_name);
		printf("  Members          : %s\n", sinfo.members);
		printf("  SCHED_RR Slice   : %d ms\n", sinfo.rr_timeslice_ms);
		printf("  Memory Threshold : %d MB\n", sinfo.mem_threshold_mb);
		printf("  Device Buffer    : %d KB\n\n", sinfo.dev_buf_kb);
	} else {
		printf("[FAIL] group7_info returned %ld (errno=%d: %s)\n",
		       ret, errno, strerror(errno));
	}

	/* 3. Test bonus get_pid_info_g7 for PID 1 */
	ret = syscall(SYS_get_pid_info_g7, 1, &pinfo);
	if (ret == 0) {
		printf("[PASS] get_pid_info_g7(1):\n");
		printf("  PID: %d | Comm: %s | Prio: %d\n\n",
		       pinfo.pid, pinfo.comm, pinfo.prio);
	} else {
		printf("[FAIL] get_pid_info_g7(1) returned %ld (errno=%d: %s)\n",
		       ret, errno, strerror(errno));
	}

	/* 4. Test error handling (-EINVAL, -EFAULT, -ESRCH) */
	ret = syscall(SYS_get_proc_info_g7, NULL);
	printf("[TEST] get_proc_info_g7(NULL) -> ret=%ld, errno=%d (%s)\n",
	       ret, errno, strerror(errno));

	ret = syscall(SYS_get_proc_info_g7, (void *)0xdeadbeef);
	printf("[TEST] get_proc_info_g7(0xdeadbeef) -> ret=%ld, errno=%d (%s)\n",
	       ret, errno, strerror(errno));

	ret = syscall(SYS_get_pid_info_g7, -5, &pinfo);
	printf("[TEST] get_pid_info_g7(-5) -> ret=%ld, errno=%d (%s)\n",
	       ret, errno, strerror(errno));

	ret = syscall(SYS_get_pid_info_g7, 999999, &pinfo);
	printf("[TEST] get_pid_info_g7(999999) -> ret=%ld, errno=%d (%s)\n",
	       ret, errno, strerror(errno));

	return 0;
}
