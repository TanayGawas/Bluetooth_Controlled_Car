#ifndef USART_H
#define USART_H
#include "stm32f446re.h"
#include "opr.h"

//---------------------------------------------STRUCTURES AND ENUMS-----------------------------------------------

typedef enum{
    USART_2_CLOCK = 17,
    USART_3_CLOCK = 18,
    USART_4_CLOCK = 19,
    USART_5_CLOCK = 20,
    USART_1_CLOCK = 4,
    USART_6_CLOCK = 5
}USART_clock_t;

typedef enum{
    BRR_115200 =0x8B,
    BRR_9600 = 0x683
}USART_brr_t;






//---------------------------------------------HELPER FUNCTIONS----------------------------------------------------
void USART_Enable_Clock(USART_clock_t usart_clk);
void USART_Disable_Clock(USART_clock_t usart_clk);
void USART_Set_Baud_rate(USART_brr_t usart_brr, USART_TypeDef *USART_addr);
void USART_Enable_TX(USART_TypeDef *USART_addr);
void USART_Enable(USART_TypeDef *USART_addr);
void USART_Transmit_Single(USART_TypeDef *USART_addr, const char *char_str);





#endif