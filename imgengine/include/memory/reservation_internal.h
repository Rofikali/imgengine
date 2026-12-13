#ifndef IMGENGINE_RESERVATION_INTERNAL_H
#define IMGENGINE_RESERVATION_INTERNAL_H

#include <stdbool.h>
#include <stddef.h>

// Slab, arena and in-flight bounded JPEG destination reservations in this
// library instance. The counter does not synchronize object lifetime.
size_t img_backing_reserved_bytes(void);

// Reserve before requesting backing and return the same byte count after
// failure, destruction or transfer. A rejected update leaves the counter unchanged.
bool img_backing_reserve(size_t bytes);
bool img_backing_release(size_t bytes);

#endif
