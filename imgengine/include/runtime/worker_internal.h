// ./include/runtime/worker_internal.h
#ifndef IMGENGINE_RUNTIME_WORKER_INTERNAL_H
#define IMGENGINE_RUNTIME_WORKER_INTERNAL_H

struct img_worker;

// Start a prepared, exclusively owned slot. Pair with img_worker_join.
int img_worker_start(struct img_worker *worker);
void *img_worker_loop(void *arg);

#endif /* IMGENGINE_RUNTIME_WORKER_INTERNAL_H */
