/**
 * @file    rpi3_boot_layout.c
 * @brief   Portable target contract: rpi3 boot layout.
 * @project rpi3b target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include "rpi3_boot_layout.h"
#include <stdint.h>
bool rpi3_boot_layout_valid(uint64_t image_start, uint64_t image_size, uint64_t stack_start,
                            uint64_t stack_size) {
    uint64_t image_end;
    uint64_t stack_end;
    if ((image_size == 0U) || (stack_size == 0U)) {
        return false;
    }
    if (((image_start & UINT64_C(3)) != 0U) || ((stack_start & UINT64_C(15)) != 0U)) {
        return false;
    }
    image_end = image_start + image_size;
    stack_end = stack_start + stack_size;
    if ((image_end < image_start) || (stack_end < stack_start)) {
        return false;
    }
    return (image_end <= stack_start) || (stack_end <= image_start);
}
