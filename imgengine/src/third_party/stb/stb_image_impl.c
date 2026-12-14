#include "io/decoder/png_workspace.h"
#include "memory/reservation_internal.h"
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    void *ptr;
    size_t bytes;
} stb_allocation_t;

// Adam7 needs the expanded stream, canvas, pass and filter rows. A
// progressive four-component JPEG holds its decoder, four sets of sample
// planes, coefficients and conversion rows, and the RGB result.
enum { PNG_SLOTS = 4, JPEG_SLOTS = 1 + 4 * 3 + 1 };
typedef struct {
    stb_allocation_t allocations[JPEG_SLOTS];
    size_t limit;
    size_t planned;
    size_t held;
    size_t live;
    bool failed;
} stb_workspace_state_t;

static _Thread_local stb_workspace_state_t workspace;

bool img_stb_workspace_begin(size_t planned, bool png) {
    if (workspace.limit)
        return false;
    workspace.limit = png ? PNG_SLOTS : JPEG_SLOTS;
    workspace.planned = workspace.held = planned;
    return true;
}

bool img_stb_workspace_end(void) {
    // In particular, failed 16-to-8 conversion can leave its input owned
    // by the reader. No codec pointer escapes the bridge's RGB copy.
    bool ok = workspace.limit && !workspace.failed && !workspace.live;
    if (workspace.live) {
        for (size_t i = 0; i < workspace.limit; ++i)
            free(workspace.allocations[i].ptr);
    }
    if (workspace.held > workspace.planned)
        img_backing_release(workspace.held - workspace.planned);
    workspace = (stb_workspace_state_t){0};
    return ok;
}

static stb_allocation_t *stb_slot(void *ptr) {
    for (size_t i = 0; i < workspace.limit; ++i)
        if (workspace.allocations[i].ptr == ptr)
            return &workspace.allocations[i];
    return NULL;
}

static void *stb_request(void *ptr, size_t bytes, bool resize) {
    if (!workspace.limit)
        return resize ? realloc(ptr, bytes) : malloc(bytes);

    // Count the old allocation until realloc succeeds. Retain the high
    // water reservation through cleanup and reuse it across pass buffers.
    stb_allocation_t *slot = stb_slot(ptr);
    if (!slot || !bytes || bytes > SIZE_MAX - workspace.live)
        goto fail;
    size_t demand = workspace.live + bytes;
    if (demand > workspace.held) {
        if (!img_backing_reserve(demand - workspace.held))
            goto fail;
        workspace.held = demand;
    }
    void *next = resize ? realloc(ptr, bytes) : malloc(bytes);
    if (!next)
        goto fail;
    workspace.live = demand - slot->bytes;
    *slot = (stb_allocation_t){next, bytes};
    return next;
fail:
    workspace.failed = true;
    return NULL;
}

static void stb_release(void *ptr) {
    if (ptr && workspace.limit) {
        stb_allocation_t *slot = stb_slot(ptr);
        if (!slot) {
            workspace.failed = true;
            return;
        }
        workspace.live -= slot->bytes;
        *slot = (stb_allocation_t){0};
    }
    free(ptr);
}

#define STBI_MALLOC(bytes) stb_request(NULL, bytes, false)
#define STBI_REALLOC(ptr, bytes) stb_request(ptr, bytes, true)
#define STBI_FREE(ptr) stb_release(ptr)
#define STB_IMAGE_IMPLEMENTATION
#include "src/third_party/stb/stb_image.h"

int img_stb_png_info(const unsigned char *data, int length, int *width, int *height,
                     int *channels) {
    stbi__context context;
    stbi__start_mem(&context, data, length);
    return stbi__png_info(&context, width, height, channels);
}
