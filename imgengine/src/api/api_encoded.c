// ./src/api/api_encoded.c
#include "api/v1/img_api.h"
#include "api/api_internal.h"
#include "memory/reservation_internal.h"
#include "runtime/job_exec.h"

#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>

void img_api_release_raw_buffer(img_engine_t *engine, img_buffer_t *buf) {
    img_runtime_release_raw_buffer(engine, buf);
}

void img_encoded_free(uint8_t *ptr) {
    if (ptr)
        free(ptr);
}

// Public output descriptors are caller-writable and may outlive the engine.
// Keep the charge with the allocation identity, independent of descriptor size.
typedef struct output_record {
    uint8_t *data;
    size_t bytes;
    struct output_record *next;
} output_record_t;

// A prime bucket count distributes even page-aligned buffers. No live-output cap.
enum { OUTPUT_BUCKETS = 257 };
static output_record_t *outputs[OUTPUT_BUCKETS];
static pthread_mutex_t output_lock = PTHREAD_MUTEX_INITIALIZER;

static output_record_t **output_slot(uint8_t *data) {
    output_record_t **slot = &outputs[(uintptr_t)data % OUTPUT_BUCKETS];
    while (*slot && (*slot)->data != data)
        slot = &(*slot)->next;
    return slot;
}

bool img_public_output_track(uint8_t *data, size_t bytes) {
    if (!data || !bytes || !img_backing_reserve(bytes))
        return false;

    output_record_t *record = malloc(sizeof(*record));
    if (!record) {
        img_backing_release(bytes);
        return false;
    }
    *record = (output_record_t){.data = data, .bytes = bytes};

    pthread_mutex_lock(&output_lock);
    output_record_t **slot = output_slot(data);
    bool inserted = !*slot;
    if (inserted)
        *slot = record;
    pthread_mutex_unlock(&output_lock);

    if (!inserted) {
        free(record);
        img_backing_release(bytes);
    }
    return inserted;
}

void img_public_output_release(uint8_t *data) {
    if (!data)
        return;

    pthread_mutex_lock(&output_lock);
    output_record_t **slot = output_slot(data);
    output_record_t *record = *slot;
    if (record)
        *slot = record->next;
    pthread_mutex_unlock(&output_lock);

    if (record) {
        img_encoded_free(data);
        img_backing_release(record->bytes);
        free(record);
    }
}
