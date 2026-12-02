/**
 * @file    bpi_boot_region.h
 * @brief   Portable target contract: bpi boot region.
 * @project bpi-m5 target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#ifndef BPI_BOOT_REGION_H
#define BPI_BOOT_REGION_H
#include <stdbool.h>
#include <stdint.h>
/**
 * @brief Bpi boot region valid.
 * @param ram_start Input or state parameter.
 * @param ram_size Input or state parameter.
 * @param image_start Input or state parameter.
 * @param image_size Input or state parameter.
 * @param entry Input or state parameter.
 * @return Status or validated result.
 * @note Pure logic; no peripheral access or blocking calls.
 */
bool bpi_boot_region_valid(uint64_t ram_start, uint64_t ram_size, uint64_t image_start,
                           uint64_t image_size, uint64_t entry);
#endif
