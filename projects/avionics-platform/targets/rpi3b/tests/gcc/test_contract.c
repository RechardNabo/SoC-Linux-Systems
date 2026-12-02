/**
 * @file    test_contract.c
 * @brief   Host unit tests: test contract.
 * @project rpi3b target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include <assert.h>
#include <stdint.h>
#include "rpi3_boot_layout.h"
int main(void) {
    assert(rpi3_boot_layout_valid(0x80000U, 0x10000U, 0x90000U, 0x1000U));
    assert(!rpi3_boot_layout_valid(0x80000U, 0x10000U, 0x88000U, 0x1000U));
    assert(!rpi3_boot_layout_valid(UINT64_MAX - 7U, 16U, 0x90000U, 0x1000U));
    assert(!rpi3_boot_layout_valid(0x80001U, 0x100U, 0x90000U, 0x1000U));
    return 0;
}
