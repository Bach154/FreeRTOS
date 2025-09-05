#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ds1307_service.h"
#include "uart_service.h"
#include "esp_log.h"

static const char *TAG = "MASTER_APP";

static void rtc_sender_task(void *pv) {
    (void)pv;
    char buf[64];
    while (1) {
        if (ds1307_service_get_time_string(buf, sizeof(buf))) {
            uart_service_send(buf);                   // buf đã có '\n'
            ESP_LOGI(TAG, "Sent: %s", buf);
        } else {
            ESP_LOGW(TAG, "Failed to read DS1307");
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void app_main(void) {
    ds1307_service_init();
    uart_service_init();
    xTaskCreate(rtc_sender_task, "rtc_sender_task", 4096, NULL, 5, NULL);
}
