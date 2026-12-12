#ifndef LED_LDR_H
#define LED_LDR_H

#include "gpio.h"
#include "opr.h"

typedef enum {
    LEFT_LED_INDICATOR = 1U,
    RIGHT_LED_INDICATOR = 0U
}Indicator_Status;

void Headlight_init();

void Indicator_init();
void Left_Signal_Indicator();
void Right_Signal_Indicator();

void LDR_init();
void LDR_Check_Headlight_Control();


#endif