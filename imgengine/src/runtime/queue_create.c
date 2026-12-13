// ./src/runtime/queue_create.c
#include "memory/reservation_internal.h"
#include "runtime/queue_internal.h"
#include "runtime/queue_spsc.h"

#include <limits.h>
#include <stdlib.h>

img_queue_t *img_queue_create(uint32_t power) {
    if (power >= sizeof(uint32_t) * CHAR_BIT - 1u)
        return NULL;

    // Keep the header and slots in one allocation. Each slot is written
    // before publication, so unused slots need no initialization.
    const size_t capacity = 1u << power;
    const size_t alignment = alignof(img_queue_t);
    const size_t padding = alignment - 1u;
    if (capacity > (SIZE_MAX - sizeof(img_queue_t) - padding) / sizeof(void *))
        return NULL;
    const size_t bytes = sizeof(img_queue_t) + capacity * sizeof(void *);
    const size_t allocation_bytes = (bytes + padding) & ~padding;
    if (!img_backing_reserve(allocation_bytes))
        return NULL;

    img_queue_t *q = aligned_alloc(alignment, allocation_bytes);
    if (!q) {
        img_backing_release(allocation_bytes);
        return NULL;
    }

    q->allocation_bytes = allocation_bytes;
    q->capacity = (uint32_t)capacity;
    q->mask = q->capacity - 1;
    q->head = 0;
    q->tail = 0;
    return q;
}
