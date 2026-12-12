#include"../Inc/usart.h"


void USART_Enable_Clock(USART_clock_t usart_clk)
{
    if(usart_clk==USART_1_CLOCK || usart_clk==USART_6_CLOCK)
        RCC->APB2ENR |= (1U<<usart_clk);
    else
        RCC->APB1ENR |= (1U<<usart_clk);
}


void USART_Disable_Clock(USART_clock_t usart_clk)
{
    if(usart_clk==USART_1_CLOCK || usart_clk==USART_6_CLOCK)
        RCC->APB2ENR &= ~(1U<<usart_clk);
    else
        RCC->APB1ENR &= ~(1U<<usart_clk);
}


void USART_Set_Baud_rate(USART_brr_t usart_brr, USART_TypeDef *USART_addr)
{
    USART_addr->BRR = usart_brr;
}


void USART_Enable_TX(USART_TypeDef *USART_addr)
{
    SET_BIT(USART_addr->CR1, 3);
}


void USART_Enable(USART_TypeDef *USART_addr)
{
    SET_BIT(USART_addr->CR1, 13);
}

void USART_Transmit_Single(USART_TypeDef *USART_addr, const char *char_str)
{
    if(char_str == NULL)
        return;
    USART_Enable(USART_2);
    USART_Enable_TX(USART_2);

    while(*char_str != '\0')
    {
    WAIT_TILL_SET(USART_addr->SR, 7);
    USART_addr->DR = *char_str;
    char_str++;
    }

    WAIT_TILL_SET(USART_addr->SR, 7);
    USART_addr->DR = '\r';
    WAIT_TILL_SET(USART_addr->SR, 7);
    USART_addr->DR = '\n';

}




