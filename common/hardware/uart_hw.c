#include "uart_hw.h"

void uart_hw_init(void) {
    const uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB,
    };
    uart_param_config(UART_PORT, &uart_config);
    uart_set_pin(UART_PORT, UART_TX_PIN, UART_RX_PIN,
                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(UART_PORT, UART_BUF_SIZE, UART_BUF_SIZE, 0, NULL, 0);
}

int uart_hw_read(uint8_t *buf, size_t maxlen, TickType_t timeout) {
    if (!buf || !maxlen) return 0;
    return uart_read_bytes(UART_PORT, buf, maxlen, timeout);
}

int uart_hw_write(const uint8_t *data, size_t len, TickType_t timeout) {
    (void)timeout;
    if (!data || !len) return 0;
    return uart_write_bytes(UART_PORT, (const char *)data, len);
}
