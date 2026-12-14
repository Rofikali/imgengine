// ./src/api/api_process_raw.c
#include "api/v1/img_api.h"
#include "api/api_process_raw_internal.h"

img_result_t img_api_process_raw(img_engine_t *engine, uint8_t *input, size_t input_size,
                                 uint8_t **output, size_t *output_size) {
    return img_api_process_raw_internal(engine, input, input_size, output, output_size, NULL);
}

img_result_t img_api_process_raw_internal(img_engine_t *engine, const uint8_t *input,
                                          size_t input_size, uint8_t **output, size_t *output_size,
                                          size_t *capacity) {
    if (capacity)
        *capacity = 0;
    img_ctx_t ctx = {0};
    img_buffer_t buf = {0};

    img_result_t sec =
        img_api_process_raw_prepare(engine, input, output, output_size, input_size, &ctx);
    if (sec != IMG_SUCCESS)
        return sec;

    return img_api_process_raw_execute(engine, &ctx, input, input_size, &buf, output, output_size,
                                       capacity);
}
