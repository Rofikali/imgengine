#ifndef IMGENGINE_API_OUTPUT_INTERNAL_H
#define IMGENGINE_API_OUTPUT_INTERNAL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Private registry storage. The charge covers both the JPEG payload and
// this allocation, independent of the caller's mutable output descriptor.
typedef struct img_output_record {
    uint8_t *data;
    size_t charge;
    struct img_output_record *next;
} img_output_record_t;

// Register a validated JPEG immediately before public handoff. Failure leaves
// ownership with the producer. Raw internal buffers still use img_encoded_free.
bool img_public_output_track(uint8_t *data, size_t bytes);
void img_public_output_release(uint8_t *data);

#endif
