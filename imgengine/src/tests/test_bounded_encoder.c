#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <turbojpeg.h>

#include "core/buffer.h"
#include "core/context_internal.h"
#include "io/encoder/encoder_entry.h"
#include "memory/reservation_internal.h"

/*
 * This is deliberately a link-time test-only failure injection.  It reaches
 * the shared encoder's destination malloc without creating a production
 * configuration switch or changing the public ABI.
 */
static atomic_bool g_fail_next_malloc = false;
static size_t destination_size;
static size_t reservation_at_malloc;

void *__real_malloc(size_t size);

void *__wrap_malloc(size_t size) {
    if (atomic_exchange_explicit(&g_fail_next_malloc, false, memory_order_acq_rel)) {
        destination_size = size;
        reservation_at_malloc = img_backing_reserved_bytes();
        return NULL;
    }
    return __real_malloc(size);
}

static int output_is_empty(const uint8_t *data, size_t size) { return data == NULL && size == 0; }

static int test_ordinary_encoder(img_ctx_t *ctx) {
    // Two odd-width RGB rows with one padding byte each.
    uint8_t pixels[20] = {17,  31,  47,  53,  61,  73,  89,  97,  101, 0,
                          103, 107, 109, 113, 127, 131, 137, 139, 149, 0};
    img_buffer_t frame = {.data = pixels, .width = 3, .height = 2, .channels = 3, .stride = 10};
    const int samples[] = {TJSAMP_444, TJSAMP_422, TJSAMP_420, TJSAMP_GRAY};
    const int qualities[] = {85, 92, 75, 100};
    tjhandle codec = tjInitCompress();
    if (!codec)
        return 1;
    int failed = 1;
    uint8_t *out = NULL, *direct = NULL;
    size_t length = 0;
    for (size_t i = 0; i < sizeof(samples) / sizeof(samples[0]); i++) {
        const unsigned long bound = tjBufSize(3, 2, samples[i]);
        const size_t filler = SIZE_MAX - bound + 1;
        if (!img_backing_reserve(filler))
            goto done;
        int rc = img_encode_from_buffer_ex(ctx, &frame, &out, &length, qualities[i], samples[i]);
        int rejected =
            rc == -1 && output_is_empty(out, length) && img_backing_reserved_bytes() == filler;
        if (!img_backing_release(filler) || !rejected) {
            fprintf(stderr, "ordinary encoder ignored reservation overflow\n");
            goto done;
        }

        destination_size = reservation_at_malloc = 0;
        atomic_store(&g_fail_next_malloc, true);
        if (img_encode_from_buffer_ex(ctx, &frame, &out, &length, qualities[i], samples[i]) != -1 ||
            !output_is_empty(out, length) || destination_size != bound ||
            reservation_at_malloc != bound || img_backing_reserved_bytes()) {
            fprintf(stderr, "ordinary allocation did not reserve and roll back its bound\n");
            goto done;
        }

        unsigned long direct_size = 0;
        if (tjCompress2(codec, pixels, 3, 10, 2, TJPF_RGB, &direct, &direct_size, samples[i],
                        qualities[i], TJFLAG_FASTDCT) != 0 ||
            img_encode_from_buffer_ex(ctx, &frame, &out, &length, qualities[i], samples[i]) != 0 ||
            !out || length != direct_size || memcmp(out, direct, length) ||
            img_backing_reserved_bytes()) {
            fprintf(stderr, "ordinary encoder changed JPEG bytes or retained a charge\n");
            goto done;
        }
        tjFree(direct);
        direct = NULL;
        free(out);
        out = NULL;
    }

    frame.stride = 8;
    length = 1;
    if (img_encode_from_buffer(ctx, &frame, &out, &length) != -1 || !output_is_empty(out, length))
        goto done;
    frame.stride = 0; // TurboJPEG's packed-row convention.
    if (img_encode_from_buffer(ctx, &frame, &out, &length) || !out || !length)
        goto done;
    failed = 0;
done:
    tjFree(direct);
    free(out);
    tjDestroy(codec);
    return failed;
}

