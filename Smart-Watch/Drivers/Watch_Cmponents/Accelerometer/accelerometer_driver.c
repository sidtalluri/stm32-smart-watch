#include "accelerometer_driver.h"
#include <stddef.h>

#define LIS3DH_WHO_AM_I 0x0F
#define LIS3DH_CTRL_REG1 0x20
#define LIS3DH_CTRL_REG4 0x23
#define LIS3DH_OUT_X_L 0x28
#define LIS3DH_DEVICE_ID 0x33

static I2C_HandleTypeDef *accelerometer_i2c_handle = NULL;
static uint16_t accelerometer_address = 0;

bool accelerometer_init(I2C_HandleTypeDef *i2c_handle, uint8_t address){
    uint8_t device_id;

    if(hi2c == null){
        return false;
    }

    accelerometer_i2c_handle = hi2c;
    accelerometer_address = (uint16_t)(address << 1);

    if(!accelerometer_readregister(LIS3DH_WHO_AM_I, &device_id)){
        return false;
    }

    if(device_id != LIS3DH_DEVICE_ID){
        return false;
    }

    if(!accelerometer_write_register(LIS3DH_CTRL_REG1, 0x57)){
        return false;
    }

    if(!accelerometer_write_register(LIS3DH_CTRL_REG4, 0x08)){
        return false;
    }
    
    return true;
}