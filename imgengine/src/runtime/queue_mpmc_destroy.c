// ./src/runtime/queue_mpmc_destroy.c
#include "memory/reservation_internal.h"
#include "runtime/queue_mpmc.h"

#include <stdlib.h>
#include <string.h>

void img_mpmc_destroy(img_mpmc_queue_t *q) {
    if (!q)
        return;

    if (q->cells) {
        free(q->cells);
        img_backing_release(q->allocation_bytes);
    }
    memset(q, 0, sizeof(*q));
}
