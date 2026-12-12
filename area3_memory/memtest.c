/*
 * Group 7 Memory Test Program (memtest)
 * Owner: Muhammad Faizan Khan (242840)
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

#define STEP_MB 30
#define STEPS   4

static void register_pid(void)
{
	int fd = open("/proc/memstat_g7", O_WRONLY);
	if (fd < 0) {
		perror("open /proc/memstat_g7");
		return;
	}
	char buf[32];
	int len = snprintf(buf, sizeof(buf), "%d\n", getpid());
	write(fd, buf, len);
	close(fd);
}

static void print_memstat(void)
{
	FILE *fp = fopen("/proc/memstat_g7", "r");
	if (!fp) {
		perror("fopen /proc/memstat_g7");
		return;
	}
	char line[256];
	int lines = 0;
	while (fgets(line, sizeof(line), fp) && lines < 14) {
		printf("%s", line);
		lines++;
	}
	fclose(fp);
}

int main(void)
{
	void *ptrs[STEPS] = { NULL };
	size_t step_bytes = (size_t)STEP_MB * 1024 * 1024;

	printf("=== Group 7 Memory Test (PID: %d, Threshold: 80 MB) ===\n\n", getpid());
	register_pid();

	printf("--- Initial state ---\n");
	print_memstat();

	for (int i = 0; i < STEPS; i++) {
		ptrs[i] = malloc(step_bytes);
		if (!ptrs[i]) {
			perror("malloc");
			break;
		}
		/* Touch every page so resident pages and minor faults increase */
		memset(ptrs[i], 0xAA, step_bytes);
		printf("\n--- After allocating & touching +%d MB (Total %d MB) ---\n",
		       STEP_MB, (i + 1) * STEP_MB);
		print_memstat();
	}

	for (int i = 0; i < STEPS; i++)
		free(ptrs[i]);

	return 0;
}
