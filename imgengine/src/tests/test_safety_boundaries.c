#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <turbojpeg.h>
#include <unistd.h>

#include "api/api_internal.h"

#include "core/buffer.h"
#include "core/context_internal.h"
#include "core/result.h"
#include "io/decoder/decoder_entry.h"
#include "memory/arena.h"
#include "memory/reservation_internal.h"
#include "memory/slab.h"
#include "runtime/queue_mpmc.h"
#include "runtime/scheduler.h"
#include "security/input_validator.h"

// Exercise both first use and reuse on a thread whose TLS is destroyed before
// LeakSanitizer checks the process. Header rejection must not borrow a slab.
static void *decode_on_short_lived_thread(void *failure) {
    const uint8_t invalid[] = {0x00, 0x00, 0x00, 0x00};
    img_ctx_t ctx = {0};
    img_buffer_t output = {0};
    for (int attempt = 0; attempt < 2; attempt++) {
        int rc = img_decode_to_buffer(&ctx, invalid, sizeof(invalid), &output);
        if (rc != IMG_ERR_FORMAT || output.data != NULL) {
            fprintf(stderr, "invalid JPEG header attempt %d returned %d\n", attempt, rc);
            return failure;
        }
    }
    return NULL;
}

static int test_decoder_thread_exit(void) {
    pthread_t thread;
    void *result = NULL;
    int failure = 1;
    if (pthread_create(&thread, NULL, decode_on_short_lived_thread, &failure) != 0)
        return 1;
    if (pthread_join(thread, &result) != 0 || result != NULL) {
        fprintf(stderr, "JPEG decoder thread failed to reject an invalid header\n");
        return 1;
    }
    return 0;
}

static int expect_result(const char *name, img_result_t actual, img_result_t expected) {
    if (actual == expected)
        return 0;
    fprintf(stderr, "%s: expected %s, got %s\n", name, img_result_name(expected),
            img_result_name(actual));
    return 1;
}

static int test_input_validation(void) {
    int failures = 0;

    failures += expect_result("minimal valid", img_security_validate_request(1, 1, 1), IMG_SUCCESS);
    failures +=
        expect_result("zero width", img_security_validate_request(0, 1, 1), IMG_ERR_SECURITY);
    failures +=
        expect_result("zero file", img_security_validate_request(1, 1, 0), IMG_ERR_SECURITY);
    failures += expect_result("dimension cap", img_security_validate_request(16385, 1, SIZE_MAX),
                              IMG_ERR_SECURITY);
    failures += expect_result("compression ratio", img_security_validate_request(1000, 1, 2),
                              IMG_ERR_SECURITY);
    failures += expect_result("compression ratio boundary",
                              img_security_validate_request(1000, 1, 3), IMG_SUCCESS);
    failures += expect_result("large file arithmetic",
                              img_security_validate_request(1, 1, SIZE_MAX), IMG_SUCCESS);
    return failures;
}

