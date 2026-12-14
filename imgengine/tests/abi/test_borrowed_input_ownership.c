#define _GNU_SOURCE

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include "imgengine/api/v1/imgengine.h"
#include "imgengine/api/v2/sheet.h"

static const uint8_t k_png_fixture[] = {
    0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a, 0x00, 0x00, 0x00, 0x0d, 0x49, 0x48, 0x44,
    0x52, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01, 0x03, 0x00, 0x00, 0x00, 0x25,
    0xdb, 0x56, 0xca, 0x00, 0x00, 0x00, 0x06, 0x50, 0x4c, 0x54, 0x45, 0xff, 0x00, 0x00, 0xff,
    0xff, 0xff, 0x41, 0x1d, 0x34, 0x11, 0x00, 0x00, 0x00, 0x0a, 0x49, 0x44, 0x41, 0x54, 0x08,
    0xd7, 0x63, 0x60, 0x00, 0x00, 0x00, 0x02, 0x00, 0x01, 0xe2, 0x21, 0xbc, 0x33, 0x00, 0x00,
    0x00, 0x00, 0x49, 0x45, 0x4e, 0x44, 0xae, 0x42, 0x60, 0x82,
};

static int check_output(imgengine_status_t status, imgengine_layout_output_v2_t *out) {
    int ok = status == IMGENGINE_STATUS_OK && out->data && out->size > 2 && out->data[0] == 0xff &&
             out->data[1] == 0xd8 && out->planned_count == IMGENGINE_LAYOUT_V2_MAX_PLACEMENTS &&
             out->expected_count == out->planned_count && out->executed_count == out->planned_count;
    imgengine_layout_output_release(out);
    return ok && !out->data && !out->size;
}

static int check_placements(imgengine_engine_t *engine, size_t page) {
    const uint32_t count = IMGENGINE_LAYOUT_V2_MAX_PLACEMENTS;
    const size_t bytes = count * sizeof(imgengine_layout_rect_v2_t);
    if (bytes > page)
        return 0;
    // End exactly at a guard page. The caller owns every rectangle, and
    // even an over-limit request must be rejected before reading past it.
    uint8_t *mapping =
        mmap(NULL, 2 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mapping == MAP_FAILED)
        return 0;
    int ok = 0;
    imgengine_layout_rect_v2_t *rects = (void *)(mapping + page - bytes);
    for (uint32_t i = 0; i < count; ++i)
        rects[i] = (imgengine_layout_rect_v2_t){i, 0, 1, 1};
    if (mprotect(mapping, page, PROT_READ) || mprotect(mapping + page, page, PROT_NONE))
        goto done;
    const size_t limit = 65536;
    imgengine_layout_output_v2_t output = {0};
    imgengine_layout_request_v2_t layout = {.struct_size = sizeof(layout),
                                            .version = IMGENGINE_LAYOUT_RENDER_V2_VERSION,
                                            .input = k_png_fixture,
                                            .input_size = sizeof(k_png_fixture),
                                            .canvas_width = count,
                                            .canvas_height = 1,
                                            .placements = rects,
                                            .placement_count = count + 1,
                                            .expected_count = count + 1};
    if (imgengine_layout_render_v2(engine, &layout, &output) != IMGENGINE_STATUS_RESOURCE_LIMIT ||
        output.data || output.size)
        goto done;
    layout.placement_count = layout.expected_count = count;
    if (!check_output(imgengine_layout_render_v2(engine, &layout, &output), &output) ||
        !check_output(imgengine_layout_render_v2_bounded(engine, &layout, limit, &output), &output))
        goto done;
    const imgengine_sheet_request_v1_t sheet = {.struct_size = sizeof(sheet),
                                                .version = IMGENGINE_SHEET_RENDER_V1_VERSION,
                                                .input = k_png_fixture,
                                                .input_size = sizeof(k_png_fixture),
                                                .canvas_width = count,
                                                .canvas_height = 1,
                                                .placements = rects,
                                                .crop_mode = IMGENGINE_SHEET_CROP_CENTERED_FILL,
                                                .placement_count = count,
                                                .expected_count = count};
    const imgengine_sheet_request_v2_t crop = {.struct_size = sizeof(crop),
                                               .version = IMGENGINE_SHEET_RENDER_V2_VERSION,
                                               .input = k_png_fixture,
                                               .input_size = sizeof(k_png_fixture),
                                               .canvas_width = count,
                                               .canvas_height = 1,
                                               .placements = rects,
                                               .crop_mode = IMGENGINE_SHEET_CROP_USER_RECTANGLE,
                                               .crop = {0, 0, 1000000, 1000000},
                                               .placement_count = count,
                                               .expected_count = count};
    ok = check_output(imgengine_sheet_render_v1_bounded(engine, &sheet, limit, &output), &output) &&
         check_output(imgengine_sheet_render_v2_bounded(engine, &crop, limit, &output), &output);
done:
    munmap(mapping, 2 * page);
    return ok;
}

int main(void) {
    const long page_size = sysconf(_SC_PAGESIZE);
    if (page_size <= 0 || sizeof(k_png_fixture) > (size_t)page_size)
        return 1;
    uint8_t *input =
        mmap(NULL, (size_t)page_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (input == MAP_FAILED)
        return 1;
    memcpy(input, k_png_fixture, sizeof(k_png_fixture));

    const imgengine_engine_options_t options = {
        .struct_size = sizeof(options),
        .worker_count = 1,
    };
    imgengine_engine_t *engine = NULL;
    imgengine_output_t output = {0};
    const imgengine_status_t created = imgengine_engine_create(&options, &engine);
    const imgengine_status_t status =
        created == IMGENGINE_STATUS_OK
            ? imgengine_process_encoded_image_to_jpeg(engine, input, sizeof(k_png_fixture), &output)
            : created;
    unsigned char resident = 0;
    const int live = mincore(input, (size_t)page_size, &resident) == 0;
    const int passed = status == IMGENGINE_STATUS_OK && output.data && output.size > 0 && live &&
                       memcmp(input, k_png_fixture, sizeof(k_png_fixture)) == 0;
    imgengine_output_release(&output);
    const int placements_ok = passed && check_placements(engine, (size_t)page_size);
    imgengine_engine_destroy(engine);
    munmap(input, (size_t)page_size);
    if (!passed) {
        fprintf(stderr, "ABI v1 borrowed input was released or modified\n");
        return 1;
    }
    if (!placements_ok) {
        fprintf(stderr, "read-only placements or count boundary failed\n");
        return 1;
    }
    printf("[abi-ownership] borrowed input and read-only placements passed\n");
    return 0;
}
