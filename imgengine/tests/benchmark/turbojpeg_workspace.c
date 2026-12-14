// Ubuntu diagnostic only. Link the static TurboJPEG archive with GNU ld
// wrappers. Never link these hooks into the library or accept external data.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <turbojpeg.h>

enum { MAX_SIDE = 2048, MAX_LIVE = 1024 };
static uint8_t rgb[3 * MAX_SIDE * MAX_SIDE];
static uint8_t reference[sizeof(rgb)];
static uint8_t jpeg[6 * MAX_SIDE * MAX_SIDE + 2048];
static struct {
    void *pointer;
    size_t bytes;
} live[MAX_LIVE];
static size_t count, current, peak, peak_count;
static enum { NORMAL, REJECT_ONCE, REJECT_ALL } fault;
static size_t rejected;

static int refuse(void) {
    if (fault == NORMAL)
        return 0;
    if (fault == REJECT_ONCE)
        fault = NORMAL;
    ++rejected;
    return 1;
}

static void check(int ok, int line) {
    if (!ok) {
        fprintf(stderr, "TurboJPEG workspace invariant failed at line %d\n", line);
        exit(EXIT_FAILURE);
    }
}
#define REQUIRE(ok) check((ok), __LINE__)

void *__real_malloc(size_t bytes);
void *__real_calloc(size_t n, size_t bytes);
void __real_free(void *ptr);

static void *track(void *ptr, size_t bytes) {
    if (!ptr)
        return NULL;
    REQUIRE(count < MAX_LIVE && bytes <= SIZE_MAX - current);
    live[count].pointer = ptr;
    live[count++].bytes = bytes;
    current += bytes;
    if (current > peak)
        peak = current;
    if (count > peak_count)
        peak_count = count;
    return ptr;
}

void *__wrap_malloc(size_t bytes) {
    if (refuse())
        return NULL;
    return track(__real_malloc(bytes), bytes);
}

void *__wrap_calloc(size_t n, size_t bytes) {
    if (refuse())
        return NULL;
    REQUIRE(!n || bytes <= SIZE_MAX / n);
    return track(__real_calloc(n, bytes), n * bytes);
}

void __wrap_free(void *ptr) {
    if (!ptr)
        return;
    size_t index = count;
    while (index && live[index - 1].pointer != ptr)
        --index;
    REQUIRE(index && current >= live[index - 1].bytes);
    current -= live[index - 1].bytes;
    live[index - 1] = live[--count];
    live[count].pointer = NULL;
    __real_free(ptr);
}

static void destroy(tjhandle handle) {
    REQUIRE(tjDestroy(handle) == 0);
    REQUIRE(!count && !current && fault == NORMAL);
}

static int compress(tjhandle handle, int width, int height, int sampling, int flags,
                    unsigned long *length) {
    unsigned char *destination = jpeg;
    *length = tjBufSize(width, height, sampling);
    REQUIRE(*length && *length <= sizeof(jpeg));
    const int rc = tjCompress2(handle, rgb, width, width * 3, height, TJPF_RGB, &destination,
                               length, sampling, 85, TJFLAG_FASTDCT | TJFLAG_NOREALLOC | flags);
    REQUIRE(destination == jpeg);
    return rc;
}

static void header(tjhandle handle, unsigned long length, int width, int height, int sampling) {
    int w, h, subsamp, colorspace;
    REQUIRE(!tjDecompressHeader3(handle, jpeg, length, &w, &h, &subsamp, &colorspace));
    REQUIRE(w == width && h == height && subsamp == sampling);
    REQUIRE(colorspace == (sampling == TJSAMP_GRAY ? TJCS_GRAY : TJCS_YCbCr));
}

static int decode(tjhandle handle, unsigned long length, int width, int height) {
    return tjDecompress2(handle, jpeg, length, rgb, width, width * 3, height, TJPF_RGB,
                         TJFLAG_FASTDCT | TJFLAG_FASTUPSAMPLE);
}