static int test_png_chunk_growth(img_ctx_t *ctx, const uint8_t *png, size_t size) {
    // Prepend a zero-length IDAT followed by 4084 invalid compressed bytes.
    // Together with the fixture's 13 bytes this crosses the first 4096-byte
    // allocation by one byte. The corrupt stream should only be reached once
    // the old 4096 and replacement 8192 bytes can coexist.
    enum { header = 33, extra = 4084, inserted = 12 + 12 + extra };
    uint8_t split[inserted + 70] = {0};
    if (size != 70)
        return 1;
    memcpy(split, png, header);
    memcpy(split + header + 4, "IDAT", 4);
    // An empty IDAT before the real stream is valid. Include its CRC.
    const uint8_t crc[] = {0x35, 0xaf, 0x06, 0x1e};
    memcpy(split + header + 8, crc, sizeof(crc));
    memcpy(split + header + 12, png + header, size - header);
    const size_t baseline = img_backing_reserved_bytes();
    img_buffer_t red = {0};
    img_result_t status = img_decode_stb(ctx, split, size + 12, &red);
    const int valid = status == IMG_SUCCESS && red.data && red.width == 1 && red.height == 1 &&
                      red.data[0] == 255 && red.data[1] == 0 && red.data[2] == 0;
    if (red.data)
        img_slab_free(ctx->local_pool, red.data);
    if (!valid || img_backing_reserved_bytes() != baseline)
        return 1;

    memset(split + header + 12, 0, sizeof(split) - header - 12);
    split[header + 12 + 2] = extra >> 8;
    split[header + 12 + 3] = extra & 255;
    memcpy(split + header + 12 + 4, "IDAT", 4);
    memcpy(split + header + inserted, png + header, size - header);

    const size_t before = img_backing_reserved_bytes();
    const size_t filler = SIZE_MAX - before - (4096 + 8192) + 1;
    if (!img_backing_reserve(filler))
        return 1;
    img_buffer_t output = {0};
    img_result_t rc = img_decode_stb(ctx, split, sizeof(split), &output);
    int failed =
        rc != IMG_ERR_NOMEM || output.data || img_backing_reserved_bytes() != before + filler;
    if (!img_backing_release(1))
        return 1;
    if (!failed) {
        rc = img_decode_stb(ctx, split, sizeof(split), &output);
        failed = rc != IMG_ERR_FORMAT || output.data ||
                 img_backing_reserved_bytes() != before + filler - 1;
    }
    if (output.data)
        img_slab_free(ctx->local_pool, output.data);
    if (!img_backing_release(filler - 1))
        return 1;
    return failed || img_backing_reserved_bytes() != before;
}

static int check_png_threshold(img_ctx_t *ctx, const uint8_t *png, size_t size, uint32_t side,
                               size_t needed);

static int test_png_inflate_growth(img_ctx_t *ctx) {
    // A 2x2 red Adam7 RGB PNG. Three pass rows need 15 bytes instead of
    // the initial 14. Inflation doubles to 28 while IDAT is still live.
    static const uint8_t png[] = {
        0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a, 0x00, 0x00, 0x00, 0x0d, 0x49, 0x48,
        0x44, 0x52, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x02, 0x08, 0x02, 0x00, 0x00,
        0x01, 0x8a, 0xd3, 0xaa, 0xe5, 0x00, 0x00, 0x00, 0x16, 0x49, 0x44, 0x41, 0x54, 0x08,
        0xd7, 0x05, 0xc1, 0x01, 0x01, 0x00, 0x00, 0x00, 0x82, 0x20, 0xfa, 0x3f, 0xda, 0x40,
        0x88, 0x05, 0x0e, 0x1d, 0xf8, 0x02, 0xff, 0xf4, 0xab, 0x56, 0xef, 0x00, 0x00, 0x00,
        0x00, 0x49, 0x45, 0x4e, 0x44, 0xae, 0x42, 0x60, 0x82};
    return check_png_threshold(ctx, png, sizeof(png), 2, 4096 + 14 + 28);
}

static int test_png_palette_conversion(void) {
    // For 80x80 indexed red the filtered rows, palette indices and RGB
    // coexist. The indices alone exceed the released 4096-byte IDAT.
    static const uint8_t png[] = {
        0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a, 0x00, 0x00, 0x00, 0x0d, 0x49, 0x48, 0x44,
        0x52, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x50, 0x08, 0x03, 0x00, 0x00, 0x00, 0xb9,
        0xcf, 0x02, 0x9f, 0x00, 0x00, 0x00, 0x03, 0x50, 0x4c, 0x54, 0x45, 0xff, 0x00, 0x00, 0x19,
        0xe2, 0x09, 0x37, 0x00, 0x00, 0x00, 0x1d, 0x49, 0x44, 0x41, 0x54, 0x58, 0xc3, 0xed, 0xc1,
        0x81, 0x00, 0x00, 0x00, 0x00, 0xc3, 0xa0, 0xf9, 0x53, 0xdf, 0xe0, 0x04, 0x55, 0x01, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xf0, 0x0c, 0x19, 0x50, 0x00, 0x01, 0x1f, 0x5a, 0x89, 0x8a, 0x00,
        0x00, 0x00, 0x00, 0x49, 0x45, 0x4e, 0x44, 0xae, 0x42, 0x60, 0x82};
    const size_t before = img_backing_reserved_bytes();
    img_ctx_t ctx = {.local_pool = img_slab_create(32768, 32768)};
    if (!ctx.local_pool)
        return 1;
    int failed = check_png_threshold(&ctx, png, sizeof(png), 80, 6480 + 6400 + 19200);
    img_slab_destroy(ctx.local_pool);
    return failed || img_backing_reserved_bytes() != before;
}

