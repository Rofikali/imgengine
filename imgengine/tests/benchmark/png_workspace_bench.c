// Linux diagnostic for local PNG and JPEG fixtures. Link against stb and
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
static size_t compressed, filtered, reservation, growths, peak, requests, fail_at, header_peak;

static int reject_request(void) {
    const size_t current = img_backing_reserved_bytes();
    if (current > peak)
        peak = current;
    return ++requests == fail_at;
}

void *__real_malloc(size_t);
void *__real_realloc(void *, size_t);
uint8_t *__real_stbi_load_from_memory(const uint8_t *, int, int *, int *, int *, int);

void *__wrap_realloc(void *ptr, size_t bytes) {
    if (active && reject_request())
        return NULL;
    // The PNG reader builds IDAT using realloc before allocating filtered rows.
    if (active && !filtered) {
        compressed = bytes;
        growths++;
    }
    return __real_realloc(ptr, bytes);
}

void *__wrap_malloc(size_t bytes) {
    if (active && reject_request())
        return NULL;
    if (active && compressed && !filtered)
        filtered = bytes;
    return __real_malloc(bytes);
}

uint8_t *__wrap_stbi_load_from_memory(const uint8_t *data, int size, int *width, int *height,
                                      int *channels, int desired) {
    header_peak = peak;
    reservation = img_backing_reserved_bytes();
    return __real_stbi_load_from_memory(data, size, width, height, channels, desired);
}

static img_result_t decode(img_ctx_t *ctx, const uint8_t *data, size_t size, img_buffer_t *out) {
    peak = header_peak = reservation = compressed = filtered = growths = requests = 0;
    active = 1;
    img_result_t result = img_decode_stb(ctx, data, size, out);
    active = 0;
    return result;
}

static int check_failures(img_ctx_t *ctx, const uint8_t *data, size_t size, img_buffer_t *output,
                          size_t rgb) {
    const size_t count = requests;
    const size_t before = img_backing_reserved_bytes();
    uint8_t *reference = malloc(rgb);
    if (!reference)
        return 1;
    memcpy(reference, output->data, rgb);
    img_slab_free(ctx->local_pool, output->data);
    *output = (img_buffer_t){0};
    for (size_t i = 1; i <= count; ++i) {
        fail_at = i;
        if (decode(ctx, data, size, output) != IMG_ERR_NOMEM || output->data ||
            img_backing_reserved_bytes() != before)
            goto fail;
        fail_at = 0;
        if (decode(ctx, data, size, output) != IMG_SUCCESS || !output->data || requests != count ||
            (size_t)output->stride * output->height != rgb ||
            memcmp(output->data, reference, rgb) || img_backing_reserved_bytes() != before)
            goto fail;
        img_slab_free(ctx->local_pool, output->data);
        *output = (img_buffer_t){0};
    }
    printf("fault_recovery_pairs=%zu\n", count);
    free(reference);
    return 0;
fail:
    fprintf(stderr, "allocation fault or recovery failed at request %zu\n", requests);
    free(reference);
    return 1;
}

int main(int argc, char **argv) {
    if (argc != 2 && !(argc == 3 && !strcmp(argv[2], "--faults")))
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
    if (!data || fread(data, 1, (size_t)size, file) != (size_t)size)
        goto done;
    const int png = memcmp(data, "\x89PNG\r\n\x1a\n", 8) == 0;
    if (!png && (data[0] != 0xff || data[1] != 0xd8))
        goto done;
    size_t block = 32u * 1024u * 1024u;
    ctx.local_pool = img_slab_create(block, block);
    const size_t baseline = img_backing_reserved_bytes();
    if (!ctx.local_pool || decode(&ctx, data, (size_t)size, &output) != IMG_SUCCESS)
        goto done;
    const size_t rgb = (size_t)output.stride * output.height;
    failed = reservation != baseline + compressed + filtered + rgb || peak < reservation ||
             img_backing_reserved_bytes() != baseline || img_backing_peak_bytes() != peak;
    if (png)
        failed |= !compressed || !filtered || header_peak != 0;
    else
        failed |= header_peak <= baseline || peak <= reservation;
    if (!failed && png)
        printf("idat_requests=%zu idat=%zu filtered=%zu rgb=%zu reserved=%zu peak_charge=%zu\n",
               growths, compressed, filtered, rgb, reservation - baseline, peak - baseline);
    else if (!failed)
        printf("header_charge=%zu rgb=%zu peak_charge=%zu\n", header_peak - baseline, rgb,
               peak - baseline);
    if (!failed && argc == 3)
        failed = check_failures(&ctx, data, (size_t)size, &output, rgb);
done:
    if (output.data)
        img_slab_free(ctx.local_pool, output.data);
    img_slab_destroy(ctx.local_pool);
    free(data);
    fclose(file);
    return failed || img_backing_reserved_bytes() != 0;
}
