// ./src/runtime/worker_control.c
#include "memory/reservation_internal.h"
#include "runtime/worker.h"

void img_worker_stop(img_worker_t *w) {
    if (w)
        atomic_store_explicit(&w->running, false, memory_order_release);
}

void img_worker_join(img_worker_t *w) {
    if (w && w->thread_started && pthread_join(w->thread, NULL) == 0) {
        w->thread_started = 0;
        img_backing_release(w->stack_reservation);
        w->stack_reservation = 0;
    }
}
