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

    if(i2c_handle == null){
        return false;
    }

    accelerometer_i2c_handle = i2c_handle;
    accelerometer_address = (uint16_t)(address << 1);

    if(!accelerometer_read_register(LIS3DH_WHO_AM_I, &device_id)){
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

static bool accelerometer_read_register(uint8_t reg, uint8_t *data){
    if(HAL_I2C_Mem_Read(accelerometer_i2c_handle, accelerometer_address, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 100) != HAL_OK){
        return false;
    }
    return true;
}

static bool accelerometer_write_register(uint8_t reg, uint8_t data){
    if(HAL_I2C_Mem_Write(accelerometer_i2c_handle, accelerometer_address, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, 100) != HAL_OK){
        return false;
    }
    return true;
}

bool accelerometer_get_value(int16_t *x, int16_t *y, int16_t *z){
    uint8_t data[6];
    
    if(accelerometer_i2c_handle == NULL || x == NULL || y == NULL || z == NULL){
        return false;
    }

    if(HAL_I2C_Mem_Read(accelerometer_i2c_handle, accelerometer_address, LIS3DH_OUT_X_L | 0x80, I2C_MEMADD_SIZE_8BIT, data, 6, 100) != HAL_OK){
        return false;
    }
    
    *x = (int16_t)((uint16_t)data[1] << 8 | data[0]);
    *y = (int16_t)((uint16_t)data[3] << 8 | data[2]);
    *z = (int16_t)((uint16_t)data[5] << 8 | data[4]);
    return true;
}