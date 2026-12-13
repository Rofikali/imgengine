#include "memory/reservation_internal.h"

#include <stdatomic.h>
#include <stdint.h>

// Caller contexts can outlive their engine. Keep one count across all
// slab and arena lifetimes, independent of engine resets and thread IDs.
static atomic_size_t reserved_bytes;

size_t img_backing_reserved_bytes(void) {
    return atomic_load_explicit(&reserved_bytes, memory_order_relaxed);
}

bool img_backing_reserve(size_t bytes) {
    size_t current = img_backing_reserved_bytes();
    do {
        if (bytes > SIZE_MAX - current)
            return false;
    } while (!atomic_compare_exchange_weak_explicit(&reserved_bytes, &current, current + bytes,
                                                    memory_order_relaxed, memory_order_relaxed));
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
