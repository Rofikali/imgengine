// ./src/runtime/scheduler_init.c
#include "memory/reservation_internal.h"
#include "runtime/scheduler.h"
#include "runtime/worker.h"

#include <string.h>

int img_scheduler_init(img_scheduler_t *sched, uint32_t workers) {
    if (!sched || workers == 0 || workers > 64)
        return -1;

    memset(sched, 0, sizeof(*sched));
    if (pthread_mutex_init(&sched->admission_lock, NULL) != 0)
        return -1;
    sched->lifecycle_initialized = 1;
    atomic_init(&sched->accepting, true);

    // Publish the array length only after allocation. Unstarted slots have
    // no queue or cache, so normal teardown also handles a partial setup.
    sched->workers = img_backing_calloc(workers, sizeof(*sched->workers));
    if (!sched->workers)
        goto fail;
    sched->worker_count = workers;
    if (img_mpmc_init(&sched->global_queue, 1024) != 0)
        goto fail;

    // The caller assigns each context before starting any threads.
    for (uint32_t i = 0; i < workers; i++) {
        img_worker_t *worker = &sched->workers[i];
        worker->id = i;
        worker->scheduler = sched;
        atomic_init(&worker->running, false);
        worker->queue = img_queue_create(10);
        if (!worker->queue)
            goto fail;
    }
    return 0;

fail:
    img_scheduler_destroy(sched);
    return -1;
}
