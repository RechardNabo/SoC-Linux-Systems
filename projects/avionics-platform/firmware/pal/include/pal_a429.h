#ifndef PAL_A429_H
#define PAL_A429_H

#include <stddef.h>
#include <stdint.h>
#include "pal_status.h"

typedef struct {
    pal_status_t (*transmit)(void *context, uint32_t word);
    pal_status_t (*receive)(void *context, uint32_t *word_out);
    pal_status_t (*set_label_filter)(void *context, const uint8_t *labels,
                                     size_t label_count);
    void *context;
} pal_a429_ops_t;

#endif
