// Compare the private handoff with the same workload compiled against #203.
#define _POSIX_C_SOURCE 200809L
#include "api/output_internal.h"
#include "core/buffer.h"
#include "core/context_internal.h"
#include "io/encoder/encoder_entry.h"
#include "memory/reservation_internal.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum { SIDE = 32, LOOPS = 10000 };

static long long cpu_ns(void) {
    struct timespec now;
    if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &now))
        abort();
    return now.tv_sec * 1000000000LL + now.tv_nsec;
}

static size_t round_trip(img_ctx_t *ctx, img_buffer_t *frame) {
    uint8_t *jpeg = NULL;
    size_t bytes = 0;
#ifdef BENCH_BEFORE_HANDOFF
    if (img_encode_from_buffer(ctx, frame, &jpeg, &bytes) || !img_public_output_track(jpeg, bytes))
        abort();
#else
    size_t capacity = 0;
    if (img_encode_from_buffer_retained(ctx, frame, &jpeg, &bytes, 0, &capacity) != IMG_SUCCESS ||
        capacity < bytes || !img_public_output_track(jpeg, bytes, capacity))
        abort();
#endif
    img_public_output_release(jpeg);
    return bytes;
}

int main(void) {
    img_ctx_t ctx = {0};
    uint8_t pixels[SIDE * SIDE * 3];
    for (size_t i = 0; i < sizeof(pixels); ++i)
        pixels[i] = (uint8_t)(i * 37u);
    img_buffer_t frame = {
        .data = pixels, .width = SIDE, .height = SIDE, .channels = 3, .stride = SIDE * 3};
    const size_t bytes = round_trip(&ctx, &frame);
    const long long start = cpu_ns();
    for (int i = 0; i < LOOPS; ++i)
        if (round_trip(&ctx, &frame) != bytes)
            abort();
    const long long elapsed = cpu_ns() - start;
    img_encoder_release_thread();
    printf("jpeg=%zu peak=%zu outstanding=%zu ns_per_op=%.1f\n", bytes, img_backing_peak_bytes(),
           img_backing_reserved_bytes(), (double)elapsed / LOOPS);
    return img_backing_reserved_bytes() != 0;
}
