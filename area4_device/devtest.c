/*
 * Group 7 Device Driver Test Program (devtest)
 * Owner: Muhammad Faizan Khan (242840)
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/wait.h>

#define DEVICE_PATH "/dev/group7"
#define GROUP7_IOC_MAGIC     'G'
#define GROUP7_IOC_CLEAR     _IO(GROUP7_IOC_MAGIC, 1)
#define GROUP7_IOC_GET_COUNT _IOR(GROUP7_IOC_MAGIC, 2, int)

int main(void)
{
	int fd, count = 0;
	char buf[256];
	pid_t pid1, pid2;

	printf("=== Group 7 Device Driver Test (/dev/group7) ===\n\n");

	fd = open(DEVICE_PATH, O_RDWR);
	if (fd < 0) {
		perror("open /dev/group7");
		return 1;
	}

	/* Clear buffer first */
	if (ioctl(fd, GROUP7_IOC_CLEAR) < 0)
		perror("ioctl CLEAR");
	close(fd);

	/* Concurrent writes from two child processes */
	pid1 = fork();
	if (pid1 == 0) {
		int cfd = open(DEVICE_PATH, O_WRONLY);
		for (int i = 0; i < 5; i++) {
			char msg[64];
			int len = snprintf(msg, sizeof(msg), "[Writer1-msg%d] ", i);
			write(cfd, msg, len);
			usleep(10000);
		}
		close(cfd);
		_exit(0);
	}

	pid2 = fork();
	if (pid2 == 0) {
		int cfd = open(DEVICE_PATH, O_WRONLY);
		for (int i = 0; i < 5; i++) {
			char msg[64];
			int len = snprintf(msg, sizeof(msg), "[Writer2-msg%d] ", i);
			write(cfd, msg, len);
			usleep(10000);
		}
		close(cfd);
		_exit(0);
	}

	waitpid(pid1, NULL, 0);
	waitpid(pid2, NULL, 0);

	fd = open(DEVICE_PATH, O_RDWR);
	if (ioctl(fd, GROUP7_IOC_GET_COUNT, &count) == 0)
		printf("Bytes in /dev/group7 after concurrent writes: %d\n", count);

	ssize_t n = read(fd, buf, sizeof(buf) - 1);
	if (n > 0) {
		buf[n] = '\0';
		printf("Read %zd bytes: %s\n", n, buf);
	}

	if (ioctl(fd, GROUP7_IOC_CLEAR) == 0) {
		ioctl(fd, GROUP7_IOC_GET_COUNT, &count);
		printf("Bytes after GROUP7_IOC_CLEAR: %d\n", count);
	}
	close(fd);

	/* Print /proc/group7_stats */
	printf("\n--- /proc/group7_stats ---\n");
	FILE *fp = fopen("/proc/group7_stats", "r");
	if (fp) {
		while (fgets(buf, sizeof(buf), fp))
			printf("%s", buf);
		fclose(fp);
	}

	return 0;
}
