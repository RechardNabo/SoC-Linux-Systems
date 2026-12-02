#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    RING_BUFFER_OK = 0,
    RING_BUFFER_INVALID_ARG = -1,
    RING_BUFFER_FULL = -2,
    RING_BUFFER_EMPTY = -3
} ring_buffer_status_t;

typedef struct {
    uint8_t *storage;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} ring_buffer_t;

ring_buffer_status_t ring_buffer_init(ring_buffer_t *buffer, uint8_t *storage,
                                      size_t capacity);
ring_buffer_status_t ring_buffer_reset(ring_buffer_t *buffer);
ring_buffer_status_t ring_buffer_push(ring_buffer_t *buffer, uint8_t value);
ring_buffer_status_t ring_buffer_pop(ring_buffer_t *buffer, uint8_t *value_out);
size_t ring_buffer_count(const ring_buffer_t *buffer);
size_t ring_buffer_remaining(const ring_buffer_t *buffer);
bool ring_buffer_is_empty(const ring_buffer_t *buffer);
bool ring_buffer_is_full(const ring_buffer_t *buffer);

#endif
