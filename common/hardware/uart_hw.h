#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"

#ifdef __cplusplus
extern "C" {
#endif

// >>> Hardware configuration for UART2
#define UART_PORT        UART_NUM_2
#define UART_TX_PIN      17
#define UART_RX_PIN      16
#define UART_BUF_SIZE    1024
#define UART_RX_ITEM_MAX 256

void uart_hw_init(void);
int  uart_hw_read(uint8_t *buf, size_t maxlen, TickType_t timeout);
int  uart_hw_write(const uint8_t *data, size_t len, TickType_t timeout);

#ifdef __cplusplus
}
#endif
