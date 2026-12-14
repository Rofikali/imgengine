#ifndef IMGENGINE_RESERVATION_INTERNAL_H
#define IMGENGINE_RESERVATION_INTERNAL_H

#include <stdbool.h>
#include <stddef.h>

// Slabs, arenas, queues, worker stacks and guards, layout state, temporary
// stb RGB and PNG workspace including growth, JPEG destinations, public payloads
// and their ownership records.
// This count does not synchronize object lifetime.
size_t img_backing_reserved_bytes(void);

// Reserve before requesting backing and return the same byte count after
// failure, destruction or transfer. A rejected update leaves the counter unchanged.
bool img_backing_reserve(size_t bytes);
bool img_backing_release(size_t bytes);

#endif
