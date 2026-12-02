#include "ring_buffer.h"

static bool ring_buffer_valid(const ring_buffer_t *buffer)
{
    return (buffer != 0) && (buffer->storage != 0) && (buffer->capacity != 0U) &&
           (buffer->count <= buffer->capacity) &&
           (buffer->head < buffer->capacity) &&
           (buffer->tail < buffer->capacity);
}

ring_buffer_status_t ring_buffer_init(ring_buffer_t *buffer, uint8_t *storage,
                                      size_t capacity)
{
    if ((buffer == 0) || (storage == 0) || (capacity == 0U)) {
        return RING_BUFFER_INVALID_ARG;
    }

    buffer->storage = storage;
    buffer->capacity = capacity;
    buffer->head = 0U;
    buffer->tail = 0U;
    buffer->count = 0U;
    return RING_BUFFER_OK;
}

ring_buffer_status_t ring_buffer_reset(ring_buffer_t *buffer)
{
    if (!ring_buffer_valid(buffer)) {
        return RING_BUFFER_INVALID_ARG;
    }

    buffer->head = 0U;
    buffer->tail = 0U;
    buffer->count = 0U;
    return RING_BUFFER_OK;
}

ring_buffer_status_t ring_buffer_push(ring_buffer_t *buffer, uint8_t value)
{
    if (!ring_buffer_valid(buffer)) {
        return RING_BUFFER_INVALID_ARG;
    }
    if (buffer->count == buffer->capacity) {
        return RING_BUFFER_FULL;
    }

    buffer->storage[buffer->head] = value;
    buffer->head = (buffer->head + 1U) % buffer->capacity;
    buffer->count++;
    return RING_BUFFER_OK;
}

ring_buffer_status_t ring_buffer_pop(ring_buffer_t *buffer, uint8_t *value_out)
{
    if (!ring_buffer_valid(buffer) || (value_out == 0)) {
        return RING_BUFFER_INVALID_ARG;
    }
    if (buffer->count == 0U) {
        return RING_BUFFER_EMPTY;
    }

    *value_out = buffer->storage[buffer->tail];
    buffer->tail = (buffer->tail + 1U) % buffer->capacity;
    buffer->count--;
    return RING_BUFFER_OK;
}

size_t ring_buffer_count(const ring_buffer_t *buffer)
{
    if (!ring_buffer_valid(buffer)) {
        return 0U;
    }
    return buffer->count;
}

size_t ring_buffer_remaining(const ring_buffer_t *buffer)
{
    if (!ring_buffer_valid(buffer)) {
        return 0U;
    }
    return buffer->capacity - buffer->count;
}

bool ring_buffer_is_empty(const ring_buffer_t *buffer)
{
    return ring_buffer_count(buffer) == 0U;
}

bool ring_buffer_is_full(const ring_buffer_t *buffer)
{
    return ring_buffer_valid(buffer) && (buffer->count == buffer->capacity);
}
