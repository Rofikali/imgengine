// ./src/memory/slab_create.c
#include "memory/align.h"
#include "memory/slab.h"
#include "memory/slab_internal.h"
#include "memory/numa.h"
#include "memory/reservation_internal.h"

#include <stdint.h>
#include <stdlib.h>

img_slab_pool_t *img_slab_create(size_t total_size, size_t block_size) {
    if (total_size == 0 || block_size == 0 || total_size > SIZE_MAX - 63u ||
        block_size > SIZE_MAX - 63u)
        return NULL;

    block_size = img_align64(block_size);
    const size_t block_count = img_align64(total_size) / block_size;
    if (block_count == 0)
        return NULL;

    // The backing range and bitmap must describe exactly the same whole blocks.
    total_size = block_count * block_size;
    // One byte of ownership state per complete block, plus the descriptor.
    img_slab_pool_t *pool;
    if (total_size > SIZE_MAX - sizeof(*pool) ||
        block_count > (SIZE_MAX - total_size - sizeof(*pool)) / sizeof(*pool->allocated))
        return NULL;
    const size_t charge = total_size + sizeof(*pool) + block_count * sizeof(*pool->allocated);
    if (!img_backing_reserve(charge))
        return NULL;

    pool = malloc(sizeof(*pool));
    if (!pool)
        goto fail_reservation;

    int node = img_numa_get_node();

    pool->memory = img_numa_alloc_onnode(total_size, node);
    if (!pool->memory)
        goto fail_pool;

    pool->allocated = calloc(block_count, sizeof(*pool->allocated));
    if (!pool->allocated)
        goto fail_memory;
    if (pthread_mutex_init(&pool->lock, NULL) != 0)
        goto fail_bitmap;

    pool->numa_node = node;
    pool->total_size = total_size;
    pool->block_size = block_size;
    pool->block_count = block_count;
    pool->free_list = NULL;

    uint8_t *ptr = (uint8_t *)pool->memory;

    for (size_t i = 0; i < pool->block_count; i++) {
        slab_block_t *block = (slab_block_t *)(ptr + i * block_size);
        block->next = pool->free_list;
        pool->free_list = block;
    }

    return pool;

fail_bitmap:
    free(pool->allocated);
fail_memory:
    img_numa_free(pool->memory, total_size);
fail_pool:
    free(pool);
fail_reservation:
    img_backing_release(charge);
    return NULL;
}
