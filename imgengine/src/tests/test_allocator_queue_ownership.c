#include "api/v1/img_api.h"
#include "api/api_internal.h"
#include "memory/reservation_internal.h"
#include "memory/arena.h"
#include "memory/slab.h"
#include "memory/slab_internal.h"
#include "runtime/queue_internal.h"
#include "runtime/queue_mpmc.h"
#include "runtime/queue_spsc.h"
#include "runtime/scheduler.h"
#include "runtime/template_registry.h"
#include "runtime/worker.h"
#include "runtime/worker_internal.h"

#include "core/context_internal.h"

#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum {
    SLAB_BLOCKS = 32,
    SLAB_THREADS = 4,
    SLAB_ITERATIONS = 2000,
    MPMC_PRODUCERS = 2,
    MPMC_CONSUMERS = 2,
    MPMC_PER_PRODUCER = 1000,
};

typedef struct {
    img_slab_pool_t *pool;
    atomic_int *in_use;
    atomic_int *failures;
} slab_thread_context_t;

typedef struct {
    img_mpmc_queue_t *queue;
    atomic_int *producers_done;
    atomic_int *completed;
    atomic_int *seen;
    atomic_int *failures;
    int producer_index;
} mpmc_thread_context_t;

#if defined(IMGENGINE_ALLOCATOR_FAILURE_TEST)
static atomic_int fail_malloc = 0;
static atomic_size_t failed_malloc_charge;
static atomic_int fail_calloc = 0;
static atomic_size_t failed_calloc_charge;
static atomic_int fail_calloc_after = -1;
static atomic_int fail_aligned_after = -1;

void *__real_malloc(size_t size);
void *__real_calloc(size_t count, size_t size);
void *__real_aligned_alloc(size_t alignment, size_t size);

void *__wrap_malloc(size_t size) {
    if (atomic_exchange_explicit(&fail_malloc, 0, memory_order_acq_rel)) {
        atomic_store(&failed_malloc_charge, img_backing_reserved_bytes());
        return NULL;
    }
    return __real_malloc(size);
}

static int should_fail(atomic_int *counter) {
    int remaining = atomic_load_explicit(counter, memory_order_acquire);
    return remaining >= 0 &&
           atomic_compare_exchange_strong_explicit(counter, &remaining, remaining - 1,
                                                   memory_order_acq_rel, memory_order_acquire) &&
           remaining == 0;
}

void *__wrap_calloc(size_t count, size_t size) {
    if (atomic_exchange_explicit(&fail_calloc, 0, memory_order_acq_rel) ||
        should_fail(&fail_calloc_after)) {
        atomic_store(&failed_calloc_charge, img_backing_reserved_bytes());
        return NULL;
    }
    return __real_calloc(count, size);
}

void *__wrap_aligned_alloc(size_t alignment, size_t size) {
    if (should_fail(&fail_aligned_after))
        return NULL;
    return __real_aligned_alloc(alignment, size);
}

static void fail_next(atomic_int *target) {
    atomic_store_explicit(target, 1, memory_order_release);
}

static void fail_calloc_on_call(int call_index) {
    atomic_store_explicit(&fail_calloc_after, call_index, memory_order_release);
}
#endif

enum startup_state { WAITING, RUN, CANCEL };

typedef struct {
    pthread_t thread;
    void *(*work)(void *);
    void *context;
    atomic_int *start;
} stress_worker_t;

static void *await_start(void *opaque) {
    stress_worker_t *worker = opaque;
    int state;
    while ((state = atomic_load_explicit(worker->start, memory_order_acquire)) == WAITING)
        sched_yield();
    if (state == CANCEL)
        return worker;
    return worker->work(worker->context);
}

// Inject startup failure at each position, then run the complete group once.
// Partial groups must never enter the workload, which needs every participant.
static int run_stress_workers(stress_worker_t *workers, size_t count) {
    for (size_t fail_at = 0; fail_at <= count; fail_at++) {
        atomic_int start = WAITING;
        size_t created = 0;
        int error = 0;
        for (; created < count; created++) {
            stress_worker_t *worker = &workers[created];
            worker->start = &start;
            error = created == fail_at ? EAGAIN
                                       : pthread_create(&worker->thread, NULL, await_start, worker);
            if (error)
                break;
        }

        atomic_store_explicit(&start, error ? CANCEL : RUN, memory_order_release);
        int failed = created != fail_at;
        for (size_t index = 0; index < created; index++) {
            void *result = NULL;
            if (pthread_join(workers[index].thread, &result) != 0)
                abort(); // Returning could invalidate a live worker's stack context.
            if (result != (error ? &workers[index] : NULL))
                failed = 1;
        }
        if (failed) {
            fprintf(stderr, "worker startup or rollback failed at position %zu\n", created);
            return 1;
        }
    }
    return 0;
}

