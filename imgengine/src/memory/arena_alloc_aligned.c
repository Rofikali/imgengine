// ./src/memory/arena_alloc_aligned.c
#include "memory/arena.h"

#include <stdint.h>

void *img_arena_alloc_aligned(img_arena_t *arena, size_t size, size_t align) {
    if (!arena || !arena->base || align == 0 || (align & (align - 1u)) != 0 ||
        arena->offset > arena->size)
        return NULL;

    uint8_t *cursor = arena->base + arena->offset;
    size_t padding = (-(uintptr_t)cursor) & (align - 1u);
    size_t remaining = arena->size - arena->offset;
    if (padding > remaining || size > remaining - padding)
        return NULL;

    void *ptr = cursor + padding;
    arena->offset += padding + size;
    return ptr;
}
