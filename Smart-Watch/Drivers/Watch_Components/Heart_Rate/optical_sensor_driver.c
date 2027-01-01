#include "optical_sensor_driver.h"
#include <stddef.h>

#define MAX30102_INT_STATUS_1       0x00
#define MAX30102_FIFO_WR_PTR        0x04
#define MAX30102_FIFO_OVF_COUNTER   0x05
#define MAX30102_FIFO_RD_PTR        0x06
#define MAX30102_FIFO_DATA          0x07
#define MAX30102_FIFO_CONFIG        0x08
#define MAX30102_MODE_CONFIG        0x09
#define MAX30102_SPO2_CONFIG        0x0A
#define MAX30102_LED1_PA            0x0C
#define MAX30102_LED2_PA            0x0D
#define MAX30102_PART_ID            0xFF

static I2C_HandleTypeDef *optical_sensor_i2c_handle = NULL;
static uint16_t optical_sensor_address = 0;

bool optical_sensor_init(I2C_HandleTypeDef *i2c_handle, uint8_t address){
    uint8_t device_id;
    uint8_t config_mode;
    uint8_t init_time;

    if(i2c_handle == null){
        return false;
    }

    optical_sensor_i2c_handle = i2c_handle;
    optical_sensor_address = (uint16_t)(address << 1);

    if(!optical_sensor_read_register(MAX30102_PART_ID, &device_id)){
        return false;
    }

    if(device_id != MAX30102_DEVICE_ID){
        return false;
    }

    if(!optical_sensor_write_register(MAX30102_MODE_CONFIG, 0x40)){
        return false;
    }

    init_time = HAL_GetTick();

    do{
        if(!optical_sensor_read_register(MAX30102_MODE_CONFIG, &config_mode)){
            return false
        }

        if((config_mode & 0x40) == 0){
            break;
        }

    }while((HAL_GetTick() - init_time) < 100);
    
    if((config_mode & 0x40) != 0){
        return false;
    }

    if(!optical_sensor_write_register(MAX30102_MODE_CONFIG, 0x03)){
        return false;
    }

    if(!optical_sensor_write_register(MAX30102_SPO2_CONFIG, 0x27)){
        return false;
    }

    if(!optical_sensor_write_register(MAX30102_FIFO_CONFIG, 0x50)){
        return false;
    }

    if(!optical_sensor_write_register(MAX30102_LED1_PA, 0x1F)){
        return false;
    }

    if(!optical_sensor_write_register(MAX30102_LED2_PA, 0x1F)){
        return false;
    }

    if(!optical_sensor_write_register(MAX30102_FIFO_WR_PTR, 0x00)){
        return false;
    }

    if(!optical_sensor_write_register(MAX30102_FIFO_OVF_COUNTER, 0x00)){
        return false;
    }

    if(!optical_sensor_write_register(MAX30102_FIFO_RD_PTR, 0x00)){
        return false;
    }

    if(!optical_sensor_read_register(MAX30102_INT_STATUS_1, &device_id)){
        return false;
    }

    return true;
        
    return true;
}

static bool optical_sensor_read_register(uint8_t reg, uint8_t *data){
    if(HAL_I2C_Mem_Read(optical_sensor_i2c_handle, optical_sensor_address, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 100) != HAL_OK){
        return false;
    }
    return true;
}

static bool optical_sensor_write_register(uint8_t reg, uint8_t data){
    if(HAL_I2C_Mem_Write(optical_sensor_i2c_handle, optical_sensor_address, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, 100) != HAL_OK){
        return false;
    }
    return true;
}

bool optical_sensor_get_value(int16_t *red, int16_t *ir){
    uint8_t data[6];
    uint8_t write_pointer;
    uint8_t read_pointer;

    if(optical_sensor_i2c_handle == NULL || red == NULL || ir == NULL){
        return false;
    }

    if(!optical_sensor_read_register(MAX30102_FIFO_WR_PTR, &write_pointer)){
        return false;
    }

    if(!optical_sensor_read_register(MAX30102_FIFO_RD_PTR, &read_pointer)){
        return false;
    }

    if(HAL_I2C_Mem_Read(optical_sensor_i2c_handle, optical_sensor_address, MAX30102_FIFO_DATA, I2C_MEMADD_SIZE_8BIT, data, 6, 100) != HAL_OK){
        return false;
    }
    
    *red = (((uint32_t)data[0] << 16) | ((uint32_t)data[1] << 8) | ((uint32_t)data[2])) & 0x03FFFF;
    *ir = (((uint32_t)data[3] << 16) | ((uint32_t)data[4] << 8) | ((uint32_t)data[5])) & 0x03FFFF;
    
    return true;
}