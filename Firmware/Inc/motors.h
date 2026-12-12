#ifndef MOTORS_H
#define MOTORS_H
#include "stm32f446re.h"
#include "gpio.h"
#include "opr.h"
#include "led_ldr.h"

void MOTOR_init();
void MOTOR_FWD();
void MOTOR_RWD();
void MOTOR_LEFT_TURN();
void MOTOR_RIGHT_TURN();
void MOTOR_STOP();
#endif