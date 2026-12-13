// ./include/runtime/queue_internal.h
#ifndef IMGENGINE_RUNTIME_QUEUE_INTERNAL_H
#define IMGENGINE_RUNTIME_QUEUE_INTERNAL_H

#include <stdalign.h>
#include <stddef.h>
#include <stdint.h>

struct img_queue {
    size_t allocation_bytes;
    uint32_t capacity;
    uint32_t mask;

    alignas(64) uint32_t head;
    alignas(64) uint32_t tail;
    alignas(64) void *buffer[];
};

#endif /* IMGENGINE_RUNTIME_QUEUE_INTERNAL_H */
