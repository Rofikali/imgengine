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

static img_result_t img_encode_destination(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **out_data,
                                           size_t *out_size, int quality, int subsamp,
                                           size_t max_output_bytes, size_t *retained) {
    if (!out_data || !out_size)
        return IMG_ERR_SECURITY;
    *out_data = NULL;
    *out_size = 0;
    if (!ctx || !buf || !buf->data || !buf->width || !buf->height || buf->channels != 3 ||
        buf->width > INT_MAX / 3 || buf->height > INT_MAX || buf->stride > INT_MAX ||
        (buf->stride && buf->stride < buf->width * 3u) || !max_output_bytes || quality < 1 ||
        quality > 100 || subsamp < 0 || subsamp >= TJ_NUMSAMP)
        return IMG_ERR_SECURITY;
    const unsigned long bound = tjBufSize((int)buf->width, (int)buf->height, subsamp);
    if (!bound || bound == ULONG_MAX || bound > max_output_bytes)
        return IMG_ERR_SECURITY;
    // Keep the full preflight charge while the encoder owns the destination.
    if (!img_backing_reserve((size_t)bound))
        return IMG_ERR_NOMEM;

    size_t capacity = (size_t)bound;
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
                    subsamp, quality, TJFLAG_FASTDCT | TJFLAG_NOREALLOC) != 0 ||
        !actual || actual > bound)
        goto done;

    // realloc may move the JPEG. If either step fails, keep the original
    // allocation and its full reservation.
    if (actual < bound && img_backing_reserve((size_t)actual)) {
        unsigned char *compact = realloc(jpeg, (size_t)actual);
        if (compact) {
            jpeg = compact;
            img_backing_release(capacity);
            capacity = (size_t)actual;
        } else {
            img_backing_release((size_t)actual);
        }
    }
    *out_data = jpeg;
    *out_size = (size_t)actual;
    status = IMG_SUCCESS;

done:
    if (status != IMG_SUCCESS)
        free(jpeg);
    if (status == IMG_SUCCESS && retained)
        *retained = capacity;
    else
        img_backing_release(capacity);
    return status;
}

img_result_t img_encode_from_buffer_retained(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **data,
                                             size_t *bytes, size_t limit, size_t *capacity) {
    if (!capacity)
        return IMG_ERR_SECURITY;
    *capacity = 0;
    const size_t maximum = limit == 0 ? SIZE_MAX : (limit <= INT_MAX ? limit : 0);
    img_result_t status =
        img_encode_destination(ctx, buf, data, bytes, 85, TJSAMP_444, maximum, capacity);
    // Preserve the ordinary encoder's historical failure mapping through the vtable.
    return !limit && status != IMG_SUCCESS ? (img_result_t)-1 : status;
}

int img_encode_from_buffer_ex(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **out_data,
                              size_t *out_size, int quality, int subsamp) {
    return img_encode_destination(ctx, buf, out_data, out_size, quality, subsamp, SIZE_MAX, NULL) ==
                   IMG_SUCCESS
               ? 0
               : -1;
}

int img_encode_from_buffer(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **out_data,
                           size_t *out_size) {
    return img_encode_from_buffer_ex(ctx, buf, out_data, out_size, 85, TJSAMP_444);
}

img_result_t img_encode_from_buffer_bounded(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **out_data,
                                            size_t *out_size, size_t max_output_bytes) {
    // Keep the bounded API's INT_MAX policy and clear outputs on invalid limits.
    return img_encode_destination(ctx, buf, out_data, out_size, 85, TJSAMP_444,
                                  max_output_bytes <= INT_MAX ? max_output_bytes : 0, NULL);
}
