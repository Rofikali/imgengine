// ./src/runtime/queue_destroy.c
#include "memory/reservation_internal.h"
#include "runtime/queue_internal.h"
#include "runtime/queue_spsc.h"

#include <stdlib.h>

void img_queue_destroy(img_queue_t *q) {
    if (!q)
        return;

    const size_t bytes = q->allocation_bytes;
    free(q);
    img_backing_release(bytes);
}
