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
// A prime bucket count distributes even page-aligned buffers. No live-output cap.
enum { OUTPUT_BUCKETS = 257 };
static img_output_record_t *outputs[OUTPUT_BUCKETS];
static pthread_mutex_t output_lock = PTHREAD_MUTEX_INITIALIZER;

static img_output_record_t **output_slot(uint8_t *data) {
    img_output_record_t **slot = &outputs[(uintptr_t)data % OUTPUT_BUCKETS];
    while (*slot && (*slot)->data != data)
        slot = &(*slot)->next;
    return slot;
}

bool img_public_output_track(uint8_t *data, size_t bytes, size_t capacity) {
    const size_t allocation = capacity ? capacity : bytes;
    if (!data || !bytes || allocation < bytes ||
        allocation > SIZE_MAX - sizeof(img_output_record_t))
        return false;
    const size_t charge = allocation + sizeof(img_output_record_t);
    const size_t additional = charge - capacity;
    if (!img_backing_reserve(additional))
        return false;

    img_output_record_t *record = malloc(sizeof(*record));
    if (!record) {
        img_backing_release(additional);
        return false;
    }
    *record = (img_output_record_t){.data = data, .charge = charge};

    pthread_mutex_lock(&output_lock);
    img_output_record_t **slot = output_slot(data);
    bool inserted = !*slot;
    if (inserted)
        *slot = record;
    pthread_mutex_unlock(&output_lock);

    if (!inserted) {
        free(record);
        img_backing_release(additional);
    }
    return inserted;
}

void img_public_output_release(uint8_t *data) {
    if (!data)
        return;

    pthread_mutex_lock(&output_lock);
    img_output_record_t **slot = output_slot(data);
    img_output_record_t *record = *slot;
    if (record)
        *slot = record->next;
    pthread_mutex_unlock(&output_lock);

    if (record) {
        const size_t charge = record->charge;
        img_encoded_free(data);
        free(record);
        img_backing_release(charge);
    }
}
