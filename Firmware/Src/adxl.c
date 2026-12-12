#include "../Inc/adxl.h"
#include <stdint.h>

static gpio_config_t SPI_CS;
static SPI_Config_t SPI_CFG_CPY;

static int16_t Y_AXIS_RAW; ///
static int16_t Y_AXIS_OFFSET;
/*
0 - X-AXIS
1 - Y-AXIS
2 - Z-AXIS
*/


//

static void ADXL_Read_Arrange()
{
    uint16_t axis_data[2];
    SPI_Read_Multi_Byte(axis_data, 0x34U, 2, SPI_CFG_CPY);
    Y_AXIS_RAW =(int16_t)((axis_data[1]<<8)+(axis_data[0]));
}



static void ADXL_Set_offset()
{
  int16_t arr[50];
  int32_t sum = 0;
  for(int i=0;i<50;i++)
  {
    ADXL_Read_Arrange();
    arr[i] = Y_AXIS_RAW;
  }

  for(int i=0;i<50;i++)
  {
    sum=sum + arr[i];
  }

  Y_AXIS_OFFSET = sum/50;
}



void ADXL_init()
{
  // configuire pin as SPI1 CLOCK
  gpio_config_t SPI1_SCLK={
    .AFRX = AF5,
    .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
    .PIN_NO = 3,
    .PORT = GPIOB,
    .PORT_NAME = GPIO__B,
    .PUPDR = GPIO_PULL_UP
  };
  GPIO_init(&SPI1_SCLK);


  // MASTER PIN TO READ DATA FROM SENSOR
  gpio_config_t SPI1_MISO={
    .AFRX = AF5,
    .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
    .PIN_NO = 4,
    .PORT = GPIOB,
    .PORT_NAME = GPIO__B
  };
  GPIO_init(&SPI1_MISO);


  // MASTER PIN TO SEND COMMAND AND DATA TO WRITE TO SENSOR
  gpio_config_t SPI1_MOSI = {
    .AFRX = AF5,
    .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
    .PIN_NO = 5,
    .PORT = GPIOB,
    .PORT_NAME = GPIO__B
  };
  GPIO_init(&SPI1_MOSI);

  // CHIP SELECT PIN
  gpio_config_t SPI1_NSS={
    .MODER = GPIO_GENERAL_PURPOSE_OUTPUT_MODE,
    .PIN_NO = 6,
    .PORT = GPIOB,
    .PORT_NAME = GPIO__B,
  };
  SPI_CS = SPI1_NSS;
  GPIO_init(&SPI1_NSS);


  //SPI config
  SPI_Config_t SPI1_CFG ={
    .CS_PIN = SPI1_NSS,
    .SPI_X = SPI1
  };
  SPI_CFG_CPY = SPI1_CFG;


  SPI_init(SPI1_CFG, MODE_3, SPI_BRR_f_256);
  SPI_Write_8bit(0x08U, SPI_CFG_CPY, 0x2D);
  SPI_Write_8bit(0x08, SPI1_CFG, 0x2C);
  SPI_Write_8bit(0x09, SPI1_CFG, 0x31);
  ADXL_Set_offset();
}



float ADXL_Calculate_acceleration()
{
    ADXL_Read_Arrange();
    float accel_ms2 = (float)(Y_AXIS_RAW - Y_AXIS_OFFSET) * 0.03826f;
    return accel_ms2;
}

void ADXL_Caliberate()
{
  ADXL_Set_offset();
}