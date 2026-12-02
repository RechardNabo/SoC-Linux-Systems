#include <stdio.h>
#include "pal_a429.h"
#include "pal_status.h"
#include "pal_time.h"
#include "pal_uart.h"

int main(void)
{
    pal_time_ops_t time_ops = { 0, 0, 0 };
    pal_uart_ops_t uart_ops = { 0, 0, 0, 0 };
    pal_a429_ops_t a429_ops = { 0, 0, 0, 0 };

    if ((sizeof(time_ops) == 0U) || (sizeof(uart_ops) == 0U) ||
        (sizeof(a429_ops) == 0U)) {
        return 1;
    }
    if (PAL_STATUS_OK != 0) {
        return 1;
    }
    printf("test_pal_headers: PAL headers compile\n");
    return 0;
}
