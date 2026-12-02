/**
 * @file    rpi3_boot_layout.h
 * @brief   Portable target contract: rpi3 boot layout.
 * @project rpi3b target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#ifndef RPI3_BOOT_LAYOUT_H
#define RPI3_BOOT_LAYOUT_H
#include <stdbool.h>
#include <stdint.h>
/**
 * @brief Rpi3 boot layout valid.
 * @param image_start Input or state parameter.
 * @param image_size Input or state parameter.
 * @param stack_start Input or state parameter.
 * @param stack_size Input or state parameter.
 * @return Status or validated result.
 * @note Pure logic; no peripheral access or blocking calls.
 */
bool rpi3_boot_layout_valid(uint64_t image_start, uint64_t image_size, uint64_t stack_start,
                            uint64_t stack_size);
#endif
