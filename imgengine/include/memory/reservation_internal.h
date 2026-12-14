#ifndef IMGENGINE_RESERVATION_INTERNAL_H
#define IMGENGINE_RESERVATION_INTERNAL_H

#include <stdbool.h>
#include <stddef.h>

// Slabs and arenas (including descriptors and slab bitmaps), queues,
// worker stacks and guards, layout state, temporary
// stb RGB and PNG workspace including growth, JPEG destinations, public payloads
// and their ownership records.
// This count does not synchronize object lifetime.
size_t img_backing_reserved_bytes(void);

// Independent, library-lifetime observations. The peak includes reservations
// rolled back after allocation failure. Overflows count only rejected additions
// to the shared ledger, saturating at SIZE_MAX. Neither reports RSS.
size_t img_backing_peak_bytes(void);
size_t img_backing_overflows(void);

// Reserve before requesting backing and return the same byte count after
// failure, destruction or transfer. A rejected update leaves the counter unchanged.
bool img_backing_reserve(size_t bytes);
bool img_backing_release(size_t bytes);

#endif
