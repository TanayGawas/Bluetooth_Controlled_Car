#include"../Inc/i2c.h"
#include <stdint.h>

void I2C_init(I2C_TypeDef *I2C_addr, uint8_t i2c_freq, uint16_t i2c_freq_div)
{
    if (I2C1 == I2C_addr)
        SET_BIT(RCC->APB1ENR, 21);
    else if (I2C2 == I2C_addr)
        SET_BIT(RCC->APB1ENR, 22);
    else
        SET_BIT(RCC->APB1ENR, 23);

    (void)RCC->APB1ENR;                 // Ensure APB1 clock is active before CR1 access

    // Reset I2C peripheral FIRST to clear any latched BUSY flag
    SET_BIT(I2C_addr->CR1, 15);         // SWRST = 1
    RST_BIT(I2C_addr->CR1, 15);         // SWRST = 0

    I2C_addr->CR2   = i2c_freq;         // APB1 clock in MHz (e.g., 16)
    I2C_addr->CCR   = i2c_freq_div;     // Clock control value (e.g., 80 for 100 kHz @ 16 MHz)
    I2C_addr->TRISE = i2c_freq + 1U;    // Max rise time for 100 kHz Standard Mode

    I2C_addr->CR1 |= (1U << 0);         // PE = 1 (enable peripheral)
    I2C_addr->CR1 |= (1U << 10);        // ACK = 1 (must be set after PE = 1)
}

int I2C_Write_at_Address(uint8_t I2C_data, I2C_device_address_t i2c_device_address,uint8_t I2C_slave_reg_address, I2C_TypeDef *I2C_addr)
{

    i2c_device_address = (i2c_device_address<<1) | 0;
    WAIT_TILL_RST(I2C_addr->SR2, 1);                 // bus free (BUSY = 0)
    SET_BIT(I2C_addr->CR1, 8);                       // START
    WAIT_TILL_SET(I2C_addr->SR1, 0);                 // SB: start sent
    I2C_addr->DR = i2c_device_address;               // (7-bit << 1) | 0

    while (!(I2C_addr->SR1 & ((1U << 1) | (1U << 10))));   // ADDR or AF
    if (I2C_addr->SR1 & (1U << 10)) {                // address NACKed
        RST_BIT(I2C_addr->SR1, 10);
        SET_BIT(I2C_addr->CR1, 9);
        return -1;
    }
    (void)I2C_addr->SR1;
    (void)I2C_addr->SR2;        // clear ADDR


    WAIT_TILL_SET(I2C_addr->SR1, 7);                 // TXE: DR free
    I2C_addr->DR = I2C_slave_reg_address;
    while (!(I2C_addr->SR1 & ((1U << 2) | (1U << 10))));   // BTF or AF
    if (I2C_addr->SR1 & (1U << 10)) {                // register byte NACKed
        RST_BIT(I2C_addr->SR1, 10);
        SET_BIT(I2C_addr->CR1, 9);
        return -1;
    }

    WAIT_TILL_SET(I2C_addr->SR1, 7);                 // TXE: DR freeS
    I2C_addr->DR = I2C_data;
    while (!(I2C_addr->SR1 & ((1U << 2) | (1U << 10))));   // BTF or AF
    if (I2C_addr->SR1 & (1U << 10)) {                // data byte NACKed
        RST_BIT(I2C_addr->SR1, 10);
        SET_BIT(I2C_addr->CR1, 9);
        return -1;
    }

    SET_BIT(I2C_addr->CR1, 9);                       // STOP (also clears BTF)
    return 0;
}

uint32_t I2C_Read_from_address(I2C_device_address_t i2c_device_address,uint8_t I2C_slave_reg_address, I2C_TypeDef *I2C_addr)
{
    i2c_device_address = (i2c_device_address<<1) | 0;
    WAIT_TILL_RST(I2C_addr->SR2, 1);                 // bus free (BUSY = 0)
    SET_BIT(I2C_addr->CR1, 8);                       // START
    WAIT_TILL_SET(I2C_addr->SR1, 0);                 // SB: start sent
    I2C_addr->DR = i2c_device_address;               // (7-bit << 1) | 0
    while (!(I2C_addr->SR1 & ((1U << 1) | (1U << 10))));   // ADDR or AF
    if (I2C_addr->SR1 & (1U << 10)) {                // address NACKed
        RST_BIT(I2C_addr->SR1, 10);
        SET_BIT(I2C_addr->CR1, 9);
        return -1;
    }
    (void)I2C_addr->SR1; (void)I2C_addr->SR2;        // clear ADDR

    i2c_device_address = (i2c_device_address) | 1;
    WAIT_TILL_SET(I2C_addr->SR1, 7);                 // TXE: DR free
    I2C_addr->DR = I2C_slave_reg_address;
    while (!(I2C_addr->SR1 & ((1U << 2) | (1U << 10))));   // BTF or AF
    if (I2C_addr->SR1 & (1U << 10)) {                // register byte NACKed
        RST_BIT(I2C_addr->SR1, 10);
        SET_BIT(I2C_addr->CR1, 9);
        return -1;
    }



    SET_BIT(I2C_addr->CR1, 8);
    WAIT_TILL_SET(I2C_addr->SR1, 0);
    I2C_addr->DR = i2c_device_address;
    while (!(I2C_addr->SR1 & ((1U << 1) | (1U << 10))));   // ADDR or AF
    if (I2C_addr->SR1 & (1U << 10)) {                // address NACKed
        RST_BIT(I2C_addr->SR1, 10);
        SET_BIT(I2C_addr->CR1, 9);
        return -1;
    }
    RST_BIT(I2C_addr->CR1, 10);
    (void)I2C_addr->SR1; (void)I2C_addr->SR2;
    SET_BIT(I2C_addr->CR1, 9);
    WAIT_TILL_SET(I2C_addr->SR1, 6);
    return I2C_addr->DR;
}


int I2C_LCD_Write(uint8_t I2C_data,I2C_device_address_t i2c_device_address,I2C_TypeDef *I2C_addr)
{
    i2c_device_address = (i2c_device_address<<1) | 0;
    WAIT_TILL_RST(I2C_addr->SR2, 1);                 // bus free (BUSY = 0)
    SET_BIT(I2C_addr->CR1, 8);                       // START
    WAIT_TILL_SET(I2C_addr->SR1, 0);                 // SB: start sent
    I2C_addr->DR = i2c_device_address;               // (7-bit << 1) | 0

    while (!(I2C_addr->SR1 & ((1U << 1) | (1U << 10))));   // ADDR or AF
    if (I2C_addr->SR1 & (1U << 10)) {                // address NACKed
        RST_BIT(I2C_addr->SR1, 10);
        SET_BIT(I2C_addr->CR1, 9);
        return -1;
    }
    (void)I2C_addr->SR1;
    (void)I2C_addr->SR2;        // clear ADDR

    WAIT_TILL_SET(I2C_addr->SR1, 7);                 // TXE: DR freeS
    I2C_addr->DR = I2C_data;
    while (!(I2C_addr->SR1 & ((1U << 2) | (1U << 10))));   // BTF or AF
    if (I2C_addr->SR1 & (1U << 10)) {                // data byte NACKed
        RST_BIT(I2C_addr->SR1, 10);
        SET_BIT(I2C_addr->CR1, 9);
        return -1;
    }

    SET_BIT(I2C_addr->CR1, 9);                       // STOP (also clears BTF)
    return 0;
}