static int check_png_threshold(img_ctx_t *ctx, const uint8_t *png, size_t size, uint32_t side,
                               size_t needed) {
    const size_t before = img_backing_reserved_bytes();
    for (size_t room = needed - 1; room <= needed; ++room) {
        const size_t filler = SIZE_MAX - before - room;
        if (!img_backing_reserve(filler))
            return 1;
        img_buffer_t out = {0};
        img_result_t rc = img_decode_stb(ctx, png, size, &out);
        int failed = img_backing_reserved_bytes() != before + filler;
        if (room < needed) {
            failed |= rc != IMG_ERR_NOMEM || out.data != NULL;
        } else {
            failed |= rc != IMG_SUCCESS || !out.data || out.width != side || out.height != side ||
                      out.stride != 3 * side || out.owner_pool != ctx->local_pool;
            if (!failed)
                for (size_t i = 0; i < 3 * side * side; ++i)
                    failed |= out.data[i] != (i % 3 == 0 ? 255 : 0);
        }
        if (out.data)
            img_slab_free(ctx->local_pool, out.data);
        if (!img_backing_release(filler) || img_backing_reserved_bytes() != before || failed)
            return 1;
    }
    return 0;
}

static int test_stb_decode_reservations(uint8_t *png, size_t size) {
    img_slab_pool_t *pool = img_slab_create(64, 64);
    if (!pool)
        return 1;
    const size_t baseline = img_backing_reserved_bytes();
    img_ctx_t ctx = {.local_pool = pool};
    img_buffer_t output = {0};
    int failed = 1;

    // The header still passes preflight, but the compressed stream is invalid.
    // An exhausted pool must stop before attempting to decompress it.
    uint8_t *block = img_slab_alloc(pool);
    if (!block)
        goto done;
    const uint8_t saved = png[41];
    png[41] = 0;
    img_result_t status = img_decode_stb(&ctx, png, size, &output);
    img_slab_free(pool, block);
    if (status != IMG_ERR_NOMEM || output.data || img_backing_reserved_bytes() != baseline) {
        fprintf(stderr, "exhausted destination did not stop before pixel decode\n");
        goto done;
    }
    status = img_decode_stb(&ctx, png, size, &output);
    png[41] = saved;
    if (status != IMG_ERR_FORMAT || output.data || img_backing_reserved_bytes() != baseline) {
        fprintf(stderr, "invalid stream did not release the destination and RGB charge\n");
        goto done;
    }

    if (test_png_inflate_growth(&ctx) || test_png_palette_conversion()) {
        fprintf(stderr, "PNG inflation, palette overlap or recovery mismatch\n");
        goto done;
    }
    if (test_png_chunk_growth(&ctx, png, size)) {
        fprintf(stderr, "PNG IDAT growth or rollback mismatch\n");
        goto done;
    }

    // The 1x1 RGBA source needs a 4096-byte IDAT allocation, five bytes
    // for the filtered row and three for the requested RGB result.
    const size_t workspace = 4096 + 5 + 3;
    const size_t filler = SIZE_MAX - baseline - workspace + 1;
    if (!img_backing_reserve(filler))
        goto done;
    status = img_decode_stb(&ctx, png, size, &output);
    if (status != IMG_ERR_NOMEM || output.data ||
        img_backing_reserved_bytes() != filler + baseline) {
        fprintf(stderr, "PNG workspace overflow was not rejected atomically\n");
        img_backing_release(filler);
        goto done;
    }
    if (!img_backing_release(1))
        goto done;
    status = img_decode_stb(&ctx, png, size, &output);
    if (!img_backing_release(filler - 1))
        goto done;
    if (status != IMG_SUCCESS || output.data != block || output.owner_pool != pool ||
        output.width != 1 || output.height != 1 || output.channels != 3 || output.stride != 3 ||
        output.data[0] != 255 || output.data[1] != 0 || output.data[2] != 0 ||
        img_backing_reserved_bytes() != baseline) {
        fprintf(stderr, "exact-fit RGB decode or destination recovery failed\n");
        goto done;
    }
    failed = 0;
done:
    if (output.data)
        img_slab_free(pool, output.data);
    img_slab_destroy(pool);
    return failed || img_backing_reserved_bytes() != 0;
}