static void *slab_worker(void *opaque) {
    slab_thread_context_t *context = opaque;

    for (int iteration = 0; iteration < SLAB_ITERATIONS; iteration++) {
        uint8_t *block = img_slab_alloc(context->pool);
        if (!block) {
            atomic_fetch_add_explicit(context->failures, 1, memory_order_relaxed);
            continue;
        }
        size_t index = ((size_t)(block - context->pool->memory)) / context->pool->block_size;
        int expected = 0;
        if (index >= SLAB_BLOCKS ||
            !atomic_compare_exchange_strong_explicit(&context->in_use[index], &expected, 1,
                                                     memory_order_acq_rel, memory_order_acquire)) {
            atomic_fetch_add_explicit(context->failures, 1, memory_order_relaxed);
            continue;
        }
        block[0] = (uint8_t)iteration;
        atomic_store_explicit(&context->in_use[index], 0, memory_order_release);
        img_slab_free(context->pool, block);
    }
    return NULL;
}

static void *mpmc_producer(void *opaque) {
    mpmc_thread_context_t *context = opaque;

    for (int index = 0; index < MPMC_PER_PRODUCER; index++) {
        uintptr_t value = (uintptr_t)(context->producer_index * MPMC_PER_PRODUCER + index + 1);
        while (img_mpmc_push(context->queue, (void *)value) != 0)
            sched_yield();
    }
    atomic_fetch_add_explicit(context->producers_done, 1, memory_order_release);
    return NULL;
}

static void *mpmc_consumer(void *opaque) {
    mpmc_thread_context_t *context = opaque;
    const int total = MPMC_PRODUCERS * MPMC_PER_PRODUCER;

    while (atomic_load_explicit(context->completed, memory_order_acquire) < total) {
        void *entry = img_mpmc_pop(context->queue);
        if (!entry) {
            if (atomic_load_explicit(context->producers_done, memory_order_acquire) ==
                    MPMC_PRODUCERS &&
                atomic_load_explicit(context->completed, memory_order_acquire) == total)
                break;
            sched_yield();
            continue;
        }
        uintptr_t value = (uintptr_t)entry;
        if (value == 0 || value > (uintptr_t)total) {
            atomic_fetch_add_explicit(context->failures, 1, memory_order_relaxed);
        } else {
            int prior =
                atomic_fetch_add_explicit(&context->seen[value - 1], 1, memory_order_acq_rel);
            if (prior != 0)
                atomic_fetch_add_explicit(context->failures, 1, memory_order_relaxed);
        }
        atomic_fetch_add_explicit(context->completed, 1, memory_order_release);
    }
    return NULL;
}

static int expect_backing(const char *stage, size_t expected) {
    size_t actual = img_backing_reserved_bytes();
    if (actual == expected)
        return 0;
    fprintf(stderr, "%s: reserved %zu bytes, expected %zu\n", stage, actual, expected);
    return 1;
}

static int test_public_output_reservations(void) {
    const size_t charge = 31 + sizeof(img_output_record_t);
    uint8_t *data = malloc(31);
    if (!data)
        return 1;
    if (img_public_output_track(NULL, 1, 0) || img_public_output_track(data, 0, 0) ||
        img_public_output_track(data, 31, 30) || img_public_output_track(data, 31, SIZE_MAX))
        goto fail;

#if defined(IMGENGINE_ALLOCATOR_FAILURE_TEST)
    fail_next(&fail_malloc);
    if (img_public_output_track(data, 31, 0) || expect_backing("record allocation failure", 0))
        goto fail;
#endif
    if (img_public_output_track(data, SIZE_MAX, 0)) {
        img_public_output_release(data);
        return 1;
    }
    if (expect_backing("record size overflow", 0))
        goto fail;
    const size_t filler = SIZE_MAX - charge + 1;
    if (!img_backing_reserve(filler))
        goto fail;
    if (img_public_output_track(data, 31, 0)) {
        img_public_output_release(data);
        img_backing_release(filler);
        return 1;
    }
    if (expect_backing("one byte short for record", filler) || !img_backing_release(1))
        goto fail;
    if (!img_backing_reserve(31) || !img_public_output_track(data, 19, 31))
        goto fail;
    int failed = expect_backing("exact output and record", SIZE_MAX);
    if (!img_backing_release(filler - 1))
        failed = 1;

    failed |=
        img_public_output_track(data, 19, 31) || expect_backing("single registration", charge);
    img_public_output_release(data);
    img_public_output_release(NULL);
    return failed || expect_backing("output release", 0);
fail:
    free(data);
    return 1;
}

enum { OUTPUT_GROUPS = 4, OUTPUTS_PER_GROUP = 128 };
typedef struct {
    uint8_t *items[OUTPUTS_PER_GROUP];
} output_group_t;

static void *release_output_group(void *opaque) {
    output_group_t *group = opaque;
    for (size_t i = 0; i < OUTPUTS_PER_GROUP; i++) {
        img_public_output_release(group->items[i]);
        group->items[i] = NULL;
    }
    return NULL;
}

