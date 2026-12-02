/**
 * @file    test_contract.c
 * @brief   Host unit tests: test contract.
 * @project bpi-m5 target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include <assert.h>
#include <stdint.h>
#include "bpi_boot_region.h"
int main(void) {
    assert(bpi_boot_region_valid(0x40000000U, 0x10000000U, 0x41000000U, 0x2000U, 0x41000020U));
    assert(!bpi_boot_region_valid(0x40000000U, 0x10000000U, 0x3ffff000U, 0x2000U, 0x3ffff020U));
    assert(!bpi_boot_region_valid(0x40000000U, 0x10000000U, 0x41000000U, 0x2000U, 0x41002000U));
    assert(!bpi_boot_region_valid(UINT64_MAX - 0x10U, 0x40U, 0x41000000U, 0x2000U, 0x41000020U));
    return 0;
}
