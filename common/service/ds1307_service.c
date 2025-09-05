#include "ds1307_service.h"
#include <stdio.h>

void ds1307_service_init(void) {
    ds1307_hw_init();
}

bool ds1307_service_get_time_string(char *buf, size_t len) {
    if (!buf || len < 10) return false;
    ds1307_time_t t;
    if (ds1307_hw_get_time(&t) != ESP_OK) return false;
    int n = snprintf(buf, len, "%04d-%02d-%02d %02d:%02d:%02d\n",
                     t.year, t.month, t.day, t.hour, t.minute, t.second);
    return (n > 0 && (size_t)n < len);
}
