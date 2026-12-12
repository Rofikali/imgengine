// ./src/memory/arena_alloc.c
#include "memory/align.h"
#include "memory/arena.h"

#include <stdint.h>

void *img_arena_alloc(img_arena_t *arena, size_t size) {
    if (size > SIZE_MAX - 63u)
        return NULL;

    return img_arena_alloc_aligned(arena, img_align64(size), 16);
}
