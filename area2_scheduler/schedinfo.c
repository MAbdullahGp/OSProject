// SPDX-License-Identifier: GPL-2.0
/*
 * Group 7 Scheduler Info Kernel Module (/proc/schedinfo_g7)
 * Owner: Muhammad Akhtar (242756)
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>
#include <linux/rcupdate.h>

#define PROC_NAME "schedinfo_g7"

static int filter_policy = -1;
module_param(filter_policy, int, 0644);
MODULE_PARM_DESC(filter_policy, "Filter by scheduling policy (-1 = all, 0 = NORMAL, 1 = FIFO, 2 = RR)");

static int min_nice = -20;
module_param(min_nice, int, 0644);
MODULE_PARM_DESC(min_nice, "Minimum nice value to display (default -20)");

static int max_nice = 19;
module_param(max_nice, int, 0644);
MODULE_PARM_DESC(max_nice, "Maximum nice value to display (default 19)");

/* Turn the policy number into a readable name for the table. */
static const char *policy_name(unsigned int policy)
{
	switch (policy) {
	case SCHED_NORMAL: return "NORMAL";
	case SCHED_FIFO:   return "FIFO";
	case SCHED_RR:     return "RR";
	case SCHED_BATCH:  return "BATCH";
	case SCHED_IDLE:   return "IDLE";
	case SCHED_DEADLINE: return "DEADLINE";
	default:           return "OTHER";
	}
}

/*
 * Build the table when /proc/schedinfo_g7 is read. RCU lets us walk
 * the process list safely while processes may be exiting. Show only
 * the processes that match the policy and nice-value filters.
 */
static int schedinfo_show(struct seq_file *m, void *v)
{
	struct task_struct *task;

	seq_printf(m, "%-7s %-16s %-5s %-10s %-10s %-10s\n",
		   "PID", "COMM", "NICE", "POLICY", "NVCSW", "NIVCSW");
	seq_puts(m, "------------------------------------------------------------------\n");

	rcu_read_lock();
	for_each_process(task) {
		int nice = task_nice(task);

		if (filter_policy >= 0 && task->policy != (unsigned int)filter_policy)
			continue;
		if (nice < min_nice || nice > max_nice)
			continue;

		seq_printf(m, "%-7d %-16s %-5d %-10s %-10lu %-10lu\n",
			   task->pid,
			   task->comm,
			   nice,
			   policy_name(task->policy),
			   task->nvcsw,
			   task->nivcsw);
	}
	rcu_read_unlock();

	return 0;
}

/* Set up the open file so reads can call schedinfo_show(). */
static int schedinfo_open(struct inode *inode, struct file *file)
{
	return single_open(file, schedinfo_show, NULL);
}

static const struct proc_ops schedinfo_fops = {
	.proc_open    = schedinfo_open,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = single_release,
};

/* Create the read-only /proc entry when the module is loaded. */
static int __init schedinfo_init(void)
{
	if (!proc_create(PROC_NAME, 0444, NULL, &schedinfo_fops)) {
		pr_err("schedinfo_g7: failed to create /proc/%s\n", PROC_NAME);
		return -ENOMEM;
	}
	pr_info("schedinfo_g7: loaded (/proc/%s)\n", PROC_NAME);
	return 0;
}

/* Remove the /proc entry when the module is unloaded. */
static void __exit schedinfo_exit(void)
{
	remove_proc_entry(PROC_NAME, NULL);
	pr_info("schedinfo_g7: unloaded\n");
}

module_init(schedinfo_init);
module_exit(schedinfo_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Muhammad Akhtar (242756)");
MODULE_DESCRIPTION("Group 7 Scheduler Info /proc module");