static int test_concurrent_output_release(void) {
    // Hold enough live pointers to exercise bucket collisions. The producer
    // transfers each group to another thread for out-of-order release.
    output_group_t groups[OUTPUT_GROUPS] = {0};
    stress_worker_t workers[OUTPUT_GROUPS] = {0};
    size_t total = 0;
    for (size_t i = 0; i < OUTPUTS_PER_GROUP; i++) {
        for (size_t j = 0; j < OUTPUT_GROUPS; j++) {
            size_t bytes = 1 + i + j;
            uint8_t *data = malloc(bytes);
            if (!data || !img_public_output_track(data, bytes, 0)) {
                free(data);
                goto fail;
            }
            groups[j].items[i] = data;
            total += bytes + sizeof(img_output_record_t);
        }
    }
    if (expect_backing("held outputs", total))
        goto fail;
    for (size_t i = 0; i < OUTPUT_GROUPS; i++) {
        workers[i].work = release_output_group;
        workers[i].context = &groups[i];
    }
    if (run_stress_workers(workers, OUTPUT_GROUPS))
        goto fail;
    return expect_backing("cross-thread output release", 0);
fail:
    for (size_t i = 0; i < OUTPUT_GROUPS; i++)
        release_output_group(&groups[i]);
    return 1;
}

static size_t slab_bytes(size_t storage, size_t blocks) {
    return storage + sizeof(img_slab_pool_t) + blocks * sizeof(uint8_t);
}

enum { OBSERVERS = 4, RESERVATIONS = 1000 };

static void *hold_reservations(void *opaque) {
    size_t previous = 0;
    for (int i = 0; i < RESERVATIONS; ++i) {
        if (!img_backing_reserve(1) || img_backing_reserve(SIZE_MAX))
            return opaque;
        const size_t peak = img_backing_peak_bytes();
        if (peak < previous || peak < (size_t)i + 1)
            return opaque;
        previous = peak;
    }
    return NULL;
}

// Run before synthetic SIZE_MAX reservations. Join before comparing fields.
static int test_reservation_observations(void) {
    stress_worker_t workers[OBSERVERS] = {0};
    const size_t total = OBSERVERS * RESERVATIONS;
    for (size_t i = 0; i < OBSERVERS; ++i) {
        workers[i].work = hold_reservations;
        workers[i].context = &workers[i];
    }
    return img_backing_peak_bytes() || img_backing_overflows() ||
           run_stress_workers(workers, OBSERVERS) || expect_backing("joined", total) ||
           img_backing_peak_bytes() != total || img_backing_overflows() != total ||
           !img_backing_release(total) || expect_backing("released", 0) ||
           img_backing_peak_bytes() != total || img_backing_overflows() != total;
}

static int test_backing_limits(void) {
    // Simulate a full counter without requesting a large allocation from the OS.
    const size_t arena_bytes = 64 + sizeof(img_arena_t);
    const size_t filler = SIZE_MAX - arena_bytes;
    if (img_backing_release(1) || !img_backing_reserve(filler + 1))
        return 1;
    if (img_arena_create(1) || expect_backing("arena short by one", filler + 1) ||
        !img_backing_release(1))
        return 1;
    img_arena_t *arena = img_arena_create(1);
    img_slab_pool_t *pool = img_slab_create(64, 64);
    img_arena_t *extra = img_arena_create(1);
    int failed =
        !arena || expect_backing("exact fit", SIZE_MAX) || pool || extra || img_backing_reserve(1);
    img_arena_destroy(extra);
    img_slab_destroy(pool);
    img_arena_destroy(arena);
    if (!img_backing_release(filler))
        return 1;
    const size_t occupied = SIZE_MAX - slab_bytes(256, 4);
    if (!img_backing_reserve(occupied + 1) || img_slab_create(256, 64) ||
        expect_backing("bitmap short by one", occupied + 1) || !img_backing_release(1))
        return 1;
    pool = img_slab_create(256, 64);
    failed |= !pool || expect_backing("bitmap exact fit", SIZE_MAX);
    img_slab_destroy(pool);
    if (!img_backing_release(occupied))
        return 1;
    return failed || expect_backing("limit rollback", 0);
}

static int test_backing_lifetime(void) {
    img_slab_pool_t *pool = img_slab_create(257, 65);
    img_arena_t *arena = img_arena_create(65);
    int failed = 1;
    const size_t arena_bytes = 128 + sizeof(img_arena_t);
    const size_t both = slab_bytes(256, 2) + arena_bytes;
    if (!pool || !arena || expect_backing("rounded storage", both))
        goto finish;

    uint8_t *block = img_slab_alloc(pool);
    if (!block)
        goto finish;
    failed = !img_arena_alloc(arena, 1) || expect_backing("borrow", both);
    img_slab_free(pool, block);
    img_arena_reset(arena);
    failed |= expect_backing("return and reset", both);
finish:
    img_slab_destroy(pool);
    failed |= expect_backing("remaining arena", arena ? arena_bytes : 0);
    img_arena_destroy(arena);
    return failed || expect_backing("teardown", 0);
}

static void *reservation_worker(void *opaque) {
    for (int i = 0; i < 1000; i++) {
        img_arena_t *arena = img_arena_create(65);
        if (!arena)
            return opaque;
        img_queue_t *queue = img_queue_create(2);
        int failed = !queue || img_backing_reserved_bytes() <
                                   128 + sizeof(img_arena_t) + sizeof(img_queue_t) + 64;
        img_queue_destroy(queue);
        img_arena_destroy(arena);
        if (failed)
            return opaque;
    }
    return NULL;
}

