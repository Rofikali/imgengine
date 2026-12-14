#ifndef IMGENGINE_PNG_WORKSPACE_H
#define IMGENGINE_PNG_WORKSPACE_H

#include <stdbool.h>
#include <stddef.h>

// The PNG bridge and JPEG fallback share the stb allocation hooks. Use a
// separate zero-plan scope for header inspection. The caller owns the plan.
bool img_stb_workspace_begin(size_t planned, bool png);
bool img_stb_workspace_end(void);

// For a validated PNG signature, skip the generic probe's JPEG allocation.
int img_stb_png_info(const unsigned char *data, int length, int *width, int *height, int *channels);

#endif
