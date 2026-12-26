/* sampler PID: where the threads of a process spend their user time, one "thread address" line per millisecond of
 * CPU time, until it is stopped. Build: cc -O2 -o sampler sampler.c. For machines without perf. */
#define _GNU_SOURCE
#include <dirent.h>
#include <linux/perf_event.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

enum { kPages = 256, kPage = 4096, kThreads = 512 };

int main(int argc, char **argv)
{
    struct { int tid; struct perf_event_mmap_page *ring; } t[kThreads];
    int n = 0;
    if (argc != 2) return 2;
    const int pid = atoi(argv[1]);
    char path[64];
    snprintf(path, sizeof path, "/proc/%d/task", pid);
    DIR *dir = opendir(path);
    if (dir == NULL) { perror(path); return 1; }
    for (struct dirent *e; (e = readdir(dir)) != NULL && n < kThreads;) {
        const int tid = atoi(e->d_name);
        if (tid == 0) continue;
        struct perf_event_attr a = {.size = sizeof a, .type = PERF_TYPE_SOFTWARE, .config = PERF_COUNT_SW_TASK_CLOCK,
                                    .sample_period = 1000000, .sample_type = PERF_SAMPLE_IP, .exclude_kernel = 1, .exclude_hv = 1};
        const int fd = (int)syscall(SYS_perf_event_open, &a, tid, -1, -1, 0);
        if (fd < 0) { perror("perf_event_open"); continue; }
        void *ring = mmap(NULL, (kPages + 1) * kPage, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        if (ring == MAP_FAILED) { perror("mmap"); continue; }
        t[n].tid = tid;
        t[n++].ring = ring;
    }
    const struct timespec wait = {0, 50000000};
    while (kill(pid, 0) == 0) {
        nanosleep(&wait, NULL);
        for (int i = 0; i < n; i++) {
            const uint64_t head = __atomic_load_n(&t[i].ring->data_head, __ATOMIC_ACQUIRE);
            uint64_t at = t[i].ring->data_tail;
            const char *data = (const char *)t[i].ring + kPage;
            while (at < head) {
                const struct perf_event_header *r = (const void *)(data + at % (kPages * kPage));
                if (r->type == PERF_RECORD_SAMPLE)
                    printf("%d %lx\n", t[i].tid, *(const uint64_t *)(data + (at + 8) % (kPages * kPage)));
                at += r->size;
            }
            __atomic_store_n(&t[i].ring->data_tail, at, __ATOMIC_RELEASE);
        }
        fflush(stdout);
    }
    return 0;
}
