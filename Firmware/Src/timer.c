#include "../Inc/timer.h"

void SETUP_Timer3_PWM()
{

    RCC->APB1ENR |= (1U<<1);
    TIM3->PSC = 15U;
    TIM3->ARR = 999U;
    TIM3->CCR1 = 0;
    TIM3->CCR2 = 0;
    TIM3->CCR3 = 0;
    TIM3->CCR4 = 0;
    TIM3->CCMR1 |= (0x68U<<8) | (0x68);
    TIM3->CCMR2 |= (0x68U<<8) | (0x68);
    TIM3->CCER |= (1U<<8) | (1U<<12) | (1U<<0) | (1U<<4);
    TIM3->EGR = 1;
    TIM3->SR = 0;
    TIM3->CR1 = 0x81;
}