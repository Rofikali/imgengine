#ifndef IMGENGINE_PNG_WORKSPACE_H
#define IMGENGINE_PNG_WORKSPACE_H

#include <stdbool.h>
#include <stddef.h>

// Synchronous stb PNG load through image_free on the same thread. The
// bridge owns the preflight charge. The workspace owns only the excess.
bool img_png_workspace_begin(size_t planned);
bool img_png_workspace_end(void);

#endif
