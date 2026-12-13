// Linux/glibc diagnostic for the checked-in CC0 camera fixture only.
#define _POSIX_C_SOURCE 200809L
#include <limits.h>
#include <malloc.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <turbojpeg.h>

#include "core/buffer.h"
#include "core/context_internal.h"
#include "io/encoder/encoder_entry.h"

enum { WIDTH = 2048, HEIGHT = 1365, OUTPUTS = 4 };

static int load_camera(uint8_t *pixels) {
    static unsigned char input[690175];
    FILE *file = fopen("tests/fixtures/cc0_camera_landscape.jpg", "rb");
    if (!file)
        return 1;
    int failed =
        fread(input, 1, sizeof(input), file) != sizeof(input) || fgetc(file) != EOF || ferror(file);
    fclose(file);
    if (failed)
        return 1;

    tjhandle decoder = tjInitDecompress();
    if (!decoder)
        return 1;
    int width, height, subsamp, colorspace;
    failed = tjDecompressHeader3(decoder, input, sizeof(input), &width, &height, &subsamp,
                                 &colorspace) != 0 ||
             width != WIDTH || height != HEIGHT ||
             tjDecompress2(decoder, input, sizeof(input), pixels, WIDTH, WIDTH * 3, HEIGHT,
                           TJPF_RGB, TJFLAG_FASTDCT | TJFLAG_FASTUPSAMPLE) != 0;
    tjDestroy(decoder);
    return failed;
}

static double elapsed_ms(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;
}

int main(int argc, char **argv) {
    const int ordinary = argc == 2 && strcmp(argv[1], "--ordinary") == 0;
    if (argc != 1 && !ordinary)
        return 2;
    img_ctx_t ctx = {0};
    img_buffer_t frame = {.width = WIDTH, .height = HEIGHT, .channels = 3, .stride = WIDTH * 3};
    uint8_t *reference = NULL;
    uint8_t *outputs[OUTPUTS] = {0};
    size_t lengths[OUTPUTS] = {0};
    size_t reference_size = 0, retained = 0;
    const unsigned long bound = tjBufSize(WIDTH, HEIGHT, TJSAMP_444);
    struct timespec start, end, cpu_start, cpu_end;
    int result = 1;

    frame.data = malloc((size_t)frame.stride * HEIGHT);
    if (!frame.data || load_camera(frame.data) || !bound || bound > INT_MAX)
        goto done;
    // Use the codec's own growing destination as the independent byte oracle.
    tjhandle codec = tjInitCompress();
    if (!codec)
        goto done;
    unsigned long direct_size = 0;
    int rc = tjCompress2(codec, frame.data, WIDTH, WIDTH * 3, HEIGHT, TJPF_RGB, &reference,
                         &direct_size, TJSAMP_444, 85, TJFLAG_FASTDCT);
    tjDestroy(codec);
    if (rc != 0 || !reference || !direct_size || direct_size > bound)
        goto done;
    reference_size = direct_size;
    if (img_encode_from_buffer(&ctx, &frame, &outputs[0], &lengths[0]) ||
        lengths[0] != reference_size || memcmp(outputs[0], reference, reference_size))
        goto done;
    free(outputs[0]);
    outputs[0] = NULL;
    if (clock_gettime(CLOCK_MONOTONIC, &start) ||
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &cpu_start))
        goto done;
    for (int i = 0; i < OUTPUTS; i++) {
        if (ordinary ? img_encode_from_buffer(&ctx, &frame, &outputs[i], &lengths[i]) != 0
                     : img_encode_from_buffer_bounded(&ctx, &frame, &outputs[i], &lengths[i],
                                                      bound) != IMG_SUCCESS)
            goto done;
    }
    if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &cpu_end) || clock_gettime(CLOCK_MONOTONIC, &end))
        goto done;
    for (int i = 0; i < OUTPUTS; i++) {
        if (!outputs[i] || lengths[i] != reference_size ||
            memcmp(outputs[i], reference, lengths[i]))
            goto done;
        // Observe usable storage only. Never access bytes beyond the JPEG length.
        size_t usable = malloc_usable_size(outputs[i]);
        if (usable < lengths[i] || usable > SIZE_MAX - retained)
            goto done;
        retained += usable;
    }
    printf("{\"outputs\":%d,\"bound_each\":%lu,\"jpeg_bytes\":%zu,\"usable_bytes\":%zu,"
           "\"wall_ms\":%.3f,\"cpu_ms\":%.3f}\n",
           OUTPUTS, bound, reference_size * OUTPUTS, retained, elapsed_ms(start, end),
           elapsed_ms(cpu_start, cpu_end));
    result = 0;
done:
    for (int i = 0; i < OUTPUTS; i++)
        free(outputs[i]);
    tjFree(reference);
    free(frame.data);
    img_encoder_release_thread();
    if (result)
        fprintf(stderr,
                "JPEG destination benchmark failed to load, encode or verify the fixture\n");
    return result;
}
