/**
 * @file    test_rpi5_driver_request.c
 * @brief   Host unit tests: test rpi5 driver request.
 * @project tests target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include "unity.h"
#include "rpi5_driver_request.h"
void setUp(void) {}
void tearDown(void) {}
void test_accepts_supported_commands_with_bounded_payload(void) {
    TEST_ASSERT_TRUE(rpi5_driver_request_valid(1U, 0U));
    TEST_ASSERT_TRUE(rpi5_driver_request_valid(4U, RPI5_DRIVER_MAX_PAYLOAD));
}
void test_rejects_unknown_commands_and_oversized_payload(void) {
    TEST_ASSERT_FALSE(rpi5_driver_request_valid(0U, 1U));
    TEST_ASSERT_FALSE(rpi5_driver_request_valid(5U, 1U));
    TEST_ASSERT_FALSE(rpi5_driver_request_valid(1U, RPI5_DRIVER_MAX_PAYLOAD + 1U));
}
