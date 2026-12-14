// ./include/io/encoder/encoder_entry.h

// io/encoder/encoder_entry.h

#ifndef IMGENGINE_IO_ENCODER_ENTRY_H
#define IMGENGINE_IO_ENCODER_ENTRY_H

#include <stddef.h>
#include <stdint.h>
#include "core/result.h"

typedef struct img_ctx img_ctx_t;
typedef struct img_buffer img_buffer_t;

/**
 * Encode RGB rows. A zero stride means tightly packed. On success the caller
 * owns the JPEG and releases it with img_encoded_free. With both output
 * arguments present, failure leaves a null pointer and a zero length.
 * Ordinary entry points return 0 or -1 and impose no caller output budget.
 */
int img_encode_from_buffer_ex(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **out_data,
                              size_t *out_size, int quality, int subsamp);

int img_encode_from_buffer(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **out_data, size_t *out_size);

/* Bounded destination contract: max_output_bytes is a server-owned hard cap.
 * The conservative TurboJPEG destination bound is checked before encoding. */
img_result_t img_encode_from_buffer_bounded(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **out_data,
                                            size_t *out_size, size_t max_output_bytes);

// Private handoff. Zero limit selects ordinary encoding. On success the
// caller owns both the allocation and its outstanding capacity reservation.
img_result_t img_encode_from_buffer_retained(img_ctx_t *ctx, img_buffer_t *buf, uint8_t **data,
                                             size_t *bytes, size_t limit, size_t *capacity);

void img_encoder_release_thread(void);

#endif
