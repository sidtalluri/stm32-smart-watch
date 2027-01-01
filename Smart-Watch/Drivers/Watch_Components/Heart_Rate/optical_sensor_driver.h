#ifndef OPTICAL_SENSOR_DRIVER_H
#define OPTICAL_SENSOR_DRIVER_H

#include "stm32l4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

bool optical_sensor_init(I2C_HandleTypeDef *hi2c, uint8_t address);

bool optical_sensor_get_value(uint32_t *red_val, uint32_t *IR_val);

#endif // OPTICAL_SENSOR_DRIVER_H