// Run first in a fresh process so the lifetime high-water mark measures this
// decode. Four full-resolution JPEG components keep their planes, coefficients
// and conversion rows live while stb allocates the final RGB output.
static int test_cmyk_workspace(void) {
    enum { side = 32, pixels = side * side, rgb = 3 * pixels };
    uint8_t source[4 * pixels], reference[rgb];
    for (size_t i = 0; i < sizeof(source); ++i)
        source[i] = (uint8_t)(i * 13u);
    img_ctx_t ctx = {.local_pool = img_slab_create(rgb, rgb)};
    tjhandle encoder = tjInitCompress();
    unsigned char *jpeg = NULL;
    unsigned long length = 0;
    img_buffer_t out = {0};
    int failed = 1;
    size_t held = 0;
    const size_t base = img_backing_reserved_bytes();
    if (!encoder || !ctx.local_pool ||
        tjCompress2(encoder, source, side, 0, side, TJPF_CMYK, &jpeg, &length, TJSAMP_444, 90,
                    TJFLAG_PROGRESSIVE) != 0)
        goto done;
    if (img_decode_to_buffer(&ctx, jpeg, length, &out) != IMG_SUCCESS || !out.data ||
        out.width != side || out.height != side || out.channels != 3 || out.stride != 3 * side ||
        img_backing_reserved_bytes() != base)
        goto done;
    memcpy(reference, out.data, rgb);
    img_slab_free(ctx.local_pool, out.data);
    out = (img_buffer_t){0};
    const size_t peak = img_backing_peak_bytes();
    if (peak < base + rgb + 4 * (pixels + 2 * pixels + side) || peak == SIZE_MAX)
        goto done;
    const size_t filler = SIZE_MAX - peak + 1;
    if (!img_backing_reserve(filler))
        goto done;
    held = filler;
    if (img_decode_to_buffer(&ctx, jpeg, length, &out) != IMG_ERR_NOMEM || out.data ||
        img_backing_reserved_bytes() != base + held || !img_backing_release(1))
        goto done;
    --held;
    if (img_decode_to_buffer(&ctx, jpeg, length, &out) != IMG_SUCCESS || !out.data ||
        memcmp(reference, out.data, rgb) || img_backing_reserved_bytes() != base + held ||
        img_backing_peak_bytes() != SIZE_MAX)
        goto done;
    img_slab_free(ctx.local_pool, out.data);
    out = (img_buffer_t){0};
    if (!img_backing_reserve(peak - base))
        goto done;
    held += peak - base;
    // The JPEG header is inspected before the slab borrow and RGB plan.
    if (img_decode_to_buffer(&ctx, jpeg, length, &out) != IMG_ERR_NOMEM || out.data ||
        img_backing_reserved_bytes() != SIZE_MAX)
        goto done;
    failed = 0;
done:
    if (out.data)
        img_slab_free(ctx.local_pool, out.data);
    if (held && !img_backing_release(held))
        failed = 1;
    img_slab_destroy(ctx.local_pool);
    tjFree(jpeg);
    if (encoder)
        tjDestroy(encoder);
    if (failed)
        fprintf(stderr, "progressive CMYK workspace or recovery mismatch\n");
    return failed || img_backing_reserved_bytes() != 0;
}

