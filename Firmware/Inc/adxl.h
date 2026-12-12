#ifndef ADXL_H
#define ADXL_H
#include "spi.h"


void ADXL_init();
void ADXL_Standby();
void ADXL_Active();
float ADXL_Calculate_acceleration();
void ADXL_Caliberate();
#endif