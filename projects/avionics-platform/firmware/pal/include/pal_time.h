#ifndef PAL_TIME_H
#define PAL_TIME_H

#include <stdint.h>
#include "pal_status.h"

typedef uint64_t pal_time_us_t;

typedef struct {
    pal_time_us_t (*now_us)(void *context);
    pal_status_t (*sleep_us)(void *context, pal_time_us_t duration_us);
    void *context;
} pal_time_ops_t;

#endif
