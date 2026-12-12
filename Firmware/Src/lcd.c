

#include "../Inc/lcd.h"
#include <stdint.h>
#include "stdio.h"

extern float accl;

static void LCD_Pulse(uint8_t pulse_d_c)
{
    I2C_LCD_Write(((pulse_d_c | 0x04U) & 0xFDU), I2C_LCD_DISPLAY_ID, I2C1); // E = 1, RW = 0
    delay_ms(2);
    I2C_LCD_Write((pulse_d_c & 0xF9U), I2C_LCD_DISPLAY_ID, I2C1);           // E = 0, RW = 0 (latch)
    delay_ms(2);
}

void LCD_Write_Command(uint8_t command_code_lcd)
{
    uint8_t command_4_ctrl_4;

    command_4_ctrl_4 = (command_code_lcd & 0xF0U) | 0x08U;          // Upper nibble, BL = 1, RS = 0
    LCD_Pulse(command_4_ctrl_4);
    command_4_ctrl_4 = ((command_code_lcd << 4) & 0xF0U) | 0x08U;   // Lower nibble, BL = 1, RS = 0
    LCD_Pulse(command_4_ctrl_4);
}

void LCD_Write_Data(char data_code_lcd)
{
    uint8_t byte = (uint8_t)data_code_lcd;
    uint8_t data_4_ctrl_4;

    data_4_ctrl_4 = (byte & 0xF0U) | 0x09U;                         // Upper nibble, BL = 1, RS = 1
    LCD_Pulse(data_4_ctrl_4);
    data_4_ctrl_4 = ((byte << 4) & 0xF0U) | 0x09U;                  // Lower nibble, BL = 1, RS = 1
    LCD_Pulse(data_4_ctrl_4);
}

void LCD_Write_String(const char *char_str)
{
    while (*char_str != '\0')
    {
        LCD_Write_Data(*char_str);
        char_str++;
    }
}

void LCD_init(void)
{
    gpio_config_t LCD_I2C_SCL = {
        .AFRX = AF4,
        .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
        .OTYPER = GPIO_OUTPUT_OPEN_DRAIN,
        .PIN_NO = 8,
        .PORT = GPIOB,
        .PORT_NAME = GPIO__B,
        .PUPDR = GPIO_PULL_UP
    };

    gpio_config_t LCD_I2C_SDA = {
        .AFRX = AF4,
        .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
        .OTYPER = GPIO_OUTPUT_OPEN_DRAIN,
        .PIN_NO = 9,
        .PORT = GPIOB,
        .PORT_NAME = GPIO__B,
        .PUPDR = GPIO_PULL_UP
    };

    GPIO_init(&LCD_I2C_SCL);
    GPIO_init(&LCD_I2C_SDA);
    I2C_init(I2C1, 16, 80); // 16 MHz APB1 -> 100 kHz I2C

    delay_ms(50);           // Wait for HD44780 power-on reset

    // 4-bit startup handshake (single nibbles only, BL = 1, RS = 0)
    LCD_Pulse(0x38U);
    delay_ms(5);
    LCD_Pulse(0x38U);
    delay_ms(1);
    LCD_Pulse(0x38U);
    delay_ms(1);
    LCD_Pulse(0x28U);       // Switch LCD into 4-bit mode
    delay_ms(1);

    // Full 2-nibble configuration commands
    LCD_Write_Command(0x28U); // 4-bit, 2-line, 5x8 font
    LCD_Write_Command(0x0CU); // Display ON, cursor OFF (use 0x0FU to verify blinking cursor)
    LCD_Write_Command(0x06U); // Auto-increment cursor right
    LCD_Write_Command(0x01U); // Clear display
    delay_ms(2);
}

void LCD_Display_acceleration()
{
    char buff[32];
    sprintf(buff,"%.2f m/s",accl);
    LCD_Write_Command(LCD_CMD_DDRAM_LINE1);
    LCD_Write_String("ACCELERATION:");
    LCD_Write_Command(LCD_CMD_DDRAM_LINE2);
    LCD_Write_String(buff);
}

void LCD_Standby_Mode()
{
    LCD_Write_Command(LCD_CMD_DDRAM_LINE1);
    LCD_Write_String("STANDBY MODE");
    LCD_Write_Command(LCD_CMD_DDRAM_LINE2);
    LCD_Write_String("S->Active Mode ");
}

void LCD_Clean()
{
    LCD_Write_Command(LCD_CMD_CLEAR);
}