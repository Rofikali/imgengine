#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "core/buffer.h"
#include "core/context_internal.h"
#include "io/decoder/decoder_dispatch.h"
#include "memory/reservation_internal.h"
#include "memory/slab.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (!data || size == 0 || size > (8u * 1024u * 1024u))
        return 0;

    static img_slab_pool_t *pool = NULL;
    if (!pool)
        pool = img_slab_create(8u * 1024u * 1024u, 8u * 1024u * 1024u);
    if (!pool)
        return 0;

    img_ctx_t ctx = {.local_pool = pool};
    img_buffer_t output = {0};
    const size_t before = img_backing_reserved_bytes();
    img_result_t status = img_decode_dispatch(&ctx, data, size, &output);
    if ((status == IMG_SUCCESS) != (output.data != NULL) || img_backing_reserved_bytes() != before)
        abort();
    if (output.data)
        img_slab_free(pool, output.data);
    // This pool has a single block. A leaked borrow would mask future inputs.
    uint8_t *probe = img_slab_alloc(pool);
    if (!probe)
        abort();
    img_slab_free(pool, probe);
    return 0;
}
