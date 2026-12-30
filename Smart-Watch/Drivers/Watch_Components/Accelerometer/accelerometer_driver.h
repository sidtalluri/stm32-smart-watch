#ifndef ACCELEROMETER_DRIVER_H
#define ACCELEROMETER_DRIVER_H

#include "stm32l4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

bool accelerometer_init(I2C_HandleTypeDef *hi2c, uint8_t address);

bool accelerometer_get_value(int16_t *x, int16_t *y, int16_t *z);
#endif // ACCELEROMETER_DRIVER_H