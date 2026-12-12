#include "../Inc/bluetooth.h"

void Bluetooth_init()
{
    gpio_config_t USART1_TX = {
    .AFRX = AF7,
    .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
    .PIN_NO = 9,
    .PORT = GPIOA,
    .PORT_NAME = GPIO__A,
	.PUPDR = GPIO_PULL_UP
  };

  gpio_config_t USART1_RX = {
    .AFRX = AF7,
    .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
    .PIN_NO = 10,
    .PORT = GPIOA,
    .PORT_NAME = GPIO__A,
	.PUPDR = GPIO_PULL_UP
  };

  GPIO_init(&USART1_RX);
  GPIO_init(&USART1_TX);

  USART_Enable_Clock(USART_1_CLOCK);
  USART_Set_Baud_rate(BRR_9600, USART_1);
  USART_1->CR1 |= (1U<<5);
  USART_1->CR1 |= (1U<<13) | (1U<<2) | (1U<<3);
  NVIC_Enable_IRQ(USART1_IRQn);
}

void Bluetooth_Send_Speed_Warning()
{
  USART_Transmit_Single(USART_1,"SLOW DOWN! PRESS '0' ");
}