static int test_concurrent_reservations(void) {
    stress_worker_t workers[4] = {0};
    for (size_t i = 0; i < 4; i++) {
        workers[i].work = reservation_worker;
        workers[i].context = &workers[i];
    }
    return run_stress_workers(workers, 4) || expect_backing("concurrent teardown", 0);
}

static void *caller_reservations(void *opaque) {
    img_engine_t *engine = opaque;
    img_ctx_t ctx = {0};
    const size_t caller_bytes = slab_bytes(128u * 1024u * 1024u, 4) + 1024u * 1024u +
                                sizeof(img_arena_t) + sizeof(img_api_thread_ctx_t) +
                                slab_bytes(256, 4);
    img_api_make_ctx(engine, &ctx);
    img_slab_pool_t *pool = ctx.local_pool;
    img_arena_t *arena = ctx.scratch_arena;
    if (!pool || !arena || expect_backing("caller setup", caller_bytes))
        return opaque;
    img_api_make_ctx(engine, &ctx);
    if (ctx.local_pool != pool || ctx.scratch_arena != arena ||
        expect_backing("caller reuse", caller_bytes))
        return opaque;
    // The pthread destructor owns the record, pool and arena after this return.
    return NULL;
}

static int test_caller_reservations(void) {
    img_engine_t engine = {.global_pool = img_slab_create(256, 64)};
    if (!engine.global_pool)
        return 1;
    int failed = 0;
#if defined(IMGENGINE_ALLOCATOR_FAILURE_TEST)
    img_ctx_t ctx = {0};
    fail_next(&fail_calloc);
    img_api_make_ctx(&engine, &ctx);
    failed =
        ctx.local_pool != engine.global_pool || ctx.scratch_arena ||
        atomic_load(&failed_calloc_charge) != slab_bytes(256, 4) + sizeof(img_api_thread_ctx_t) ||
        expect_backing("caller record rollback", slab_bytes(256, 4));
    img_api_release_thread_ctx();
    // Fail the caller slab bitmap after the context record was allocated.
    fail_calloc_on_call(1);
    img_api_make_ctx(&engine, &ctx);
    atomic_store_explicit(&fail_calloc_after, -1, memory_order_release);
    failed |= ctx.local_pool != engine.global_pool || ctx.scratch_arena != NULL ||
              expect_backing("caller setup rollback", slab_bytes(256, 4));
    img_api_release_thread_ctx();
#endif
    pthread_t thread;
    void *result = NULL;
    if (pthread_create(&thread, NULL, caller_reservations, &engine) != 0)
        failed = 1;
    else if (pthread_join(thread, &result) != 0)
        abort();
    failed |= result != NULL || expect_backing("caller exit", slab_bytes(256, 4));
    img_slab_destroy(engine.global_pool);
    return failed || expect_backing("engine pool teardown", 0);
}

static int test_slab_complete_blocks(void) {
    // Rounding 257 bytes and 65-byte blocks to cache lines gives 320 and 128.
    // Only two whole blocks can be borrowed, so reserve exactly 256 bytes.
    img_slab_pool_t *pool = img_slab_create(257, 65);
    if (!pool)
        return 1;

    int result = 1;
    if (pool->block_size != 128 || pool->block_count != 2 || pool->total_size != 256) {
        fprintf(stderr, "slab reservation must contain only complete blocks\n");
        goto done;
    }

    uint8_t *a = img_slab_alloc(pool);
    uint8_t *b = img_slab_alloc(pool);
    if (!a || !b || a == b || img_slab_alloc(pool))
        goto done;

    img_slab_free(pool, pool->memory + pool->total_size);
    img_slab_recycle(pool, a + 1);
    if (img_slab_alloc(pool))
        goto done;

    img_slab_free(pool, a);
    img_slab_recycle(pool, a);
    if (img_slab_alloc(pool) != a || img_slab_alloc(pool))
        goto done;
    img_slab_free(pool, a);
    img_slab_free(pool, b);
    result = 0;
done:
    img_slab_destroy(pool);
    return result;
}

static int test_slab_reuse_and_permitted_concurrency(void) {
    img_slab_pool_t *pool = img_slab_create(SLAB_BLOCKS * 64u, 64u);
    atomic_int in_use[SLAB_BLOCKS];
    atomic_int failures = 0;
    stress_worker_t workers[SLAB_THREADS];
    slab_thread_context_t context = {
        .pool = pool,
        .in_use = in_use,
        .failures = &failures,
    };

    if (!pool)
        return 1;
    for (size_t index = 0; index < SLAB_BLOCKS; index++)
        atomic_init(&in_use[index], 0);
    uint8_t *first = img_slab_alloc(pool);
    if (!first) {
        img_slab_destroy(pool);
        return 1;
    }
    img_slab_free(pool, first);
    if (img_slab_alloc(pool) != first) {
        fprintf(stderr, "slab did not reuse its most recently released block\n");
        img_slab_destroy(pool);
        return 1;
    }
    img_slab_free(pool, first);

    for (size_t index = 0; index < SLAB_THREADS; index++)
        workers[index] = (stress_worker_t){.work = slab_worker, .context = &context};

    int result = run_stress_workers(workers, SLAB_THREADS) ||
                 atomic_load_explicit(&failures, memory_order_acquire) != 0;
    img_slab_destroy(pool);
    return result;
}