static int test_stb_decode_preflight(void) {
    /* The fixture is a valid 1x1 PNG. Change only its IHDR dimensions: stb's
     * info pass reads these dimensions before attempting to decode the pixels.
     * A 100x100 RGB result cannot fit the deliberately tiny 256-byte slab. */
    uint8_t png[] = {
        0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a, 0x00, 0x00, 0x00, 0x0d, 0x49, 0x48,
        0x44, 0x52, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x08, 0x06, 0x00, 0x00,
        0x00, 0x1f, 0x15, 0xc4, 0x89, 0x00, 0x00, 0x00, 0x0d, 0x49, 0x44, 0x41, 0x54, 0x08,
        0xd7, 0x63, 0xf8, 0xcf, 0xc0, 0xf0, 0x1f, 0x00, 0x05, 0x00, 0x01, 0xff, 0x89, 0x99,
        0x3d, 0x1d, 0x00, 0x00, 0x00, 0x00, 0x49, 0x45, 0x4e, 0x44, 0xae, 0x42, 0x60, 0x82,
    };
    png[19] = 100;
    png[23] = 100;

    img_slab_pool_t *pool = img_slab_create(1024, 256);
    if (!pool) {
        fprintf(stderr, "could not create tiny slab for decoder preflight test\n");
        return 1;
    }
    img_ctx_t ctx = {.local_pool = pool};
    img_buffer_t output = {0};
    const img_result_t actual = img_decode_stb(&ctx, png, sizeof(png), &output);
    img_slab_destroy(pool);

    if (actual != IMG_ERR_NOMEM || output.data != NULL) {
        fprintf(stderr, "STB decoder did not reject oversized output before decode\n");
        return 1;
    }
    png[19] = 1;
    png[23] = 1;
    return test_stb_decode_reservations(png, sizeof(png));
}

static int test_stb_rejects_truncated_png_chunk(void) {
    /* Valid PNG signature and IHDR followed by a declared 2 GiB IDAT with no
     * payload. The decoder must reject it before stb_image reserves IDAT data. */
    const uint8_t hostile_png[] = {
        0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a, 0x00, 0x00, 0x00, 0x0d, 0x49, 0x48, 0x44,
        0x52, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x08, 0x02, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x49, 0x44, 0x41, 0x54, 0x00, 0x00, 0x00, 0x00,
    };
    img_slab_pool_t *pool = img_slab_create(1024, 256);
    if (!pool) {
        fprintf(stderr, "could not create tiny slab for PNG chunk test\n");
        return 1;
    }
    img_ctx_t ctx = {.local_pool = pool};
    img_buffer_t output = {0};
    const img_result_t actual = img_decode_stb(&ctx, hostile_png, sizeof(hostile_png), &output);
    img_slab_destroy(pool);

    if (actual != IMG_ERR_FORMAT || output.data != NULL) {
        fprintf(stderr, "STB decoder accepted a truncated PNG chunk\n");
        return 1;
    }
    return 0;
}

static int test_slab_lifecycle(void) {
    if (img_slab_create(0, 64) != NULL || img_slab_create(64, 0) != NULL ||
        img_slab_create(64, 128) != NULL || img_slab_create(SIZE_MAX, 64) != NULL) {
        fprintf(stderr, "slab rejected invalid geometry incorrectly\n");
        return 1;
    }

    img_slab_pool_t *pool = img_slab_create(1024, 256);
    if (!pool || img_slab_block_size(pool) != 256) {
        fprintf(stderr, "slab creation failed\n");
        img_slab_destroy(pool);
        return 1;
    }

    uint8_t *blocks[4] = {0};
    for (size_t index = 0; index < 4; index++) {
        blocks[index] = img_slab_alloc(pool);
        if (!blocks[index]) {
            fprintf(stderr, "slab exhausted too early\n");
            img_slab_destroy(pool);
            return 1;
        }
    }
    if (img_slab_alloc(pool) != NULL) {
        fprintf(stderr, "slab exceeded configured capacity\n");
        img_slab_destroy(pool);
        return 1;
    }
    for (size_t index = 0; index < 4; index++)
        img_slab_free(pool, blocks[index]);
    uint8_t foreign_block[256] = {0};
    img_slab_free(pool, foreign_block);
    img_slab_free(pool, blocks[0]);
    img_slab_free(pool, blocks[0] + 1);
    for (size_t index = 0; index < 4; index++) {
        if (!img_slab_alloc(pool)) {
            fprintf(stderr, "slab did not recycle a released block\n");
            img_slab_destroy(pool);
            return 1;
        }
    }
    img_slab_destroy(pool);
    return 0;
}

