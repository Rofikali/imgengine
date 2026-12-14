// Linux diagnostic for local PNG fixtures. Link against the real decoder and
// wrap only this executable's allocation calls. See the ownership contract.
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core/buffer.h"
#include "core/context_internal.h"
#include "io/decoder/decoder_entry.h"
#include "memory/reservation_internal.h"
#include "memory/slab.h"

static int active;
static size_t compressed, filtered, reservation, growths;

void *__real_malloc(size_t);
void *__real_realloc(void *, size_t);
uint8_t *__real_stbi_load_from_memory(const uint8_t *, int, int *, int *, int *, int);

void *__wrap_realloc(void *ptr, size_t bytes) {
    // The PNG reader builds IDAT using realloc before allocating filtered rows.
    if (active && !filtered) {
        compressed = bytes;
        growths++;
    }
    return __real_realloc(ptr, bytes);
}

void *__wrap_malloc(size_t bytes) {
    if (active && compressed && !filtered)
        filtered = bytes;
    return __real_malloc(bytes);
}

uint8_t *__wrap_stbi_load_from_memory(const uint8_t *data, int size, int *width, int *height,
                                      int *channels, int desired) {
    reservation = img_backing_reserved_bytes();
    active = 1;
    uint8_t *result = __real_stbi_load_from_memory(data, size, width, height, channels, desired);
    active = 0;
    return result;
}

int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    FILE *file = fopen(argv[1], "rb");
    if (!file)
        return 1;
    int failed = 1;
    img_buffer_t output = {0};
    img_ctx_t ctx = {0};
    uint8_t *data = NULL;
    if (fseek(file, 0, SEEK_END))
        goto done;
    long size = ftell(file);
    if (size < 8 || size > INT_MAX || fseek(file, 0, SEEK_SET))
        goto done;
    data = malloc((size_t)size);
    if (!data || fread(data, 1, (size_t)size, file) != (size_t)size ||
        memcmp(data, "\x89PNG\r\n\x1a\n", 8))
        goto done;
    size_t block = 32u * 1024u * 1024u;
    ctx.local_pool = img_slab_create(block, block);
    if (!ctx.local_pool || img_decode_stb(&ctx, data, (size_t)size, &output) != IMG_SUCCESS)
        goto done;
    const size_t rgb = (size_t)output.stride * output.height;
    printf("%s idat_requests=%zu idat=%zu filtered=%zu rgb=%zu reserved=%zu\n", argv[1], growths,
           compressed, filtered, rgb, reservation - block);
    failed = !compressed || !filtered || reservation != block + compressed + filtered + rgb ||
             img_backing_reserved_bytes() != block;
done:
    if (output.data)
        img_slab_free(ctx.local_pool, output.data);
    img_slab_destroy(ctx.local_pool);
    free(data);
    fclose(file);
    return failed || img_backing_reserved_bytes() != 0;
}
