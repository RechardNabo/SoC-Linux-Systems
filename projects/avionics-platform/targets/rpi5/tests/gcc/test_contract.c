/**
 * @file    test_contract.c
 * @brief   Host unit tests: test contract.
 * @project rpi5 target lab
 * @date    2026-12-02
 *
 * @details This module keeps portable logic separate from hardware access.
 */
#include <assert.h>
#include "rpi5_driver_request.h"
int main(void) {
    assert(rpi5_driver_request_valid(1U, 0U));
    assert(rpi5_driver_request_valid(4U, RPI5_DRIVER_MAX_PAYLOAD));
    assert(!rpi5_driver_request_valid(0U, 1U));
    assert(!rpi5_driver_request_valid(5U, 1U));
    assert(!rpi5_driver_request_valid(1U, RPI5_DRIVER_MAX_PAYLOAD + 1U));
    return 0;
}