static int test_arena_boundaries(void) {
    if (img_arena_create(0) != NULL || img_arena_create(SIZE_MAX) != NULL) {
        fprintf(stderr, "arena accepted invalid size\n");
        return 1;
    }

    img_arena_t *arena = img_arena_create(128);
    if (!arena || !img_arena_alloc(arena, 64) || img_arena_alloc(arena, SIZE_MAX) ||
        img_arena_alloc_aligned(arena, 1, 3) || img_arena_alloc_aligned(arena, 65, 256) ||
        img_arena_alloc_aligned(arena, SIZE_MAX, 64)) {
        fprintf(stderr, "arena boundary validation failed\n");
        img_arena_destroy(arena);
        return 1;
    }
    img_arena_destroy(arena);
    return 0;
}

static int test_scheduler_overflow_queue(void) {
    img_scheduler_t scheduler = {0};
    img_task_t tasks[1024] = {0};

    if (img_scheduler_init(&scheduler, 1) != 0) {
        fprintf(stderr, "scheduler initialization failed\n");
        return 1;
    }

    int failures = 0;
    for (size_t index = 0; index < 1024; index++) {
        if (img_scheduler_submit(&scheduler, &tasks[index]) != 0) {
            fprintf(stderr, "scheduler rejected task %zu\n", index);
            failures = 1;
            break;
        }
    }
    if (!failures && img_mpmc_pop(&scheduler.global_queue) != &tasks[1023]) {
        fprintf(stderr, "scheduler did not route overflow task to global queue\n");
        failures = 1;
    }

    img_scheduler_destroy(&scheduler);
    return failures;
}

// Run last, before this process has used the API context key. pthread_once
// remembers the failed initialization even after we return all test keys.
static int test_caller_key_exhaustion(void) {
    const long limit = sysconf(_SC_THREAD_KEYS_MAX);
    if (limit <= 0 || (size_t)limit >= SIZE_MAX / sizeof(pthread_key_t))
        return 1;

    const size_t capacity = (size_t)limit + 1;
    pthread_key_t *keys = calloc(capacity, sizeof(*keys));
    if (!keys)
        return 1;

    img_engine_t engine = {.global_pool = img_slab_create(256, 64)};
    if (!engine.global_pool) {
        free(keys);
        return 1;
    }

    const size_t baseline = img_backing_reserved_bytes();
    size_t used = 0;
    int rc = 0;
    while (used < capacity && (rc = pthread_key_create(&keys[used], NULL)) == 0)
        used++;

    int failed = rc != EAGAIN;
    if (!failed) {
        img_ctx_t ctx = {0};
        img_api_make_ctx(&engine, &ctx);
        failed = ctx.local_pool != engine.global_pool || ctx.scratch_arena != NULL ||
                 img_backing_reserved_bytes() != baseline;
        img_api_release_thread_ctx();
    }

    while (used)
        failed |= pthread_key_delete(keys[--used]) != 0;
    free(keys);
    // The failed once callback must not be treated as a valid key on reuse.
    img_ctx_t retry = {0};
    img_api_make_ctx(&engine, &retry);
    failed |= retry.local_pool != engine.global_pool || retry.scratch_arena != NULL ||
              img_backing_reserved_bytes() != baseline;
    img_api_release_thread_ctx();
    img_slab_destroy(engine.global_pool);
    if (failed || img_backing_reserved_bytes() != 0) {
        fprintf(stderr, "caller fallback failed after thread key exhaustion (rc=%d)\n", rc);
        return 1;
    }
    return 0;
}

int main(void) {
    int failures = test_cmyk_workspace();
    failures += test_decoder_thread_exit() + test_input_validation() + test_stb_decode_preflight() +
                test_stb_rejects_truncated_png_chunk() + test_slab_lifecycle() +
                test_arena_boundaries() + test_scheduler_overflow_queue();
    failures += test_caller_key_exhaustion();
    if (failures != 0)
        return 1;
    printf("[safety] input and slab boundary tests passed\n");
    return 0;
}
