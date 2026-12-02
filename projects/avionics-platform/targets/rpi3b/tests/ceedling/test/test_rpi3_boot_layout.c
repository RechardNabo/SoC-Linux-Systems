/**
 * @file    test_rpi3_boot_layout.c
 * @brief   Host unit tests: test rpi3 boot layout.
 * @project tests target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include "unity.h"
#include "rpi3_boot_layout.h"
void setUp(void) {}
void tearDown(void) {}
void test_accepts_aligned_non_overlapping_image_and_stack(void) {
    TEST_ASSERT_TRUE(rpi3_boot_layout_valid(0x80000U, 0x10000U, 0x90000U, 0x1000U));
}
void test_rejects_overlap_misalignment_and_address_overflow(void) {
    TEST_ASSERT_FALSE(rpi3_boot_layout_valid(0x80000U, 0x10000U, 0x88000U, 0x1000U));
    TEST_ASSERT_FALSE(rpi3_boot_layout_valid(0x80001U, 0x100U, 0x90000U, 0x1000U));
    TEST_ASSERT_FALSE(rpi3_boot_layout_valid(UINT64_MAX - 7U, 16U, 0x90000U, 0x1000U));
}
