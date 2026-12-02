/**
 * @file    bpi_boot_region.c
 * @brief   Portable target contract: bpi boot region.
 * @project bpi-m5 target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include "bpi_boot_region.h"
#include <stdint.h>
bool bpi_boot_region_valid(uint64_t ram_start, uint64_t ram_size, uint64_t image_start,
                           uint64_t image_size, uint64_t entry) {
    uint64_t ram_end;
    uint64_t image_end;
    if ((ram_size == 0U) || (image_size == 0U)) {
        return false;
    }
    if ((image_start & UINT64_C(3)) != 0U || (entry & UINT64_C(3)) != 0U) {
        return false;
    }
    ram_end = ram_start + ram_size;
    image_end = image_start + image_size;
    if ((ram_end < ram_start) || (image_end < image_start)) {
        return false;
    }
    if ((image_start < ram_start) || (image_end > ram_end)) {
        return false;
    }
    return (entry >= image_start) && (entry < image_end);
}
