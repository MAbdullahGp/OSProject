/*
 * Group 7 Scheduler Test Program (schedtest)
 * Owner: Muhammad Akhtar (242756)
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <time.h>
#include <errno.h>
#include <string.h>

static double cpu_time_sec(void)
{
	struct timespec ts;
	clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts);
	return ts.tv_sec + ts.tv_nsec / 1e9;
}

static void cpu_burn(int seconds)
{
	struct timespec start, now;
	volatile unsigned long x = 0;

	clock_gettime(CLOCK_MONOTONIC, &start);
	while (1) {
		for (int i = 0; i < 100000; i++)
			x += i;
		clock_gettime(CLOCK_MONOTONIC, &now);
		if ((now.tv_sec - start.tv_sec) +
		    (now.tv_nsec - start.tv_nsec) / 1e9 >= seconds)
			break;
	}
}

struct worker_spec {
	const char *label;
	int policy;
	int param; /* nice value for SCHED_OTHER, rt_prio for SCHED_RR */
};

int main(void)
{
	struct worker_spec specs[] = {
		{ "NORMAL (nice -5)",  SCHED_OTHER, -5 },
		{ "NORMAL (nice  0)",  SCHED_OTHER,  0 },
		{ "NORMAL (nice 10)",  SCHED_OTHER, 10 },
		{ "SCHED_RR (prio 10)", SCHED_RR,   10 },
		{ "SCHED_RR (prio 20)", SCHED_RR,   20 },
	};
	int n = sizeof(specs) / sizeof(specs[0]);
	int pipes[5][2];
	pid_t pids[5];
	double times_used[5];
	double total_time = 0.0;

	/* Pin all workers to CPU 0 so they contend for the same core */
	cpu_set_t set;
	CPU_ZERO(&set);
	CPU_SET(0, &set);
	sched_setaffinity(0, sizeof(set), &set);

	printf("=== Group 7 Scheduler Test (SCHED_RR slice = 200 ms) ===\n");
	printf("Running %d CPU-bound workers on CPU 0 for 2 seconds...\n\n", n);

	for (int i = 0; i < n; i++) {
		if (pipe(pipes[i]) < 0) {
			perror("pipe");
			return 1;
		}
		pids[i] = fork();
		if (pids[i] == 0) {
			close(pipes[i][0]);
			if (specs[i].policy == SCHED_OTHER) {
				setpriority(PRIO_PROCESS, 0, specs[i].param);
			} else {
				struct sched_param sp = { .sched_priority = specs[i].param };
				if (sched_setscheduler(0, specs[i].policy, &sp) < 0) {
					fprintf(stderr, "Worker %s: sched_setscheduler failed (%s), falling back to NORMAL\n",
						specs[i].label, strerror(errno));
				}
			}
			cpu_burn(2);
			double used = cpu_time_sec();
			write(pipes[i][1], &used, sizeof(used));
			close(pipes[i][1]);
			_exit(0);
		}
		close(pipes[i][1]);
	}

	for (int i = 0; i < n; i++) {
		read(pipes[i][0], &times_used[i], sizeof(double));
		close(pipes[i][0]);
		waitpid(pids[i], NULL, 0);
		total_time += times_used[i];
	}

	printf("%-22s %-12s %-12s\n", "Worker", "CPU Time (s)", "CPU Share (%)");
	printf("------------------------------------------------\n");
	for (int i = 0; i < n; i++) {
		double share = total_time > 0 ? (times_used[i] / total_time) * 100.0 : 0.0;
		printf("%-22s %-12.4f %-12.2f%%\n", specs[i].label, times_used[i], share);
	}

	return 0;
}
