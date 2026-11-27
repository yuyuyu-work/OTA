#include "esp_err.h"
#include "esp_bt_main.h"

void bt_stack_init(void)
{
    esp_err_t ret;

    ret = esp_bluedroid_init();
    ESP_ERROR_CHECK(ret);

    ret = esp_bluedroid_enable();
    ESP_ERROR_CHECK(ret);
}
