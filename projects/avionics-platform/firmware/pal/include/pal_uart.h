#ifndef PAL_UART_H
#define PAL_UART_H

#include <stddef.h>
#include <stdint.h>
#include "pal_status.h"

typedef struct {
    pal_status_t (*write)(void *context, const uint8_t *data, size_t length,
                          size_t *written_out);
    pal_status_t (*read)(void *context, uint8_t *data, size_t capacity,
                         size_t *read_out);
    pal_status_t (*flush)(void *context);
    void *context;
} pal_uart_ops_t;

#endif
