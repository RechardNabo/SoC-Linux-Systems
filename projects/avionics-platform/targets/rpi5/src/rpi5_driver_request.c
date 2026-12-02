/**
 * @file    rpi5_driver_request.c
 * @brief   Portable target contract: rpi5 driver request.
 * @project rpi5 target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include "rpi5_driver_request.h"
bool rpi5_driver_request_valid(uint16_t command, size_t payload_length) {
    if ((command < 1U) || (command > 4U)) {
        return false;
    }
    return payload_length <= RPI5_DRIVER_MAX_PAYLOAD;
}
