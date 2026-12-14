#include "memory/reservation_internal.h"

#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>

// Caller contexts can outlive their engine. Keep one count across all
// slab and arena lifetimes, independent of engine resets and thread IDs.
static atomic_size_t reserved_bytes;
static atomic_size_t peak_bytes;
static atomic_size_t overflows;

size_t img_backing_reserved_bytes(void) {
    return atomic_load_explicit(&reserved_bytes, memory_order_relaxed);
}

size_t img_backing_peak_bytes(void) {
    return atomic_load_explicit(&peak_bytes, memory_order_relaxed);
}

size_t img_backing_overflows(void) {
    return atomic_load_explicit(&overflows, memory_order_relaxed);
}

static void record_overflow(void) {
    size_t count = img_backing_overflows();
    while (count != SIZE_MAX) {
        if (atomic_compare_exchange_weak_explicit(&overflows, &count, count + 1,
                                                  memory_order_relaxed, memory_order_relaxed))
            break;
    }
}

bool img_backing_reserve(size_t bytes) {
    size_t current = img_backing_reserved_bytes();
    do {
        if (bytes > SIZE_MAX - current) {
            record_overflow();
            return false;
        }
    } while (!atomic_compare_exchange_weak_explicit(&reserved_bytes, &current, current + bytes,
                                                    memory_order_relaxed, memory_order_relaxed));
    // Use the total from this successful CAS. Another thread may already
    // have released its allocation before we publish the high-water mark.
    const size_t total = current + bytes;
    size_t peak = img_backing_peak_bytes();
    while (total > peak) {
        if (atomic_compare_exchange_weak_explicit(&peak_bytes, &peak, total, memory_order_relaxed,
                                                  memory_order_relaxed))
            break;
    }
    return true;
}

bool img_backing_release(size_t bytes) {
    size_t current = img_backing_reserved_bytes();
    do {
        if (bytes > current)
            return false;
    } while (!atomic_compare_exchange_weak_explicit(&reserved_bytes, &current, current - bytes,
                                                    memory_order_relaxed, memory_order_relaxed));
    return true;
}

void *img_backing_calloc(size_t count, size_t size) {
    if (!size || !count || count > SIZE_MAX / size)
        return NULL;
    const size_t bytes = count * size;
    if (!img_backing_reserve(bytes))
        return NULL;
    void *ptr = calloc(count, size);
    if (!ptr)
        img_backing_release(bytes);
    return ptr;
}

void img_backing_free(void *ptr, size_t bytes) {
    if (!ptr)
        return;
    free(ptr);
    img_backing_release(bytes);
}
