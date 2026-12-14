// Linux diagnostic for the scheduler array and queues, without worker threads.
// Use the same driver for the parent and candidate internal libraries.
#define _POSIX_C_SOURCE 200809L
#include "memory/reservation_internal.h"
#include "runtime/scheduler.h"

#include <stdio.h>
#include <time.h>

static int cpu_time(uint64_t *ns) {
    struct timespec now;
    if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &now))
        return 1;
    *ns = (uint64_t)now.tv_sec * UINT64_C(1000000000) + (uint64_t)now.tv_nsec;
    return 0;
}

static int measure(uint32_t workers, unsigned iterations) {
    img_scheduler_t scheduler = {0};
    uint64_t start, end;
    if (img_backing_reserved_bytes() || img_scheduler_init(&scheduler, workers))
        return 1;
    const size_t live = img_backing_reserved_bytes();
    img_scheduler_destroy(&scheduler);
    if (img_backing_reserved_bytes() || cpu_time(&start))
        return 1;
    for (unsigned i = 0; i < iterations; ++i) {
        if (img_scheduler_init(&scheduler, workers))
            return 1;
        const size_t current = img_backing_reserved_bytes();
        img_scheduler_destroy(&scheduler);
        if (current != live || img_backing_reserved_bytes())
            return 1;
    }
    if (cpu_time(&end) || end < start)
        return 1;
    printf("workers=%u iterations=%u live_bytes=%zu cpu_ns_per_cycle=%.2f\n", workers, iterations,
           live, (double)(end - start) / iterations);
    return 0;
}

int main(void) { return measure(1, 100000) || measure(8, 50000) || measure(64, 2000); }