static void sample(int width, int height, int sampling, int flags, int faults) {
    const size_t rgb_size = 3u * (size_t)width * height;
    for (size_t i = 0; i < rgb_size; ++i)
        rgb[i] = (uint8_t)((i * 37u) ^ (i >> 7));
    peak = peak_count = 0;
    tjhandle encoder = tjInitCompress();
    REQUIRE(encoder && current);
    const size_t encoder_init = current;
    unsigned long length = 0;
    unsigned long recovered = 0;
    if (faults) {
        fault = REJECT_ALL;
        REQUIRE(compress(encoder, width, height, sampling, flags, &length) != 0);
        fault = NORMAL;
        REQUIRE(rejected);
        rejected = 0;
        // The engine caches this handle. Retry on the same instance.
        REQUIRE(!compress(encoder, width, height, sampling, flags, &length));
        REQUIRE(length && length <= sizeof(reference));
        recovered = length;
        memcpy(reference, jpeg, recovered);
        destroy(encoder);
        peak_count = 0;
        encoder = tjInitCompress();
        REQUIRE(encoder && current == encoder_init);
    }
    peak = current;
    REQUIRE(!compress(encoder, width, height, sampling, flags, &length));
    const size_t encoder_peak = peak, encoder_held = current;
    const unsigned long first_length = length;
    REQUIRE(length && length <= sizeof(reference));
    if (faults)
        REQUIRE(recovered == length && !memcmp(reference, jpeg, length));
    memcpy(reference, jpeg, length);
    peak = current;
    REQUIRE(!compress(encoder, width, height, sampling, flags, &length));
    REQUIRE(length == first_length && !memcmp(reference, jpeg, length) && current == encoder_held);
    const size_t encoder_repeat = peak;
    destroy(encoder);

    peak = 0;
    tjhandle decoder = tjInitDecompress();
    REQUIRE(decoder && current);
    const size_t decoder_init = current;
    header(decoder, length, width, height, sampling);
    const size_t header_peak = peak;
    peak = current;
    REQUIRE(!decode(decoder, length, width, height));
    const size_t decoder_peak = peak, decoder_held = current;
    memcpy(reference, rgb, rgb_size);
    memset(rgb, 0, rgb_size);
    peak = current;
    header(decoder, length, width, height, sampling);
    REQUIRE(!decode(decoder, length, width, height));
    REQUIRE(current == decoder_held && !memcmp(rgb, reference, rgb_size));
    const size_t decoder_repeat = peak;
    const size_t slots = peak_count;
    if (faults) {
        // A codec pool may retry a smaller request. Any successful decode
        // after a transient failure still has to match the clean reference.
        header(decoder, length, width, height, sampling);
        memset(rgb, 0, rgb_size);
        fault = REJECT_ONCE;
        int status = decode(decoder, length, width, height);
        REQUIRE(rejected == 1 && (status || !memcmp(rgb, reference, rgb_size)));
        rejected = 0;
        header(decoder, length, width, height, sampling);
        fault = REJECT_ALL;
        REQUIRE(decode(decoder, length, width, height) != 0);
        fault = NORMAL;
        REQUIRE(rejected);
        rejected = 0;
        header(decoder, length, width, height, sampling);
        memset(rgb, 0, rgb_size);
        REQUIRE(!decode(decoder, length, width, height));
        REQUIRE(!memcmp(rgb, reference, rgb_size) && current == decoder_held);
    }
    destroy(decoder);
    printf("%d,%d,%d,%d,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu\n", width, height,
           sampling == TJSAMP_444   ? 444
           : sampling == TJSAMP_420 ? 420
                                    : 400,
           !!flags, encoder_init, encoder_peak, encoder_repeat, encoder_held, decoder_init,
           header_peak, decoder_peak, decoder_repeat, decoder_held, slots);
}

int main(int argc, char **argv) {
    const int faults = argc == 2 && strcmp(argv[1], "--faults") == 0;
    if (argc != 1 && !faults) {
        fputs("Usage: turbojpeg_workspace [--faults]\n", stderr);
        return 2;
    }
    if (faults) {
        fault = REJECT_ONCE;
        REQUIRE(!tjInitCompress() && !count && !current && rejected == 1);
        fault = REJECT_ONCE;
        REQUIRE(!tjInitDecompress() && !count && !current && rejected == 2);
        rejected = 0;
    }
    const int geometry[][2] = {{1, 1},      {127, 95},   {512, 512},
                               {2048, 512}, {512, 2048}, {2048, 2048}};
    const int sampling[] = {TJSAMP_444, TJSAMP_420, TJSAMP_GRAY};
    puts("width,height,sampling,progressive,enc_init,enc_peak,enc_repeat,enc_held,"
         "dec_init,header_peak,dec_peak,dec_repeat,dec_held,peak_slots");
    for (size_t i = 0; i < sizeof(geometry) / sizeof(geometry[0]); ++i)
        for (size_t j = 0; j < sizeof(sampling) / sizeof(sampling[0]); ++j) {
            sample(geometry[i][0], geometry[i][1], sampling[j], 0, faults);
            sample(geometry[i][0], geometry[i][1], sampling[j], TJFLAG_PROGRESSIVE, faults);
        }
    return fflush(stdout) == 0 && !ferror(stdout) ? 0 : 1;
}
