#pragma once
#include <stdbool.h>
#include <stddef.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "uart_hw.h"

#ifdef __cplusplus
extern "C" {
#endif

void uart_service_init(void);
void uart_service_send(const char *data);
bool uart_service_receive_line(char *buf, size_t len, int timeout_ms);

#ifdef __cplusplus
}
#endif
