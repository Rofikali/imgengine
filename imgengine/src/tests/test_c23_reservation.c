// Independent C23 oracle for the production C17 reservation counter.
#include "memory/reservation_internal.h"
#include <stdckdint.h>
#include <stdint.h>
#include <stdio.h>

static int check_pair(size_t initial, size_t delta) {
    size_t sum = 0, difference = 0;
    const bool added = !ckd_add(&sum, initial, delta);
    const bool subtracted = !ckd_sub(&difference, initial, delta);
    const size_t before = img_backing_overflows();
    const size_t peak = img_backing_peak_bytes();
    const size_t reached = added ? sum : initial;
    if (!img_backing_reserve(initial) || img_backing_reserved_bytes() != initial ||
        img_backing_reserve(delta) != added ||
        img_backing_reserved_bytes() != (added ? sum : initial) ||
        (added && !img_backing_release(delta)) || img_backing_reserved_bytes() != initial ||
        img_backing_release(delta) != subtracted ||
        img_backing_reserved_bytes() != (subtracted ? difference : initial) ||
        !img_backing_release(subtracted ? difference : initial) || img_backing_reserved_bytes() ||
        img_backing_peak_bytes() != (peak > reached ? peak : reached) ||
        img_backing_overflows() != before + !added) {
        fprintf(stderr, "reservation mismatch for initial=%zu delta=%zu\n", initial, delta);
        return 1;
    }
    return 0;
}

int main(void) {
    const size_t edges[] = {0,
                            1,
                            63,
                            64,
                            65,
                            4095,
                            4096,
                            4097,
                            SIZE_MAX / 2,
                            SIZE_MAX / 2 + 1,
                            SIZE_MAX - 64,
                            SIZE_MAX - 1,
                            SIZE_MAX};
    const size_t n = sizeof(edges) / sizeof(edges[0]);
    for (size_t i = 0; i < n; ++i)
        for (size_t j = 0; j < n; ++j)
            if (check_pair(edges[i], edges[j]))
                return 1;

    // Bracket the exact addition and subtraction limits for each starting value.
    uint64_t state = 1;
    for (size_t i = 0; i < 10000; ++i) {
        state = state * UINT64_C(6364136223846793005) + 1;
        const size_t current = (size_t)state;
        const size_t room = SIZE_MAX - current;
        if (check_pair(current, room) || (current && check_pair(current, room + 1)) ||
            check_pair(current, current) || (room && check_pair(current, current + 1)))
            return 1;
    }
    return 0;
}
