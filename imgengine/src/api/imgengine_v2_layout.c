#include <stddef.h>
#include <limits.h>
#include <string.h>

#include "api/api_internal.h"
#include "api/imgengine_engine_private.h"
#include "imgengine/api/v2/layout.h"
#include "pipeline/layout_render_private.h"

static imgengine_status_t imgengine_layout_map_result(img_result_t result) {
    switch (result) {
    case IMG_SUCCESS:
        return IMGENGINE_STATUS_OK;
    case IMG_ERR_NOMEM:
        return IMGENGINE_STATUS_OUT_OF_MEMORY;
    case IMG_ERR_FORMAT:
        return IMGENGINE_STATUS_INVALID_IMAGE;
    case IMG_ERR_SECURITY:
        return IMGENGINE_STATUS_RESOURCE_LIMIT;
    case IMG_ERR_HW_UNSUP:
        return IMGENGINE_STATUS_UNAVAILABLE;
    case IMG_ERR_IO:
    case IMG_ERR_INTERNAL:
    default:
        return IMGENGINE_STATUS_INTERNAL_ERROR;
    }
}

void imgengine_layout_output_release(imgengine_layout_output_v2_t *output) {
    if (!output)
        return;
    img_public_output_release(output->data);
    memset(output, 0, sizeof(*output));
}

static imgengine_status_t
imgengine_layout_render_v2_impl(imgengine_engine_t *engine,
                                const imgengine_layout_request_v2_t *request,
                                size_t max_output_bytes, imgengine_layout_output_v2_t *output) {
    if (!output)
        return IMGENGINE_STATUS_INVALID_ARGUMENT;
    memset(output, 0, sizeof(*output));
    if (!engine || !request || request->struct_size < sizeof(*request) ||
        request->version != IMGENGINE_LAYOUT_RENDER_V2_VERSION || request->reserved0 != 0 ||
        !request->input || request->input_size == 0 || !request->placements ||
        request->placement_count == 0 || request->expected_count != request->placement_count)
        return IMGENGINE_STATUS_INVALID_ARGUMENT;

    /* Enforce resource limits at the public ABI boundary before allocating
     * caller-controlled placement metadata or entering the native scheduler. */
    if (request->placement_count > IMGENGINE_LAYOUT_V2_MAX_PLACEMENTS ||
        request->canvas_width > IMGENGINE_LAYOUT_V2_MAX_DIMENSION ||
        request->canvas_height > IMGENGINE_LAYOUT_V2_MAX_DIMENSION ||
        (uint64_t)request->canvas_width * (uint64_t)request->canvas_height >
            IMGENGINE_LAYOUT_V2_MAX_CANVAS_PIXELS)
        return IMGENGINE_STATUS_RESOURCE_LIMIT;

    const img_layout_render_v1_request_t private_request = {
        .version = IMG_LAYOUT_RENDER_V1_PRIVATE_VERSION,
        .canvas_width = request->canvas_width,
        .canvas_height = request->canvas_height,
        .background_r = request->background_r,
        .background_g = request->background_g,
        .background_b = request->background_b,
        .placements = request->placements,
        .placement_count = request->placement_count,
        .expected_count = request->expected_count,
        .max_output_bytes = max_output_bytes,
    };
    img_layout_render_v1_result_t result = {0};

    pthread_mutex_lock(&engine->operation_lock);
    const img_result_t status = img_layout_render_v1(
        engine->native_engine, request->input, request->input_size, &private_request, &result);
    pthread_mutex_unlock(&engine->operation_lock);
    if (status != IMG_SUCCESS) {
        img_layout_render_v1_result_release(&result);
        return imgengine_layout_map_result(status);
    }
    if (!result.jpeg_data || result.jpeg_size == 0 ||
        result.expected_count != request->expected_count ||
        result.planned_count != request->placement_count ||
        result.executed_count != request->placement_count) {
        img_layout_render_v1_result_release(&result);
        return IMGENGINE_STATUS_INTERNAL_ERROR;
    }

    if (!img_public_output_track(result.jpeg_data, result.jpeg_size, result.jpeg_capacity)) {
        img_layout_render_v1_result_release(&result);
        return IMGENGINE_STATUS_OUT_OF_MEMORY;
    }
    output->data = result.jpeg_data;
    output->size = result.jpeg_size;
    output->canvas_width = request->canvas_width;
    output->canvas_height = request->canvas_height;
    output->expected_count = result.expected_count;
    output->planned_count = result.planned_count;
    output->executed_count = result.executed_count;
    result.jpeg_data = NULL;
    result.jpeg_size = 0;
    result.jpeg_capacity = 0;
    return IMGENGINE_STATUS_OK;
}

imgengine_status_t imgengine_layout_render_v2(imgengine_engine_t *engine,
                                              const imgengine_layout_request_v2_t *request,
                                              imgengine_layout_output_v2_t *output) {
    return imgengine_layout_render_v2_impl(engine, request, 0, output);
}

imgengine_status_t imgengine_layout_render_v2_bounded(imgengine_engine_t *engine,
                                                      const imgengine_layout_request_v2_t *request,
                                                      size_t max_output_bytes,
                                                      imgengine_layout_output_v2_t *output) {
    if (!max_output_bytes || max_output_bytes > INT_MAX)
        return output ? (memset(output, 0, sizeof(*output)), IMGENGINE_STATUS_INVALID_ARGUMENT)
                      : IMGENGINE_STATUS_INVALID_ARGUMENT;
    return imgengine_layout_render_v2_impl(engine, request, max_output_bytes, output);
}