static int test_arena_address_alignment(void) {
    // A valid 64-byte-aligned base that is deliberately 64 modulo 256.
    _Alignas(256) uint8_t storage[512];
    img_arena_t arena = {.base = storage + 64, .size = 256, .offset = 0};
    if (img_arena_alloc_aligned(&arena, 64, 256) != storage + 256 || arena.offset != 256) {
        fprintf(stderr, "over-aligned exact fit returned the wrong address or offset\n");
        return 1;
    }
    // A zero-length borrow at an aligned end is valid. A request that
    // needs more padding or any more storage must leave the end untouched.
    if (img_arena_alloc(&arena, 0) != arena.base + arena.size ||
        img_arena_alloc_aligned(&arena, 0, 256) != NULL ||
        img_arena_alloc_aligned(&arena, 1, 1) != NULL || arena.offset != arena.size)
        return 1;

    img_arena_reset(&arena);
    if (img_arena_alloc_aligned(&arena, 0, 0) || img_arena_alloc_aligned(&arena, 1, 3) ||
        img_arena_alloc_aligned(&arena, SIZE_MAX, 256) || img_arena_alloc(&arena, SIZE_MAX) ||
        arena.offset != 0)
        return 1;
    if (img_arena_alloc_aligned(&arena, 65, 256) != NULL || arena.offset != 0) {
        fprintf(stderr, "alignment padding must count toward capacity\n");
        return 1;
    }

    if (img_arena_alloc_aligned(&arena, 1, 1) != arena.base)
        return 1;
    void *next = img_arena_alloc(&arena, 1);
    if (!next || (uintptr_t)next % 16 != 0 || (uint8_t *)next <= arena.base ||
        arena.offset != (size_t)((uint8_t *)next - arena.base) + 64) {
        fprintf(stderr, "default allocation lost alignment or its rounded reservation\n");
        return 1;
    }
    return 0;
}

static int test_arena_reset_and_reuse(void) {
    img_arena_t *arena = img_arena_create(256);
    if (!arena)
        return 1;

    void *first = img_arena_alloc_aligned(arena, 32, 64);
    void *second = img_arena_alloc(arena, 64);
    if (!first || !second || img_arena_alloc(arena, 256)) {
        img_arena_destroy(arena);
        return 1;
    }
    img_arena_reset(arena);
    void *reused = img_arena_alloc_aligned(arena, 32, 64);
    int result = reused != first;
    img_arena_destroy(arena);
    return result;
}

static int test_queue_reservations(void) {
    img_mpmc_queue_t shared = {0};
    const size_t local_bytes = sizeof(img_queue_t) + 64; // Four pointers round up to one line.
    const size_t shared_bytes = 64;                      // Two cells share one allocation line.
    const size_t filler = SIZE_MAX - local_bytes - shared_bytes + 1;
    if (!img_backing_reserve(filler))
        return 1;

    img_queue_t *local = img_queue_create(2);
    int failed = !local || (uintptr_t)local % 64 || (uintptr_t)local->buffer % 64 ||
                 expect_backing("SPSC rounded storage", filler + local_bytes);
    if (!failed)
        failed = img_mpmc_init(&shared, 2) == 0 || shared.cells ||
                 expect_backing("MPMC overflow", filler + local_bytes);
    if (!img_backing_release(1))
        failed = 1;
    if (!failed)
        failed = img_mpmc_init(&shared, 2) != 0 || expect_backing("both exact fit", SIZE_MAX);

    img_queue_destroy(local);
    if (!failed) {
        img_queue_t *extra = img_queue_create(10);
        failed = extra != NULL || expect_backing("SPSC overflow", SIZE_MAX - local_bytes);
        img_queue_destroy(extra);
    }
    img_mpmc_destroy(&shared);
    img_mpmc_destroy(&shared);
    if (!img_backing_release(filler - 1))
        failed = 1;
    return failed || expect_backing("queue teardown", 0);
}

