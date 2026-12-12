// SPDX-License-Identifier: GPL-2.0
/*
 * Group 7 Memory Stat Kernel Module (/proc/memstat_g7)
 * Owner: Muhammad Faizan Khan (242840)
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/mm.h>
#include <linux/sched.h>
#include <linux/sched/mm.h>
#include <linux/sched/task.h>
#include <linux/pid.h>
#include <linux/uaccess.h>
#include <linux/sysinfo.h>

#define PROC_NAME "memstat_g7"

static int threshold_mb = 80; /* 64 + 8 * (7 mod 5) = 80 MB */
module_param(threshold_mb, int, 0644);
MODULE_PARM_DESC(threshold_mb, "Per-process RSS warning threshold in MB (default 80)");

static pid_t target_pid = 1;

static int memstat_show(struct seq_file *m, void *v)
{
	struct sysinfo si;
	struct pid *pid_struct;
	struct task_struct *task;
	struct mm_struct *mm;

	si_meminfo(&si);
	seq_printf(m, "=== System Memory (Group 7, Threshold: %d MB) ===\n", threshold_mb);
	seq_printf(m, "Total RAM : %lu MB\n", (si.totalram * si.mem_unit) >> 20);
	seq_printf(m, "Free RAM  : %lu MB\n\n", (si.freeram * si.mem_unit) >> 20);

	pid_struct = find_get_pid(target_pid);
	if (!pid_struct) {
		seq_printf(m, "Target PID %d not found.\n", target_pid);
		return 0;
	}

	task = get_pid_task(pid_struct, PIDTYPE_PID);
	put_pid(pid_struct);
	if (!task) {
		seq_printf(m, "Target PID %d task not found.\n", target_pid);
		return 0;
	}

	mm = get_task_mm(task);
	if (!mm) {
		seq_printf(m, "PID %d (%s) has no mm (kernel thread).\n",
			   target_pid, task->comm);
		put_task_struct(task);
		return 0;
	}

	unsigned long rss_pages = get_mm_rss(mm);
	unsigned long rss_mb = (rss_pages * PAGE_SIZE) >> 20;
	unsigned long vsize_kb = (mm->total_vm * PAGE_SIZE) >> 10;

	seq_printf(m, "=== Process %d (%s) ===\n", target_pid, task->comm);
	seq_printf(m, "Virtual Size   : %lu KB\n", vsize_kb);
	seq_printf(m, "Resident Pages : %lu (%lu MB)\n", rss_pages, rss_mb);
	seq_printf(m, "Memory Areas   : %d\n", mm->map_count);
	seq_printf(m, "Minor Faults   : %lu\n", task->min_flt);
	seq_printf(m, "Major Faults   : %lu\n\n", task->maj_flt);

	if (rss_mb > (unsigned long)threshold_mb) {
		pr_warn("memstat_g7: WARNING! PID %d (%s) RSS %lu MB exceeds threshold %d MB\n",
			target_pid, task->comm, rss_mb, threshold_mb);
		seq_printf(m, "[WARNING] RSS (%lu MB) exceeds threshold (%d MB)!\n\n",
			   rss_mb, threshold_mb);
	}

	/* Bonus: list each memory area (VMA) with address range and permissions */
	seq_puts(m, "VMAs (Address Range | Perms):\n");
	mmap_read_lock(mm);
	{
		VMA_ITERATOR(vmi, mm, 0);
		struct vm_area_struct *vma;
		int count = 0;

		for_each_vma(vmi, vma) {
			if (count++ >= 32) {
				seq_puts(m, "  ... (truncated after 32 VMAs)\n");
				break;
			}
			seq_printf(m, "  %016lx-%016lx %c%c%c%c\n",
				   vma->vm_start, vma->vm_end,
				   (vma->vm_flags & VM_READ) ? 'r' : '-',
				   (vma->vm_flags & VM_WRITE) ? 'w' : '-',
				   (vma->vm_flags & VM_EXEC) ? 'x' : '-',
				   (vma->vm_flags & VM_SHARED) ? 's' : 'p');
		}
	}
	mmap_read_unlock(mm);

	mmput(mm);
	put_task_struct(task);
	return 0;
}

static ssize_t memstat_write(struct file *file, const char __user *buf,
			     size_t count, loff_t *ppos)
{
	char kbuf[32];
	int pid;

	if (count == 0 || count >= sizeof(kbuf))
		return -EINVAL;

	if (copy_from_user(kbuf, buf, count))
		return -EFAULT;

	kbuf[count] = '\0';
	if (kstrtoint(strim(kbuf), 10, &pid) < 0 || pid <= 0)
		return -EINVAL;

	target_pid = pid;
	return count;
}

static int memstat_open(struct inode *inode, struct file *file)
{
	return single_open(file, memstat_show, NULL);
}

static const struct proc_ops memstat_fops = {
	.proc_open    = memstat_open,
	.proc_read    = seq_read,
	.proc_write   = memstat_write,
	.proc_lseek   = seq_lseek,
	.proc_release = single_release,
};

static int __init memstat_init(void)
{
	if (!proc_create(PROC_NAME, 0666, NULL, &memstat_fops)) {
		pr_err("memstat_g7: failed to create /proc/%s\n", PROC_NAME);
		return -ENOMEM;
	}
	pr_info("memstat_g7: loaded (/proc/%s, threshold=%d MB)\n",
		PROC_NAME, threshold_mb);
	return 0;
}

static void __exit memstat_exit(void)
{
	remove_proc_entry(PROC_NAME, NULL);
	pr_info("memstat_g7: unloaded\n");
}

module_init(memstat_init);
module_exit(memstat_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Muhammad Faizan Khan (242840)");
MODULE_DESCRIPTION("Group 7 Memory Stat /proc module");