int main(void) {
    uint8_t pixels[] = {17, 31, 47};
    img_ctx_t context = {0};
    img_buffer_t buffer = {
        .data = pixels,
        .width = 1,
        .height = 1,
        .channels = 3,
        .stride = 3,
    };
    const unsigned long bound = tjBufSize(1, 1, TJSAMP_444);
    uint8_t *output = (uint8_t *)(uintptr_t)1;
    size_t output_size = 1;

    if (bound == 0 || bound > SIZE_MAX) {
        fprintf(stderr, "invalid TurboJPEG bound\n");
        return 1;
    }
    if (img_encode_from_buffer_bounded(&context, &buffer, &output, &output_size, 0) !=
            IMG_ERR_SECURITY ||
        !output_is_empty(output, output_size)) {
        fprintf(stderr, "zero bounded-output budget was not failure-atomic\n");
        return 1;
    }
    output = (uint8_t *)(uintptr_t)1;
    output_size = 1;
    if (img_encode_from_buffer_bounded(&context, &buffer, &output, &output_size,
                                       (size_t)bound - 1u) != IMG_ERR_SECURITY ||
        !output_is_empty(output, output_size)) {
        fprintf(stderr, "under-bound output budget was not failure-atomic\n");
        return 1;
    }

    // Leave one byte less than the worst-case destination. No real large allocation.
    const size_t occupied = SIZE_MAX - (size_t)bound + 1;
    if (!img_backing_reserve(occupied))
        return 1;
    img_result_t status =
        img_encode_from_buffer_bounded(&context, &buffer, &output, &output_size, (size_t)bound);
    if (status != IMG_ERR_NOMEM || !output_is_empty(output, output_size) ||
        img_backing_reserved_bytes() != occupied) {
        fprintf(stderr, "destination reservation overflow was not rejected atomically\n");
        free(output);
        return 1;
    }
    if (!img_backing_release(occupied))
        return 1;

    atomic_store_explicit(&g_fail_next_malloc, true, memory_order_release);
    output = (uint8_t *)(uintptr_t)1;
    output_size = 1;
    if (img_encode_from_buffer_bounded(&context, &buffer, &output, &output_size, (size_t)bound) !=
            IMG_ERR_NOMEM ||
        !output_is_empty(output, output_size) || destination_size != bound ||
        reservation_at_malloc != bound || img_backing_reserved_bytes() != 0) {
        fprintf(stderr, "bounded-output allocation failure was not failure-atomic\n");
        return 1;
    }

    if (img_encode_from_buffer_bounded(&context, &buffer, &output, &output_size, (size_t)bound) !=
            IMG_SUCCESS ||
        !output || output_size == 0 || output_size > (size_t)bound || output[0] != 0xff ||
        output[1] != 0xd8) {
        fprintf(stderr, "bounded encoder did not recover after allocation failure\n");
        free(output);
        return 1;
    }
    uint8_t *reference = NULL;
    size_t reference_size = 0;
    if (img_backing_reserved_bytes() != 0 ||
        img_encode_from_buffer(&context, &buffer, &reference, &reference_size) != 0 || !reference ||
        reference_size != output_size || memcmp(reference, output, output_size)) {
        fprintf(stderr, "bounded JPEG handoff changed the bytes or retained a charge\n");
        free(reference);
        free(output);
        return 1;
    }
    // Leave exactly enough space for the original allocation. Optional
    // compaction must be skipped without losing the charge or changing bytes.
    const size_t filler = SIZE_MAX - (size_t)bound;
    size_t capacity = 0, retained_size = 0;
    uint8_t *retained = NULL;
    if (!img_backing_reserve(filler) ||
        img_encode_from_buffer_retained(&context, &buffer, &retained, &retained_size, (size_t)bound,
                                        &capacity) != IMG_SUCCESS ||
        capacity != bound || retained_size != output_size ||
        memcmp(output, retained, retained_size) || img_backing_reserved_bytes() != SIZE_MAX)
        return 1;
    img_backing_free(retained, capacity);
    if (!img_backing_release(filler) || img_backing_reserved_bytes())
        return 1;
    free(reference);
    free(output);
    if (test_ordinary_encoder(&context))
        return 1;
    img_encoder_release_thread();
    img_encoder_release_thread();
    return 0;
}
