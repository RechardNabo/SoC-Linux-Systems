#include "unity.h"
#include "ring_buffer.h"

void setUp(void) {}
void tearDown(void) {}

void test_preserves_fifo_order_across_wraparound(void)
{
    ring_buffer_t buffer;
    uint8_t storage[2];
    uint8_t value = 0U;

    TEST_ASSERT_EQUAL(RING_BUFFER_OK, ring_buffer_init(&buffer, storage, sizeof(storage)));
    TEST_ASSERT_EQUAL(RING_BUFFER_OK, ring_buffer_push(&buffer, 0x11U));
    TEST_ASSERT_EQUAL(RING_BUFFER_OK, ring_buffer_push(&buffer, 0x22U));
    TEST_ASSERT_EQUAL(RING_BUFFER_FULL, ring_buffer_push(&buffer, 0x33U));
    TEST_ASSERT_EQUAL(RING_BUFFER_OK, ring_buffer_pop(&buffer, &value));
    TEST_ASSERT_EQUAL_UINT8(0x11U, value);
    TEST_ASSERT_EQUAL(RING_BUFFER_OK, ring_buffer_push(&buffer, 0x33U));
    TEST_ASSERT_EQUAL(RING_BUFFER_OK, ring_buffer_pop(&buffer, &value));
    TEST_ASSERT_EQUAL_UINT8(0x22U, value);
}

void test_rejects_null_storage_and_null_pop_output(void)
{
    ring_buffer_t buffer;
    uint8_t storage[2];

    TEST_ASSERT_EQUAL(RING_BUFFER_INVALID_ARG, ring_buffer_init(&buffer, 0, sizeof(storage)));
    TEST_ASSERT_EQUAL(RING_BUFFER_OK, ring_buffer_init(&buffer, storage, sizeof(storage)));
    TEST_ASSERT_EQUAL(RING_BUFFER_INVALID_ARG, ring_buffer_pop(&buffer, 0));
}
