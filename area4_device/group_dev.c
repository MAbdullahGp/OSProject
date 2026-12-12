// SPDX-License-Identifier: GPL-2.0
/*
 * Group 7 Character Device Driver (/dev/group7)
 * Owner: Muhammad Faizan Khan (242840)
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/wait.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/ioctl.h>

#define DEVICE_NAME "group7"
#define PROC_NAME   "group7_stats"
#define BUF_SIZE    4096 /* ((7 mod 4) + 1) KB = 4 KB */

#define GROUP7_IOC_MAGIC     'G'
#define GROUP7_IOC_CLEAR     _IO(GROUP7_IOC_MAGIC, 1)
#define GROUP7_IOC_GET_COUNT _IOR(GROUP7_IOC_MAGIC, 2, int)

static char dev_buf[BUF_SIZE];
static size_t data_len;
static DEFINE_MUTEX(dev_mutex);
static DECLARE_WAIT_QUEUE_HEAD(read_wq);

/* Driver statistics for /proc/group7_stats */
static unsigned long stat_opens;
static unsigned long stat_bytes_read;
static unsigned long stat_bytes_written;

static int group_open(struct inode *inode, struct file *file)
{
	mutex_lock(&dev_mutex);
	stat_opens++;
	mutex_unlock(&dev_mutex);
	return 0;
}

static int group_release(struct inode *inode, struct file *file)
{
	return 0;
}

static ssize_t group_read(struct file *file, char __user *buf,
			  size_t count, loff_t *ppos)
{
	size_t to_copy;

	if (mutex_lock_interruptible(&dev_mutex))
		return -ERESTARTSYS;

	/* Blocking read: wait until data is available */
	while (data_len == 0) {
		mutex_unlock(&dev_mutex);
		if (file->f_flags & O_NONBLOCK)
			return -EAGAIN;
		if (wait_event_interruptible(read_wq, data_len > 0))
			return -ERESTARTSYS;
		if (mutex_lock_interruptible(&dev_mutex))
			return -ERESTARTSYS;
	}

	to_copy = min(count, data_len);
	if (copy_to_user(buf, dev_buf, to_copy)) {
		mutex_unlock(&dev_mutex);
		return -EFAULT;
	}

	/* Shift remaining data */
	if (data_len > to_copy)
		memmove(dev_buf, dev_buf + to_copy, data_len - to_copy);
	data_len -= to_copy;
	stat_bytes_read += to_copy;

	mutex_unlock(&dev_mutex);
	return to_copy;
}

static ssize_t group_write(struct file *file, const char __user *buf,
			   size_t count, loff_t *ppos)
{
	size_t space;
	size_t to_write;

	if (mutex_lock_interruptible(&dev_mutex))
		return -ERESTARTSYS;

	space = BUF_SIZE - data_len;
	if (space == 0) {
		mutex_unlock(&dev_mutex);
		return -ENOSPC;
	}

	to_write = min(count, space);
	if (copy_from_user(dev_buf + data_len, buf, to_write)) {
		mutex_unlock(&dev_mutex);
		return -EFAULT;
	}

	data_len += to_write;
	stat_bytes_written += to_write;

	mutex_unlock(&dev_mutex);
	wake_up_interruptible(&read_wq);

	return to_write;
}

static long group_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int count;

	switch (cmd) {
	case GROUP7_IOC_CLEAR:
		mutex_lock(&dev_mutex);
		memset(dev_buf, 0, BUF_SIZE);
		data_len = 0;
		mutex_unlock(&dev_mutex);
		return 0;

	case GROUP7_IOC_GET_COUNT:
		mutex_lock(&dev_mutex);
		count = (int)data_len;
		mutex_unlock(&dev_mutex);
		if (copy_to_user((int __user *)arg, &count, sizeof(count)))
			return -EFAULT;
		return 0;

	default:
		return -ENOTTY;
	}
}

static const struct file_operations group_fops = {
	.owner          = THIS_MODULE,
	.open           = group_open,
	.release        = group_release,
	.read           = group_read,
	.write          = group_write,
	.unlocked_ioctl = group_ioctl,
};

static struct miscdevice group_miscdev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name  = DEVICE_NAME,
	.fops  = &group_fops,
	.mode  = 0666,
};

static int stats_show(struct seq_file *m, void *v)
{
	mutex_lock(&dev_mutex);
	seq_puts(m, "=== /dev/group7 Driver Statistics ===\n");
	seq_printf(m, "Buffer Size   : %d bytes\n", BUF_SIZE);
	seq_printf(m, "Current Bytes : %zu bytes\n", data_len);
	seq_printf(m, "Total Opens   : %lu\n", stat_opens);
	seq_printf(m, "Bytes Read    : %lu\n", stat_bytes_read);
	seq_printf(m, "Bytes Written : %lu\n", stat_bytes_written);
	mutex_unlock(&dev_mutex);
	return 0;
}

static int stats_open(struct inode *inode, struct file *file)
{
	return single_open(file, stats_show, NULL);
}

static const struct proc_ops stats_fops = {
	.proc_open    = stats_open,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = single_release,
};

static int __init group_dev_init(void)
{
	int ret;

	ret = misc_register(&group_miscdev);
	if (ret) {
		pr_err("group_dev: failed to register misc device\n");
		return ret;
	}

	if (!proc_create(PROC_NAME, 0444, NULL, &stats_fops))
		pr_warn("group_dev: failed to create /proc/%s\n", PROC_NAME);

	pr_info("group_dev: loaded (/dev/%s, buffer=%d bytes)\n",
		DEVICE_NAME, BUF_SIZE);
	return 0;
}

static void __exit group_dev_exit(void)
{
	remove_proc_entry(PROC_NAME, NULL);
	misc_deregister(&group_miscdev);
	pr_info("group_dev: unloaded\n");
}

module_init(group_dev_init);
module_exit(group_dev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Muhammad Faizan Khan (242840)");
MODULE_DESCRIPTION("Group 7 Character Device Driver (/dev/group7)");
