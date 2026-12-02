/**
 * @file    rpi5_driver_request.h
 * @brief   Portable target contract: rpi5 driver request.
 * @project rpi5 target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#ifndef RPI5_DRIVER_REQUEST_H
#define RPI5_DRIVER_REQUEST_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define RPI5_DRIVER_MAX_PAYLOAD 64U
/**
 * @brief Rpi5 driver request valid.
 * @param command Input or state parameter.
 * @param payload_length Input or state parameter.
 * @return Status or validated result.
 * @note Pure logic; no peripheral access or blocking calls.
 */
bool rpi5_driver_request_valid(uint16_t command, size_t payload_length);
#endif
