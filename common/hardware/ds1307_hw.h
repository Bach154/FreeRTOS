#pragma once
#include <stdint.h>
#include "esp_err.h"
#include "driver/i2c.h"
#include "freertos/FreeRTOS.h"

#ifdef __cplusplus
extern "C" {
#endif

// I2C pins for DS1307
#define I2C_MASTER_SCL_IO 22
#define I2C_MASTER_SDA_IO 21
#define I2C_MASTER_NUM    I2C_NUM_0
#define I2C_MASTER_FREQ_HZ 100000

typedef struct {
    int year, month, day;
    int hour, minute, second;
} ds1307_time_t;

void ds1307_hw_init(void);
esp_err_t ds1307_hw_get_time(ds1307_time_t *time);

#ifdef __cplusplus
}
#endif
