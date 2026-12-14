// ./src/memory/slab_destroy.c
#include "memory/slab.h"
#include "memory/slab_internal.h"
#include "memory/numa.h"
#include "memory/reservation_internal.h"

#include <stdlib.h>

void img_slab_destroy(img_slab_pool_t *pool) {
    if (!pool)
        return;

    const size_t charge =
        pool->total_size + sizeof(*pool) + pool->block_count * sizeof(*pool->allocated);
    pthread_mutex_destroy(&pool->lock);
    free(pool->allocated);
    img_numa_free(pool->memory, pool->total_size);
    free(pool);
    img_backing_release(charge);
}
