#ifndef BME280_H
#define BME280_H

#include <stdint.h>

int bme280_init(void);
int bme280_read_temperature(int32_t *temp_c100);

#endif
