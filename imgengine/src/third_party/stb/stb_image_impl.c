#include "io/decoder/png_workspace.h"
#include "memory/reservation_internal.h"
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    void *ptr;
    size_t bytes;
} png_allocation_t;

// The largest simultaneous set in this reader is the expanded stream,
// final Adam7 canvas, current pass and two-row filter buffer. IDAT is
// released before those passes. A replacement reuses its original slot.
typedef struct {
    png_allocation_t allocations[4];
    size_t planned;
    size_t held;
    size_t live;
    bool failed;
} png_workspace_state_t;

static _Thread_local png_workspace_state_t workspace;

bool img_png_workspace_begin(size_t planned) {
    if (!planned || workspace.planned)
        return false;
    workspace = (png_workspace_state_t){.planned = planned, .held = planned};
    return true;
}

bool img_png_workspace_end(void) {
    // In particular, failed 16-to-8 conversion can leave its input owned
    // by the reader. No codec pointer escapes the bridge's RGB copy.
    bool ok = !workspace.failed && !workspace.live;
    for (size_t i = 0; i < sizeof(workspace.allocations) / sizeof(workspace.allocations[0]); ++i)
        free(workspace.allocations[i].ptr);
    if (workspace.held > workspace.planned)
        img_backing_release(workspace.held - workspace.planned);
    workspace = (png_workspace_state_t){0};
    return ok;
}

static png_allocation_t *png_slot(void *ptr) {
    for (size_t i = 0; i < sizeof(workspace.allocations) / sizeof(workspace.allocations[0]); ++i)
        if (workspace.allocations[i].ptr == ptr)
            return &workspace.allocations[i];
    return NULL;
}

static void *png_request(void *ptr, size_t bytes, bool resize) {
    if (!workspace.planned)
        return resize ? realloc(ptr, bytes) : malloc(bytes);

    // Count the old allocation until realloc succeeds. Retain the high
    // water reservation through cleanup and reuse it across pass buffers.
    png_allocation_t *slot = png_slot(ptr);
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
    *slot = (png_allocation_t){next, bytes};
    return next;
fail:
    workspace.failed = true;
    return NULL;
}

static void png_free(void *ptr) {
    if (ptr && workspace.planned) {
        png_allocation_t *slot = png_slot(ptr);
        if (!slot) {
            workspace.failed = true;
            return;
        }
        workspace.live -= slot->bytes;
        *slot = (png_allocation_t){0};
    }
    free(ptr);
}

#define STBI_MALLOC(bytes) png_request(NULL, bytes, false)
#define STBI_REALLOC(ptr, bytes) png_request(ptr, bytes, true)
#define STBI_FREE(ptr) png_free(ptr)
#define STB_IMAGE_IMPLEMENTATION
#include "src/third_party/stb/stb_image.h"