static int test_queue_boundaries_and_spsc_reuse(void) {
    img_mpmc_queue_t mpmc = {0};
    if (img_mpmc_init(&mpmc, SIZE_MAX) == 0) {
        fprintf(stderr, "unrepresentable MPMC capacity was accepted\n");
        img_mpmc_destroy(&mpmc);
        return 1;
    }
    img_mpmc_destroy(&mpmc);
    int values[3] = {1, 2, 3};
    if (img_mpmc_init(&mpmc, 1) != 0)
        return 1;
    int failed = mpmc.size != 2 || img_mpmc_push(&mpmc, &values[0]) != 0 ||
                 img_mpmc_push(&mpmc, &values[1]) != 0 || img_mpmc_push(&mpmc, &values[2]) == 0 ||
                 img_mpmc_pop(&mpmc) != &values[0] || img_mpmc_push(&mpmc, &values[2]) != 0 ||
                 img_mpmc_pop(&mpmc) != &values[1] || img_mpmc_pop(&mpmc) != &values[2] ||
                 img_mpmc_pop(&mpmc) != NULL;
    img_mpmc_destroy(&mpmc);
    if (failed || expect_backing("minimum MPMC teardown", 0))
        return 1;
    if (img_queue_create(31) != NULL)
        return 1;

    img_queue_t *queue = img_queue_create(2);
    if (!queue || !img_queue_push(queue, &values[0]) || !img_queue_push(queue, &values[1]) ||
        !img_queue_push(queue, &values[2]) || img_queue_push(queue, &values[0]) ||
        img_queue_pop(queue) != &values[0] || !img_queue_push(queue, &values[0]) ||
        img_queue_pop(queue) != &values[1] || img_queue_pop(queue) != &values[2] ||
        img_queue_pop(queue) != &values[0] || img_queue_pop(queue) != NULL) {
        img_queue_destroy(queue);
        return 1;
    }
    img_queue_destroy(queue);
    return 0;
}

static int test_mpmc_permitted_concurrency(void) {
    img_mpmc_queue_t queue = {0};
    atomic_int producers_done = 0;
    atomic_int completed = 0;
    atomic_int failures = 0;
    atomic_int seen[MPMC_PRODUCERS * MPMC_PER_PRODUCER];
    stress_worker_t workers[MPMC_PRODUCERS + MPMC_CONSUMERS];
    mpmc_thread_context_t contexts[MPMC_PRODUCERS + MPMC_CONSUMERS] = {0};

    if (img_mpmc_init(&queue, 64) != 0)
        return 1;
    for (size_t index = 0; index < sizeof(seen) / sizeof(seen[0]); index++)
        atomic_init(&seen[index], 0);
    for (int index = 0; index < MPMC_PRODUCERS + MPMC_CONSUMERS; index++) {
        contexts[index] = (mpmc_thread_context_t){
            .queue = &queue,
            .producers_done = &producers_done,
            .completed = &completed,
            .seen = seen,
            .failures = &failures,
            .producer_index = index,
        };
        workers[index] = (stress_worker_t){
            .work = index < MPMC_PRODUCERS ? mpmc_producer : mpmc_consumer,
            .context = &contexts[index],
        };
    }
    int result = run_stress_workers(workers, MPMC_PRODUCERS + MPMC_CONSUMERS) ||
                 atomic_load_explicit(&failures, memory_order_acquire) != 0 ||
                 atomic_load_explicit(&completed, memory_order_acquire) !=
                     MPMC_PRODUCERS * MPMC_PER_PRODUCER;
    for (size_t index = 0; !result && index < sizeof(seen) / sizeof(seen[0]); index++)
        result = atomic_load_explicit(&seen[index], memory_order_acquire) != 1;
    img_mpmc_destroy(&queue);
    return result;
}

static int test_allocation_failure_rollback(void) {
#if !defined(IMGENGINE_ALLOCATOR_FAILURE_TEST)
    return 0;
#else
    img_mpmc_queue_t mpmc = {0};

    fail_next(&fail_malloc);
    if (img_slab_create(256, 64) != NULL ||
        atomic_load(&failed_malloc_charge) != slab_bytes(256, 4) ||
        expect_backing("slab descriptor rollback", 0))
        return 1;
    fail_next(&fail_calloc);
    if (img_slab_create(256, 64) != NULL || expect_backing("bitmap rollback", 0))
        return 1;

    fail_next(&fail_malloc);
    if (img_arena_create(64) != NULL ||
        atomic_load(&failed_malloc_charge) != 64 + sizeof(img_arena_t) ||
        expect_backing("arena descriptor rollback", 0))
        return 1;
    atomic_store(&fail_aligned_after, 0);
    if (img_arena_create(64) != NULL)
        return 1;

    atomic_store(&fail_aligned_after, 0);
    if (img_queue_create(2) != NULL || expect_backing("SPSC allocation failure", 0))
        return 1;

    atomic_store(&fail_aligned_after, 0);
    if (img_mpmc_init(&mpmc, 4) == 0 || expect_backing("MPMC allocation failure", 0)) {
        img_mpmc_destroy(&mpmc);
        return 1;
    }
    img_mpmc_destroy(&mpmc);

    img_scheduler_t scheduler = {0};
    fail_next(&fail_calloc);
    if (img_scheduler_init(&scheduler, 2) == 0) {
        img_scheduler_destroy(&scheduler);
        return 1;
    }
    if (atomic_load(&failed_calloc_charge) != 2 * sizeof(img_worker_t) ||
        scheduler.lifecycle_initialized || scheduler.worker_count || scheduler.workers ||
        expect_backing("worker record rollback", 0))
        return 1;
    // Fail global storage, then each worker queue, including partial startup.
    for (int index = 0; index < 3; index++) {
        atomic_store(&fail_aligned_after, index);
        if (img_scheduler_init(&scheduler, 2) == 0) {
            img_scheduler_destroy(&scheduler);
            return 1;
        }
        if (atomic_load(&fail_aligned_after) != -1 || scheduler.workers || scheduler.worker_count ||
            scheduler.lifecycle_initialized || expect_backing("scheduler rollback", 0))
            return 1;
    }
    return 0;
#endif
}

