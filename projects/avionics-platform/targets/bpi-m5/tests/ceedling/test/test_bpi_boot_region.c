/**
 * @file    test_bpi_boot_region.c
 * @brief   Host unit tests: test bpi boot region.
 * @project tests target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include "unity.h"
#include "bpi_boot_region.h"
void setUp(void) {}
void tearDown(void) {}
void test_accepts_image_and_entry_inside_ram_region(void) {
    TEST_ASSERT_TRUE(
        bpi_boot_region_valid(0x40000000U, 0x10000000U, 0x41000000U, 0x2000U, 0x41000020U));
}
void test_rejects_outside_image_entry_or_address_overflow(void) {
    TEST_ASSERT_FALSE(
        bpi_boot_region_valid(0x40000000U, 0x10000000U, 0x41000000U, 0x2000U, 0x41002000U));
    TEST_ASSERT_FALSE(
        bpi_boot_region_valid(UINT64_MAX - 0x10U, 0x40U, 0x41000000U, 0x2000U, 0x41000020U));
}
