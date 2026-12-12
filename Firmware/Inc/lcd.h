#ifndef LCD_H
#define LCD_H

#include "gpio.h"
#include "i2c.h"
#include <stdint.h>
//-----------------------------------------STRUCTURES AND ENUMS--------------------------------

typedef enum {
    /* Clear & Return */
    LCD_CMD_CLEAR             = 0x01U,  // Clear display, reset cursor to (0,0)
    LCD_CMD_HOME              = 0x02U,  // Return cursor to (0,0), keep text

    /* Entry Mode Set (0x04 | I/D | S) */
    LCD_CMD_ENTRY_DEC         = 0x04U,  // Cursor moves left, no display shift
    LCD_CMD_ENTRY_DEC_SHIFT   = 0x05U,  // Shift display right on write
    LCD_CMD_ENTRY_INC         = 0x06U,  // Cursor moves right, no display shift (standard)
    LCD_CMD_ENTRY_INC_SHIFT   = 0x07U,  // Shift display left on write

    /* Display ON/OFF Control (0x08 | D | C | B) */
    LCD_CMD_DISP_OFF          = 0x08U,  // Display OFF, cursor OFF, blink OFF
    LCD_CMD_DISP_ON           = 0x0CU,  // Display ON, cursor OFF, blink OFF
    LCD_CMD_DISP_ON_BLINK     = 0x0DU,  // Display ON, cursor OFF, blink ON
    LCD_CMD_DISP_ON_CURSOR    = 0x0EU,  // Display ON, underline cursor ON, blink OFF
    LCD_CMD_DISP_ON_CUR_BLINK = 0x0FU,  // Display ON, underline cursor ON, blink ON

    /* Cursor & Display Shift (0x10 | S/C | R/L) */
    LCD_CMD_CURSOR_LEFT       = 0x10U,  // Move cursor left 1 position
    LCD_CMD_CURSOR_RIGHT      = 0x14U,  // Move cursor right 1 position
    LCD_CMD_SHIFT_LEFT        = 0x18U,  // Scroll entire display left 1 column
    LCD_CMD_SHIFT_RIGHT       = 0x1CU,  // Scroll entire display right 1 column

    /* Function Set (0x20 | DL | N | F) */
    LCD_CMD_4BIT_1LINE_5X8    = 0x20U,  // 4-bit mode, 1 line, 5x8 font
    LCD_CMD_4BIT_1LINE_5X10   = 0x24U,  // 4-bit mode, 1 line, 5x10 font
    LCD_CMD_4BIT_2LINE_5X8    = 0x28U,  // 4-bit mode, 2 lines, 5x8 font (standard 16x2 I2C)
    LCD_CMD_8BIT_1LINE_5X8    = 0x30U,  // 8-bit mode, 1 line, 5x8 font
    LCD_CMD_8BIT_1LINE_5X10   = 0x34U,  // 8-bit mode, 1 line, 5x10 font
    LCD_CMD_8BIT_2LINE_5X8    = 0x38U,  // 8-bit mode, 2 lines, 5x8 font

    /* Address Base Commands (add offset for slot/column) */
    LCD_CMD_CGRAM_BASE        = 0x40U,  // Custom char RAM: 0x40 + (slot * 8)
    LCD_CMD_DDRAM_LINE1       = 0x80U,  // Row 1, Col 0 (add col 0..15)
    LCD_CMD_DDRAM_LINE2       = 0xC0U   // Row 2, Col 0 (add col 0..15)
} LCD_Command_t;













//----------------------------------------------------------------------------------------------



//-------------------------------------------------Functions------------------------------------

void LCD_init();
void LCD_Write_Command(uint8_t coommand_code_lcd);
void LCD_Write_Data(char data_code_lcd);
void LCD_Write_String(const char *char_str);
void LCD_Display_acceleration();
void LCD_Standby_Mode();
void LCD_Clean();



#endif