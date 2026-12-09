// SPDX-License-Identifier: GPL-2.0
/*
 * Group 7 Custom System Calls (nexusos)
 * Owner: Muhammad Abdullah (242744)
 */

#include <linux/kernel.h>
#include <linux/syscalls.h>
#include <linux/sched.h>
#include <linux/sched/task.h>
#include <linux/cred.h>
#include <linux/uaccess.h>
#include <linux/string.h>
#include <linux/errno.h>

struct group7_proc_info {
	pid_t pid;
	pid_t ppid;
	uid_t uid;
	long state;
	int prio;
	char comm[TASK_COMM_LEN];
};

struct group7_sys_info {
	int group_id;
	int rr_timeslice_ms;
	int mem_threshold_mb;
	int dev_buf_kb;
	char os_name[32];
	char members[64];
};

static void fill_proc_info(struct task_struct *task, struct group7_proc_info *kinfo)
{
	kinfo->pid = task_pid_nr(task);
	kinfo->ppid = task_ppid_nr(task);
	kinfo->uid = from_kuid_munged(current_user_ns(), task_uid(task));
	kinfo->state = READ_ONCE(task->__state);
	kinfo->prio = task->prio;
	get_task_comm(kinfo->comm, task);
}

SYSCALL_DEFINE1(get_proc_info_g7, struct group7_proc_info __user *, info)
{
	struct group7_proc_info kinfo;

	if (!info)
		return -EINVAL;

	fill_proc_info(current, &kinfo);

	if (copy_to_user(info, &kinfo, sizeof(kinfo)))
		return -EFAULT;

	return 0;
}

SYSCALL_DEFINE1(group7_info, struct group7_sys_info __user *, info)
{
	struct group7_sys_info kinfo;

	if (!info)
		return -EINVAL;

	memset(&kinfo, 0, sizeof(kinfo));
	kinfo.group_id = 7;
	kinfo.rr_timeslice_ms = 200;
	kinfo.mem_threshold_mb = 80;
	kinfo.dev_buf_kb = 4;
	strscpy(kinfo.os_name, "nexusos", sizeof(kinfo.os_name));
	strscpy(kinfo.members, "242744, 242756, 242840", sizeof(kinfo.members));

	if (copy_to_user(info, &kinfo, sizeof(kinfo)))
		return -EFAULT;

	return 0;
}

SYSCALL_DEFINE2(get_pid_info_g7, pid_t, pid, struct group7_proc_info __user *, info)
{
	struct task_struct *task;
	struct group7_proc_info kinfo;

	if (pid <= 0 || !info)
		return -EINVAL;

	task = find_get_task_by_vpid(pid);
	if (!task)
		return -ESRCH;

	fill_proc_info(task, &kinfo);
	put_task_struct(task);

	if (copy_to_user(info, &kinfo, sizeof(kinfo)))
		return -EFAULT;

	return 0;
}
