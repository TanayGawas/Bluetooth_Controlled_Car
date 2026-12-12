#include "../Inc/spi.h"
#include <stdint.h>


//---------------------------------INIT FUNCTIONS-----------------------------------

void SPI_init(SPI_Config_t spi_cfg, SPI_mode_t spi_mode, SPI_Brr_t spi_brr)
{
    if(spi_cfg.SPI_X == SPI1 || spi_cfg.SPI_X == SPI4)
    {
        if(spi_cfg.SPI_X == SPI1)
            SET_BIT(RCC->APB2ENR, 12);
        else
            SET_BIT(RCC->APB2ENR, 13);
    }
    else {
        if(spi_cfg.SPI_X == SPI2)
            SET_BIT(RCC->APB2ENR, 14);
        else
            SET_BIT(RCC->APB2ENR, 15);
    }

    spi_cfg.CS_PIN.PORT->BSRR = (1U<<spi_cfg.CS_PIN.PIN_NO);
    spi_cfg.SPI_X->CR1 |= (1U<<9) | (1U<<8) | (1U<<2) | (spi_mode<<0) | (spi_brr<<3);
    delay_ms(1);
    spi_cfg.SPI_X->CR1 |= (1U<<6);

}

uint8_t SPI_Read_8bit(uint8_t spi_address, SPI_Config_t spi_cfg)
{
    spi_address |= (1<<7);
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
    WAIT_TILL_RST(spi_cfg.SPI_X->SR,7);
    spi_cfg.CS_PIN.PORT->BSRR = (1<<(spi_cfg.CS_PIN.PIN_NO+16U));
    spi_cfg.SPI_X->DR = spi_address;
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,0);
    (void)spi_cfg.SPI_X->DR;


    WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
    WAIT_TILL_RST(spi_cfg.SPI_X->SR,7);
    spi_cfg.SPI_X->DR = 0x00;
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,0);
    WAIT_TILL_RST(spi_cfg.SPI_X->SR,7);
    spi_cfg.CS_PIN.PORT->BSRR = (1<<(spi_cfg.CS_PIN.PIN_NO));


    return spi_cfg.SPI_X->DR;

}

void SPI_Write_8bit(uint8_t spi_data, SPI_Config_t spi_cfg, uint8_t spi_address)
{
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
    WAIT_TILL_RST(spi_cfg.SPI_X->SR,7);
    spi_cfg.CS_PIN.PORT->BSRR = (1<<(spi_cfg.CS_PIN.PIN_NO+16U));
    spi_cfg.SPI_X->DR = spi_address;
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,0);
    (void)spi_cfg.SPI_X->DR;


    WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
    WAIT_TILL_RST(spi_cfg.SPI_X->SR,7);
    spi_cfg.SPI_X->DR = spi_data;
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,0);
    WAIT_TILL_RST(spi_cfg.SPI_X->SR,7);
    (void)spi_cfg.SPI_X->DR;
    spi_cfg.CS_PIN.PORT->BSRR = (1<<(spi_cfg.CS_PIN.PIN_NO));
}

void SPI_Read_Multi_Byte(volatile uint16_t *spi_base,uint8_t spi_address,uint8_t byte_n,SPI_Config_t spi_cfg )
{
    spi_address |= (3U<<6);
    spi_address |= (1<<7);
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
    WAIT_TILL_RST(spi_cfg.SPI_X->SR,7);
    spi_cfg.CS_PIN.PORT->BSRR = (1<<(spi_cfg.CS_PIN.PIN_NO+16U));
    spi_cfg.SPI_X->DR = spi_address;
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
    WAIT_TILL_SET(spi_cfg.SPI_X->SR,0);
    (void)spi_cfg.SPI_X->DR;


    for(uint8_t i =0;i<byte_n;i++)
    {
        WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
        WAIT_TILL_RST(spi_cfg.SPI_X->SR,7);
        spi_cfg.SPI_X->DR = 0x00;
        WAIT_TILL_SET(spi_cfg.SPI_X->SR,1);
        WAIT_TILL_SET(spi_cfg.SPI_X->SR,0);
        WAIT_TILL_RST(spi_cfg.SPI_X->SR,7);
        *(spi_base+i)=spi_cfg.SPI_X->DR;

    }
    spi_cfg.CS_PIN.PORT->BSRR = (1<<(spi_cfg.CS_PIN.PIN_NO));

}
