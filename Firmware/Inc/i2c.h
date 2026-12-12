#ifndef I2C_H
#define I2C_H

#include "stm32f446re.h"
#include "opr.h"
#include "gpio.h"
#include <stdint.h>


//------------------------------------------STRUCTURES AND ENUMS----------------------------------------

typedef enum{
    I2C_LCD_DISPLAY_ID = 0x27U,
    I2C_ADXL_ID = 0x53U
}I2C_device_address_t;



//------------------------------------------------------------------------------------------------------
//
//
//
//------------------------------------------------FUNCTIONS---------------------------------------------


 void I2C_init(I2C_TypeDef *I2C_addr, uint8_t i2c_freq, uint16_t i2c_freq_div);

int I2C_Write_at_Address(uint8_t I2C_data,I2C_device_address_t i2c_device_address,uint8_t I2C_slave_reg_address, I2C_TypeDef *I2C_addr);

uint32_t I2C_Read_from_address(I2C_device_address_t i2c_device_address,uint8_t I2C_slave_reg_address, I2C_TypeDef *I2C_addr);


int I2C_LCD_Write(uint8_t I2C_data,I2C_device_address_t i2c_device_address,I2C_TypeDef *I2C_addr);


//------------------------------------------------------------------------------------------------------
#endif