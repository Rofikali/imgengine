// Isolated C23 feature test. The queue and output registry are C17 objects.
#include "api/output_internal.h"
#include "memory/reservation_internal.h"
#include "runtime/queue_mpmc.h"

#include <stdbit.h>
#include <stdio.h>
#include <stdlib.h>

static int check_capacity(size_t requested) {
    constexpr size_t alignment = 64;
    static_assert((alignment & (alignment - 1)) == 0);
    const nullptr_t empty = nullptr;
    img_mpmc_queue_t queue = {0};
    // Bound requests in main before bit_ceil so the rounded power fits.
    const typeof(queue.size) capacity = requested == 1 ? 2 : stdc_bit_ceil(requested);
    const size_t raw = capacity * sizeof(*queue.cells);
    const size_t storage = ((raw + alignment - 1) / alignment) * alignment;
    if (img_mpmc_init(&queue, requested) != 0)
        return 1;

    int failed = 1;
    uint8_t *output = nullptr;
    if (!stdc_has_single_bit(queue.size) || queue.size != capacity || queue.mask != capacity - 1 ||
        queue.allocation_bytes != storage || img_backing_reserved_bytes() != storage ||
        img_mpmc_pop(&queue) != empty)
        goto done;

    // Keep the queue charge live across registration, transfer and release.
    // Derive the mutable total from the const byte count without narrowing.
    typeof_unqual(storage) expected = storage;
    const size_t payload = requested + 1;
    output = malloc(payload);
    if (!output)
        goto done;
    if (!img_public_output_track(output, payload, 0)) {
        free(output);
        output = nullptr;
        goto done;
    }
    expected += payload + sizeof(img_output_record_t);
    for (size_t i = 1; i < capacity; ++i)
        if (img_mpmc_push(&queue, &queue) != 0)
            goto done;
    if (img_mpmc_push(&queue, output) != 0 || img_mpmc_push(&queue, &queue) == 0)
        goto done;
    for (size_t i = 1; i < capacity; ++i)
        if (img_mpmc_pop(&queue) != &queue)
            goto done;
    if (img_mpmc_pop(&queue) != output || img_mpmc_pop(&queue) != empty ||
        img_backing_reserved_bytes() != expected)
        goto done;
    failed = 0;
done:
    img_public_output_release(output);
    failed |= img_backing_reserved_bytes() != storage;
    img_mpmc_destroy(&queue);
    return failed || queue.cells != empty || img_backing_reserved_bytes() != 0;
}

int main(void) {
    constexpr size_t maximum = 1025;
    static_assert(maximum <= SIZE_MAX / (2 * sizeof(cell_t)));
    if (img_mpmc_init(nullptr, 1) == 0 || img_public_output_track(nullptr, 1, 0))
        return 1;
    for (size_t n = 1; n <= maximum; ++n) {
        if (check_capacity(n)) {
            fprintf(stderr, "output queue accounting failed at capacity request %zu\n", n);
            return 1;
        }
    }
    puts("C23 output and queue checks passed for requests 1 through 1025");
    return 0;
}
