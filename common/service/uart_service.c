#include "uart_service.h"
#include <string.h>

static SemaphoreHandle_t uart_mutex = NULL;

void uart_service_init(void) {
    uart_hw_init();
    if (!uart_mutex) uart_mutex = xSemaphoreCreateMutex();
}

void uart_service_send(const char *data) {
    if (!data) return;
    if (uart_mutex && xSemaphoreTake(uart_mutex, portMAX_DELAY) == pdTRUE) {
        uart_hw_write((const uint8_t *)data, strlen(data), portMAX_DELAY);
        xSemaphoreGive(uart_mutex);
    } else {
        uart_hw_write((const uint8_t *)data, strlen(data), portMAX_DELAY);
    }
}

bool uart_service_receive_line(char *buf, size_t len, int timeout_ms) {
    if (!buf || len < 2) return false;
    size_t idx = 0;
    TickType_t remain = pdMS_TO_TICKS(timeout_ms);
    const TickType_t slice = pdMS_TO_TICKS(20);
    while (remain > 0) {
        uint8_t ch;
        int n = uart_hw_read(&ch, 1, (remain > slice ? slice : remain));
        if (n > 0) {
            if (ch == '\n') { buf[idx] = 0; return true; }
            if (idx < len - 1) { buf[idx++] = (char)ch; }
        }
        if (remain > slice) remain -= slice; else break;
    } 
    if (idx > 0) { buf[idx] = 0; return true; }
    return false;
}
