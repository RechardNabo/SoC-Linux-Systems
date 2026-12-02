#ifndef PAL_STATUS_H
#define PAL_STATUS_H

typedef enum {
    PAL_STATUS_OK = 0,
    PAL_STATUS_INVALID_ARG = -1,
    PAL_STATUS_BUSY = -2,
    PAL_STATUS_TIMEOUT = -3,
    PAL_STATUS_IO_ERROR = -4,
    PAL_STATUS_UNSUPPORTED = -5
} pal_status_t;

#endif
