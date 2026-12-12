#ifndef SPI_H
#define SPI_H
#include "stm32f446re.h"
#include "gpio.h"
#include "opr.h"
#include <stdint.h>


//-------------------------------------------ENUMS AND STRUCTURES-------------------------------------------

typedef struct{
    SPI_TypeDef* SPI_X;
    gpio_config_t CS_PIN;
}SPI_Config_t;

typedef enum{
MODE_0 = 0U,
MODE_1 = 1U,
MODE_2 = 2U,
MODE_3 = 3U
}SPI_mode_t;

typedef enum{
    SPI_BRR_f_2 = 0U,
    SPI_BRR_f_4 = 1U,
    SPI_BRR_f_8 = 2U,
    SPI_BRR_f_16 = 3U,
    SPI_BRR_f_32 = 4U,
    SPI_BRR_f_64 = 5U,
    SPI_BRR_f_128 = 6U,
    SPI_BRR_f_256 = 7U
}SPI_Brr_t;







//-------------------------------------------FUNCTIONS------------------------------------------------------

//TO START SPI CLOCK
void SPI_init(SPI_Config_t spi_cfg, SPI_mode_t spi_mode, SPI_Brr_t spi_brr);

uint8_t SPI_Read_8bit(uint8_t spi_address, SPI_Config_t spi_cfg);
void SPI_Write_8bit(uint8_t spi_data, SPI_Config_t spi_cfg, uint8_t spi_address);
void SPI_Read_Multi_Byte(volatile uint16_t *spi_base,uint8_t spi_address,uint8_t byte_n,SPI_Config_t spi_cfg );
#endif