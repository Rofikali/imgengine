#ifndef IMGENGINE_PIPELINE_LAYOUT_RENDER_PRIVATE_H
#define IMGENGINE_PIPELINE_LAYOUT_RENDER_PRIVATE_H

#include <stddef.h>
#include <stdint.h>

#include "core/buffer.h"
#include "core/result.h"
#include "imgengine/api/v2/layout.h"
#include "pipeline/layout_crop_geometry.h"

typedef struct img_engine img_engine_t;
typedef struct img_ctx img_ctx_t;

#define IMG_LAYOUT_RENDER_V1_PRIVATE_VERSION 1u
#define IMG_LAYOUT_RENDER_CROP_FIT 0u
#define IMG_LAYOUT_RENDER_CROP_CENTERED_FILL 1u
#define IMG_LAYOUT_RENDER_CROP_USER_RECTANGLE 2u
#define IMG_LAYOUT_RENDER_V1_MAX_CANVAS_PIXELS 10000000u

// Layout and both sheet versions already borrow this exact rectangle type.
// Use one C type so the submitter can snapshot the array without a cast.
typedef imgengine_layout_rect_v2_t img_layout_render_rect_t;

/*
 * Private verification hook. It is called synchronously by the worker after
 * the complete RGB canvas is rendered and before JPEG encoding. `canvas` is
 * borrowed renderer-owned storage and is valid only for the callback.
 */
typedef void (*img_layout_render_v1_canvas_observer_t)(const img_buffer_t *canvas,
                                                       uint32_t expected_count,
                                                       uint32_t planned_count,
                                                       uint32_t executed_count, void *context);

typedef struct {
    uint32_t version;
    uint32_t canvas_width;
    uint32_t canvas_height;
    uint8_t background_r;
    uint8_t background_g;
    uint8_t background_b;
    const img_layout_render_rect_t *placements;
    uint32_t placement_count;
    uint32_t expected_count;
    size_t max_output_bytes;                      /* zero preserves existing unbounded behavior */
    uint32_t crop_mode;                           /* zero is the frozen FIT behavior */
    img_layout_normalized_crop_t normalized_crop; /* used only for USER_RECTANGLE */
    uint32_t max_canvas_pixels;                   /* zero preserves the existing 4 MP limit */
    img_layout_render_v1_canvas_observer_t canvas_observer;
    void *canvas_observer_context;
} img_layout_render_v1_request_t;

typedef struct {
    img_result_t status;
    uint32_t expected_count;
    uint32_t planned_count;
    uint32_t executed_count;
    uint8_t *jpeg_data;
    size_t jpeg_size;
    size_t jpeg_capacity; // Outstanding reservation, separate from the encoded length.
    // Private per-job diagnostics. Borrowed slab capacity is already reserved.
    size_t state_bytes;
    size_t peak_slab_bytes;
} img_layout_render_v1_result_t;

typedef struct img_layout_render_v1_state img_layout_render_v1_state_t;

img_result_t img_layout_render_v1(img_engine_t *engine, const uint8_t *encoded_source,
                                  size_t encoded_source_size,
                                  const img_layout_render_v1_request_t *request,
                                  img_layout_render_v1_result_t *result);

void img_layout_render_v1_result_release(img_layout_render_v1_result_t *result);

img_result_t img_layout_render_v1_execute(img_layout_render_v1_state_t *state, img_ctx_t *ctx);

#endif /* IMGENGINE_PIPELINE_LAYOUT_RENDER_PRIVATE_H */