static size_t scheduler_bytes(size_t workers) {
    const size_t local = sizeof(img_queue_t) + 1024 * sizeof(void *);
    return 1024 * sizeof(cell_t) + workers * (sizeof(img_worker_t) + local);
}

static int test_record_limits(void) {
    img_scheduler_t scheduler = {0};
    if (img_backing_calloc(0, 1) || img_backing_calloc(1, 0) || img_backing_calloc(SIZE_MAX, 2) ||
        img_scheduler_init(&scheduler, 0) == 0 || img_scheduler_init(&scheduler, 65) == 0 ||
        expect_backing("invalid records", 0))
        return 1;
    const size_t filler = SIZE_MAX - sizeof(img_template_registry_t);
    if (!img_backing_reserve(filler + 1) || img_template_registry_create() ||
        expect_backing("registry short by one", filler + 1) || !img_backing_release(1))
        return 1;
    img_template_registry_t *registry = img_template_registry_create();
    int failed = !registry || expect_backing("registry exact fit", SIZE_MAX);
    img_template_registry_destroy(registry);
    if (!img_backing_release(filler) || failed || expect_backing("registry teardown", 0))
        return 1;

    // The final local queue cannot fit. Roll back the array and every earlier
    // queue, then retry at exact fit with the same scheduler.
    for (uint32_t n = 1; n <= 64; ++n) {
        const size_t held = SIZE_MAX - scheduler_bytes(n);
        if (!img_backing_reserve(held + 1))
            return 1;
        if (img_scheduler_init(&scheduler, n) == 0 || scheduler.workers || scheduler.worker_count ||
            scheduler.lifecycle_initialized || expect_backing("partial queues", held + 1) ||
            !img_backing_release(1))
            return 1;
        if (img_scheduler_init(&scheduler, n) != 0)
            return 1;
        failed = expect_backing("scheduler exact fit", SIZE_MAX);
        img_scheduler_destroy(&scheduler);
        img_scheduler_destroy(&scheduler);
        if (!img_backing_release(held) || failed || expect_backing("scheduler teardown", 0))
            return 1;
    }
    return 0;
}

static int test_worker_cache_teardown(void) {
    img_slab_pool_t *pool = img_slab_create(128, 64);
    img_scheduler_t scheduler = {0};
    int failed = 1;
    if (!pool || img_scheduler_init(&scheduler, 1) != 0)
        goto done;
    img_render_cache_t *cache = &scheduler.workers[0].render_cache;
    cache->pool = pool;
    cache->scaled.data = img_slab_alloc(pool);
    cache->valid = cache->scaled.data != NULL;
    cache->canvas.buf.data = img_slab_alloc(pool);
    cache->final_valid = cache->canvas.buf.data != NULL;
    cache->layout_arena = img_arena_create(65);
    const size_t live = slab_bytes(128, 2) + scheduler_bytes(1) + 128 + sizeof(img_arena_t);
    if (!cache->valid || !cache->final_valid || !cache->layout_arena ||
        expect_backing("cached slab borrows and layout arena", live))
        goto done;
    img_scheduler_destroy(&scheduler);
    uint8_t *first = img_slab_alloc(pool);
    uint8_t *second = img_slab_alloc(pool);
    failed = !first || !second || first == second ||
             expect_backing("recycled cache blocks", slab_bytes(128, 2));
    img_slab_free(pool, first);
    img_slab_free(pool, second);
done:
    img_scheduler_destroy(&scheduler);
    img_slab_destroy(pool);
    return failed || expect_backing("cache teardown", 0);
}

static int test_repeated_lifecycle(void) {
    for (int iteration = 0; iteration < 50; iteration++) {
        img_slab_pool_t *pool = img_slab_create(256, 64);
        img_arena_t *arena = img_arena_create(128);
        img_scheduler_t scheduler = {0};
        if (!pool || !arena || img_scheduler_init(&scheduler, 1) != 0) {
            img_scheduler_destroy(&scheduler);
            img_arena_destroy(arena);
            img_slab_destroy(pool);
            return 1;
        }
        uint8_t *block = img_slab_alloc(pool);
        const size_t live = slab_bytes(256, 4) + 128 + sizeof(img_arena_t) + scheduler_bytes(1);
        if (!block || !img_arena_alloc(arena, 32) || expect_backing("scheduler live", live)) {
            img_scheduler_destroy(&scheduler);
            img_arena_destroy(arena);
            img_slab_destroy(pool);
            return 1;
        }
        img_slab_free(pool, block);
        img_scheduler_destroy(&scheduler);
        img_arena_destroy(arena);
        img_slab_destroy(pool);
    }
    return 0;
}

