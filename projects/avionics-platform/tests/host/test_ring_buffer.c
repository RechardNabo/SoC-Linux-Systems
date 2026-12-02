#include <stdio.h>
#include "ring_buffer.h"

static unsigned int failures = 0U;

#define CHECK(condition) do { \
    if (!(condition)) { \
        failures++; \
        printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); \
    } \
} while (0)

static void test_init_rejects_invalid_arguments(void)
{
    /* TEST-RB-001: construction input validation. */
    ring_buffer_t buffer;
    uint8_t storage[4];

    CHECK(ring_buffer_init(0, storage, sizeof(storage)) == RING_BUFFER_INVALID_ARG);
    CHECK(ring_buffer_init(&buffer, 0, sizeof(storage)) == RING_BUFFER_INVALID_ARG);
    CHECK(ring_buffer_init(&buffer, storage, 0U) == RING_BUFFER_INVALID_ARG);
    CHECK(ring_buffer_init(&buffer, storage, sizeof(storage)) == RING_BUFFER_OK);
    CHECK(ring_buffer_is_empty(&buffer));
    CHECK(ring_buffer_reset(0) == RING_BUFFER_INVALID_ARG);
}

static void test_fifo_order_and_wraparound(void)
{
    /* TEST-RB-002: FIFO order, wraparound, full and empty handling. */
    ring_buffer_t buffer;
    uint8_t storage[3];
    uint8_t value = 0U;

    CHECK(ring_buffer_init(&buffer, storage, sizeof(storage)) == RING_BUFFER_OK);
    CHECK(ring_buffer_push(&buffer, 10U) == RING_BUFFER_OK);
    CHECK(ring_buffer_push(&buffer, 11U) == RING_BUFFER_OK);
    CHECK(ring_buffer_push(&buffer, 12U) == RING_BUFFER_OK);
    CHECK(ring_buffer_is_full(&buffer));
    CHECK(ring_buffer_push(&buffer, 13U) == RING_BUFFER_FULL);

    CHECK(ring_buffer_pop(&buffer, &value) == RING_BUFFER_OK);
    CHECK(value == 10U);
    CHECK(ring_buffer_push(&buffer, 13U) == RING_BUFFER_OK);

    CHECK(ring_buffer_pop(&buffer, &value) == RING_BUFFER_OK);
    CHECK(value == 11U);
    CHECK(ring_buffer_pop(&buffer, &value) == RING_BUFFER_OK);
    CHECK(value == 12U);
    CHECK(ring_buffer_pop(&buffer, &value) == RING_BUFFER_OK);
    CHECK(value == 13U);
    CHECK(ring_buffer_is_empty(&buffer));
    CHECK(ring_buffer_pop(&buffer, &value) == RING_BUFFER_EMPTY);
}

static void test_count_remaining_and_reset(void)
{
    /* TEST-RB-003: count, remaining capacity and reset. */
    ring_buffer_t buffer;
    uint8_t storage[4];

    CHECK(ring_buffer_init(&buffer, storage, sizeof(storage)) == RING_BUFFER_OK);
    CHECK(ring_buffer_remaining(&buffer) == 4U);
    CHECK(ring_buffer_push(&buffer, 1U) == RING_BUFFER_OK);
    CHECK(ring_buffer_push(&buffer, 2U) == RING_BUFFER_OK);
    CHECK(ring_buffer_count(&buffer) == 2U);
    CHECK(ring_buffer_remaining(&buffer) == 2U);
    CHECK(ring_buffer_reset(&buffer) == RING_BUFFER_OK);
    CHECK(ring_buffer_count(&buffer) == 0U);
    CHECK(ring_buffer_remaining(&buffer) == 4U);
}

int main(void)
{
    test_init_rejects_invalid_arguments();
    test_fifo_order_and_wraparound();
    test_count_remaining_and_reset();

    if (failures != 0U) {
        printf("test_ring_buffer: %u failure(s)\n", failures);
        return 1;
    }
    printf("test_ring_buffer: 3 tests passed\n");
    return 0;
}
