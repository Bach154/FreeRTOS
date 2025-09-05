#pragma once
#include <stdbool.h>
#include <stddef.h>
#include "ds1307_hw.h"

#ifdef __cplusplus
extern "C" {
#endif

void ds1307_service_init(void);
bool ds1307_service_get_time_string(char *buf, size_t len);

#ifdef __cplusplus
}
#endif
