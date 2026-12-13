// ./src/runtime/worker_init.c
#define _GNU_SOURCE
#include "memory/reservation_internal.h"
#include "runtime/worker.h"
#include "runtime/worker_internal.h"
#include "runtime/affinity.h"

#include <pthread.h>

int img_worker_start(img_worker_t *w) {
    if (!w || !w->queue || w->thread_started)
        return -1;

    // Pass the same snapshot we charge to pthread_create. In particular,
    // glibc callers can override stack and guard sizes process-wide.
    pthread_attr_t attr;
#if defined(__GLIBC__)
    if (pthread_getattr_default_np(&attr) != 0)
#else
    if (pthread_attr_init(&attr) != 0)
#endif
        return -1;

    int result = -1;
    size_t stack, guard;
    if (pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) != 0 ||
        pthread_attr_getstacksize(&attr, &stack) != 0 || stack == 0 ||
        pthread_attr_getguardsize(&attr, &guard) != 0 || guard > SIZE_MAX - stack ||
        !img_backing_reserve(stack + guard))
        goto done;

    w->stack_reservation = stack + guard;
    atomic_store_explicit(&w->running, true, memory_order_release);
    if (pthread_create(&w->thread, &attr, img_worker_loop, w) != 0) {
        atomic_store_explicit(&w->running, false, memory_order_release);
        img_backing_release(w->stack_reservation);
        w->stack_reservation = 0;
        goto done;
    }
    w->thread_started = 1;
    result = 0;
done:
    pthread_attr_destroy(&attr);
    return result;
}

int img_worker_init(img_worker_t *w, uint32_t id, struct img_scheduler *scheduler,
                    struct img_ctx *ctx) {
    if (!w || w->thread_started)
        return -1;

    w->id = id;
    atomic_store_explicit(&w->running, false, memory_order_release);
    w->scheduler = scheduler; /* set BEFORE pthread_create */
    w->ctx = ctx;             /* set BEFORE pthread_create */

    if (!w->queue)
        w->queue = img_queue_create(10);
    if (!w->queue)
        return -1;

    img_pin_thread_to_core(id);

    if (img_worker_start(w) != 0) {
        img_queue_destroy(w->queue);
        w->queue = NULL;
        return -1;
    }

    return 0;
}
