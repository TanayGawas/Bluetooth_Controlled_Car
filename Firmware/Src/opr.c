#include "../Inc/opr.h"

void delay_ms(uint32_t time_ms)
{
    for(unsigned int i=0;i<1150*time_ms;i++);
}