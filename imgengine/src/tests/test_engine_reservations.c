// Linux-only fault injection. Link the public entry point and internal archive
// together so this test can observe the private ledger without exporting it.
#include "api/api_internal.h"
#include "api/imgengine_engine_private.h"
#include "memory/reservation_internal.h"
#include "memory/slab_internal.h"
#include "runtime/queue_internal.h"
#include "runtime/template_registry.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

enum fault { NONE, HANDLE, MUTEX, KEY };
static _Thread_local enum fault injected;

static void check_result(int ok, int line) {
    if (!ok) {
        fprintf(stderr, "engine reservation invariant failed at line %d\n", line);
        abort();
    }
}

#define REQUIRE(ok) check_result((ok), __LINE__)

void *__real_calloc(size_t count, size_t size);
void *__wrap_calloc(size_t count, size_t size) {
    if (injected != HANDLE)
        return __real_calloc(count, size);
    injected = NONE;
    REQUIRE(count == 1 && size == sizeof(imgengine_engine_t) &&
            img_backing_reserved_bytes() == size);
    return NULL;
}

int __real_pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr);
int __wrap_pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr) {
    if (injected != MUTEX)
        return __real_pthread_mutex_init(mutex, attr);
    injected = NONE;
    return EAGAIN;
}

int __real_pthread_setspecific(pthread_key_t key, const void *value);
int __wrap_pthread_setspecific(pthread_key_t key, const void *value) {
    if (injected != KEY)
        return __real_pthread_setspecific(key, value);
    injected = NONE;
    return ENOMEM;
}

static void reject_create(const imgengine_engine_options_t *options, enum fault fault,
                          imgengine_status_t expected) {
    const size_t before = img_backing_reserved_bytes();
    imgengine_engine_t *other = NULL;
    injected = fault;
    REQUIRE(imgengine_engine_create(options, &other) == expected);
    REQUIRE(injected == NONE && !other && img_backing_reserved_bytes() == before);
}

int main(void) {
    const imgengine_engine_options_t options = {.struct_size = sizeof(options), .worker_count = 1};
    imgengine_engine_t *engine = NULL;
    const size_t filler = SIZE_MAX - sizeof(*engine) + 1;
    REQUIRE(img_backing_reserve(filler));
    reject_create(&options, NONE, IMGENGINE_STATUS_OUT_OF_MEMORY);
    REQUIRE(img_backing_release(1));
    // The handle now fits but the native engine cannot allocate its pool.
    reject_create(&options, NONE, IMGENGINE_STATUS_UNAVAILABLE);
    REQUIRE(img_backing_release(filler - 1));
    reject_create(&options, HANDLE, IMGENGINE_STATUS_OUT_OF_MEMORY);
    reject_create(&options, MUTEX, IMGENGINE_STATUS_INTERNAL_ERROR);

    REQUIRE(imgengine_engine_create(&options, &engine) == IMGENGINE_STATUS_OK && engine);
    img_engine_t *native = engine->native_engine;
    const size_t pool = 512u * 1024u * 1024u + sizeof(img_slab_pool_t) + 16;
    const size_t queues = 2048 * sizeof(cell_t) + sizeof(img_queue_t) + 1024 * sizeof(void *);
    const size_t base = sizeof(*engine) + pool + sizeof(img_template_registry_t) + queues +
                        sizeof(img_worker_t) + native->workers[0].stack_reservation;
    REQUIRE(img_backing_reserved_bytes() == base);
    reject_create(&options, NONE, IMGENGINE_STATUS_UNAVAILABLE);

    img_ctx_t ctx = {0};
    injected = KEY;
    img_api_make_ctx(native, &ctx);
    REQUIRE(injected == NONE && ctx.local_pool == native->global_pool && !ctx.scratch_arena &&
            img_backing_reserved_bytes() == base);
    img_api_make_ctx(native, &ctx);
    const size_t bound = img_backing_reserved_bytes();
    REQUIRE(ctx.scratch_arena && bound > base);
    // A failed clear leaves the key owning its resources until retry.
    injected = KEY;
    img_api_release_thread_ctx();
    REQUIRE(injected == NONE && img_backing_reserved_bytes() == bound);
    img_api_release_thread_ctx();
    REQUIRE(img_backing_reserved_bytes() == base);
    imgengine_engine_destroy(engine);
    REQUIRE(img_backing_reserved_bytes() == 0);
    puts("Engine reservation rollback and recovery passed");
    return 0;
}
