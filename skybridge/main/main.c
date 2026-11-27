#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "board.h"
#include "runloop.h"
#include "com_uart.h"
#include "bt_main.h"
#include "main.h"

#define LOG_TAG "MAIN"

static int _log_vprintf(const char *fmt, va_list args)
{
    int ret;
    char log_buf[256];

    ret = vprintf(fmt, args);
    vsnprintf(log_buf, sizeof(log_buf), fmt, args);

    extern void svc_trace_local_notify(uint8_t *data, uint16_t length);
    svc_trace_local_notify((uint8_t *)log_buf, strlen(log_buf));

    return ret;
}

static void application_init(void)
{
    extern void prf_ctrl_init(void);
    extern void prf_trace_init(void);
    extern void prf_ota_init(void);

    prf_ctrl_init();
    prf_trace_init();
    prf_ota_init();
}

int app_main(void)
{
    board_init();

    com_uart_init();

    bt_main_init();

    esp_log_set_vprintf(_log_vprintf);

    runloop_init();
    application_init();

    // vTaskDelay(pdMS_TO_TICKS(5000));
    // extern void test_start_dfu(void);
    // test_start_dfu();

    return 0;
}
