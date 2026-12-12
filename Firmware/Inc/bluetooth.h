#ifndef BLUETOOTH_H
#define BLUETOOTH_H
#include "gpio.h"
#include "usart.h"
#include "nvic.h"

void Bluetooth_init();
void Bluetooth_Send_Speed_Warning();

#endif