static int test_worker_stack_reservations(void) {
    img_scheduler_t scheduler = {0};
    img_ctx_t contexts[2] = {0};
    if (img_scheduler_init(&scheduler, 2) != 0)
        return 1;
    const size_t scheduler_charge = img_backing_reserved_bytes();
    img_worker_t *first = &scheduler.workers[0];
    img_worker_t *second = &scheduler.workers[1];
    first->ctx = &contexts[0];
    second->ctx = &contexts[1];
    int failed = 1;
    size_t filler = 0;
    if (img_worker_start(first) != 0)
        goto done;
    const size_t charge = first->stack_reservation;
    if (!charge || expect_backing("first worker", scheduler_charge + charge) ||
        img_worker_start(first) == 0 || charge > (SIZE_MAX - scheduler_charge) / 2)
        goto done;

    // Both workers inherit the same defaults. Leave the second one byte short.
    const size_t held = SIZE_MAX - scheduler_charge - 2 * charge + 1;
    if (!img_backing_reserve(held))
        goto done;
    filler = held;
    if (img_worker_start(second) == 0 || second->thread_started || second->stack_reservation ||
        atomic_load(&second->running) || expect_backing("stack overflow", SIZE_MAX - charge + 1))
        goto done;
    if (!img_backing_release(1))
        goto done;
    filler--;
    if (img_worker_start(second) != 0 || expect_backing("worker exact fit", SIZE_MAX))
        goto done;
    img_scheduler_close(&scheduler);
    img_worker_join(first);
    img_worker_join(first);
    failed = first->thread_started || first->stack_reservation ||
             expect_backing("one worker joined", SIZE_MAX - charge);
done:
    img_scheduler_destroy(&scheduler);
    if (filler && !img_backing_release(filler))
        return 1;
    return failed || expect_backing("worker teardown", 0);
}

static int test_engine_boot_rollback(void) {
    // Leave room for the global pool and registry but not the first queue.
    const size_t filler =
        SIZE_MAX - slab_bytes(512u * 1024u * 1024u, 16) - sizeof(img_template_registry_t);
    if (!img_backing_reserve(filler))
        return 1;
    img_engine_t *engine = img_api_init(1);
    int failed = engine || g_engine.global_pool || g_engine.user_data || g_task_queue.cells ||
                 g_engine.worker_count || expect_backing("failed engine boot", filler);
    if (engine)
        img_api_shutdown(engine);
    if (!img_backing_release(filler))
        return 1;
    return failed || expect_backing("boot rollback", 0);
}

static int test_worker_teardown_preserves_caller_slab_ownership(void) {
    img_scheduler_t scheduler = {0};
    img_ctx_t context = {0};
    img_slab_pool_t *pool = img_slab_create(256, 64);
    img_task_t task = {0};
    if (!pool || img_scheduler_init(&scheduler, 1) != 0) {
        img_scheduler_destroy(&scheduler);
        img_slab_destroy(pool);
        return 1;
    }
    uint8_t *block = img_slab_alloc(pool);
    img_worker_t *worker = &scheduler.workers[0];
    if (!block) {
        img_scheduler_destroy(&scheduler);
        img_slab_destroy(pool);
        return 1;
    }
    worker->ctx = &context;
    if (img_worker_start(worker) != 0) {
        img_slab_free(pool, block);
        img_scheduler_destroy(&scheduler);
        img_slab_destroy(pool);
        return 1;
    }

    task.kind = IMG_TASK_KIND_PIPELINE;
    task.payload.pipeline.buffer = (img_buffer_t *)block;
    task.payload.pipeline.pipeline = NULL;
    if (img_scheduler_submit(&scheduler, &task) != 0) {
        img_slab_free(pool, block);
        img_scheduler_destroy(&scheduler);
        img_slab_destroy(pool);
        return 1;
    }
    img_scheduler_destroy(&scheduler);
    if (atomic_load_explicit(&task.state, memory_order_acquire) != IMG_TASK_DONE ||
        img_runtime_wait_task(&task) != IMG_ERR_SECURITY) {
        img_slab_free(pool, block);
        img_slab_destroy(pool);
        return 1;
    }
    block[0] = 0xC2;
    img_slab_free(pool, block);
    img_slab_destroy(pool);
    return 0;
}

int main(void) {
    int failures = test_reservation_observations() || test_public_output_reservations() ||
                   test_concurrent_output_release() || test_backing_limits() ||
                   test_backing_lifetime() || test_concurrent_reservations() ||
                   test_caller_reservations() || test_slab_complete_blocks() ||
                   test_arena_address_alignment() || test_slab_reuse_and_permitted_concurrency() ||
                   test_arena_reset_and_reuse() || test_queue_reservations() ||
                   test_queue_boundaries_and_spsc_reuse() || test_mpmc_permitted_concurrency() ||
                   test_allocation_failure_rollback() || expect_backing("allocation rollback", 0) ||
                   test_record_limits() || test_worker_cache_teardown() ||
                   test_repeated_lifecycle() ||
                   test_worker_teardown_preserves_caller_slab_ownership() ||
                   test_worker_stack_reservations() || test_engine_boot_rollback() ||
                   expect_backing("suite end", 0) || img_backing_peak_bytes() != SIZE_MAX;
    if (failures)
        return 1;
    puts("[allocator-queue] ownership, reuse, and permitted concurrency passed");
    return 0;
}
