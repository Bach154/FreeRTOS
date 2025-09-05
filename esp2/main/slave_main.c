#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "uart_service.h"
#include "esp_log.h"

static const char *TAG = "SLAVE_APP";

static void uart_receiver_task(void *pv) {
    (void)pv;
    char buf[128];
    while (1) {
        if (uart_service_receive_line(buf, sizeof(buf), 2000)) {
            ESP_LOGI(TAG, "Received: %s", buf);
        } else {
            // timeout, continue loop
        }
    }
}

void app_main(void) {
    uart_service_init();
    xTaskCreate(uart_receiver_task, "uart_receiver_task", 4096, NULL, 5, NULL);
}
