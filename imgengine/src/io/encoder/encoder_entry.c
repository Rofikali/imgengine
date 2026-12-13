// ./src/io/encoder/encoder_entry.c

#include "io/encoder/encoder_entry.h"
#include <pthread.h>
#include <turbojpeg.h>
#include <stdlib.h>
#include <limits.h>

#include "core/buffer.h"
#include "memory/reservation_internal.h"

static pthread_key_t g_tj_encoder_key;
static pthread_once_t g_tj_encoder_key_once = PTHREAD_ONCE_INIT;
static int g_tj_encoder_key_status;

static void img_destroy_thread_encoder(void *handle) {
    if (handle)
        tjDestroy((tjhandle)handle);
}

static void img_create_thread_encoder_key(void) {
    g_tj_encoder_key_status = pthread_key_create(&g_tj_encoder_key, img_destroy_thread_encoder);
}

static tjhandle img_get_thread_encoder(void) {
    if (pthread_once(&g_tj_encoder_key_once, img_create_thread_encoder_key) != 0 ||
        g_tj_encoder_key_status != 0)
        return NULL;

    tjhandle encoder = pthread_getspecific(g_tj_encoder_key);
    if (!encoder) {
        encoder = tjInitCompress();
        if (!encoder)
            return NULL;
        if (pthread_setspecific(g_tj_encoder_key, encoder) != 0) {
            tjDestroy(encoder);
            return NULL;
        }
    }

    return encoder;
}

void img_encoder_release_thread(void) {
    if (pthread_once(&g_tj_encoder_key_once, img_create_thread_encoder_key) != 0 ||
        g_tj_encoder_key_status != 0)
        return;

    tjhandle encoder = pthread_getspecific(g_tj_encoder_key);
    if (!encoder)
        return;

    // Leave the cached handle valid if the key cannot be cleared.
    if (pthread_setspecific(g_tj_encoder_key, NULL) == 0)
        tjDestroy(encoder);
}

int img_encode_from_buffer_ex(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **out_data,
                              size_t *out_size, int quality, int subsamp) {
    if (!ctx || !buf || !out_data || !out_size)
        return -1;

    tjhandle tj = img_get_thread_encoder();
    if (!tj)
        return -1;

    unsigned char *jpegBuf = NULL;
    unsigned long jpegSize = 0;

    if (tjCompress2(tj, buf->data, buf->width, buf->stride, buf->height, TJPF_RGB, &jpegBuf,
                    &jpegSize, subsamp, quality, TJFLAG_FASTDCT) != 0) {
        return -1;
    }

    // 🔥 TRANSFER OWNERSHIP TO CALLER
    *out_data = jpegBuf;
    *out_size = jpegSize;

    return 0;
}

int img_encode_from_buffer(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **out_data,
                           size_t *out_size) {
    return img_encode_from_buffer_ex(ctx, buf, out_data, out_size, 85, TJSAMP_444);
}

img_result_t img_encode_from_buffer_bounded(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **out_data,
                                            size_t *out_size, size_t max_output_bytes) {
    if (!out_data || !out_size)
        return IMG_ERR_SECURITY;
    *out_data = NULL;
    *out_size = 0;
    if (!ctx || !buf || !buf->data || !buf->width || !buf->height || buf->width > INT_MAX ||
        buf->height > INT_MAX || buf->stride > INT_MAX || !max_output_bytes ||
        max_output_bytes > INT_MAX)
        return IMG_ERR_SECURITY;
    const unsigned long bound = tjBufSize((int)buf->width, (int)buf->height, TJSAMP_444);
    if (!bound || bound > max_output_bytes || bound > INT_MAX)
        return IMG_ERR_SECURITY;
    // Keep the full preflight charge while the encoder owns the destination.
    if (!img_backing_reserve((size_t)bound))
        return IMG_ERR_NOMEM;

    img_result_t status = IMG_ERR_NOMEM;
    unsigned char *jpeg = malloc((size_t)bound);
    if (!jpeg)
        goto done;
    tjhandle tj = img_get_thread_encoder();
    if (!tj)
        goto done;

    status = IMG_ERR_IO;
    unsigned long actual = bound;
    if (tjCompress2(tj, buf->data, buf->width, buf->stride, buf->height, TJPF_RGB, &jpeg, &actual,
                    TJSAMP_444, 85, TJFLAG_FASTDCT | TJFLAG_NOREALLOC) != 0 ||
        !actual || actual > bound)
        goto done;

    // Compression is complete. A failed shrink leaves the original JPEG valid.
    if (actual < bound) {
        unsigned char *compact = realloc(jpeg, (size_t)actual);
        if (compact)
            jpeg = compact;
    }
    *out_data = jpeg;
    *out_size = (size_t)actual;
    status = IMG_SUCCESS;

done:
    if (status != IMG_SUCCESS)
        free(jpeg);
    // Caller-owned bytes outlive this operation and are released via free().
    img_backing_release((size_t)bound);
    return status;
}
