// Compile this driver against both C17 ledger revisions.
#define _POSIX_C_SOURCE 200809L
#include "memory/reservation_internal.h"
#include <stdint.h>
#include <stdio.h>
#include <time.h>

static int cpu_time(uint64_t *ns) {
    struct timespec now;
    if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &now))
        return 1;
    *ns = (uint64_t)now.tv_sec * UINT64_C(1000000000) + (uint64_t)now.tv_nsec;
    return 0;
}

int main(void) {
    enum { iterations = 2000000 };
    uint64_t start, end;
    if (img_backing_reserved_bytes() || !img_backing_reserve(4096) || !img_backing_release(4096) ||
        cpu_time(&start))
        return 1;
    for (unsigned i = 0; i < iterations; ++i) {
        const size_t bytes = 1 + (i & 4095u);
        if (!img_backing_reserve(bytes) || !img_backing_release(bytes))
            return 1;
    }
    if (cpu_time(&end) || end < start || img_backing_reserved_bytes())
        return 1;
    printf("pairs=%u cpu_ns_per_pair=%.3f\n", (unsigned)iterations,
           (double)(end - start) / iterations);
    return 0;
}
