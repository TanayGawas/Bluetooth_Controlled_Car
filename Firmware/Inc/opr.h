#ifndef OPR_H
#define OPR_H
#include "stm32f446re.h"

#define SET_BIT(REG,POS) (REG |= (1U<<(POS)))
#define RST_BIT(REG,POS) (REG &= ~(1U<<(POS)))
#define TOG_BIT(REG,POS) (REG ^= (1U<<(POS)))

#define WAIT_TILL_SET(REG,POS) while(!(REG&(1U<<POS)))
#define WAIT_TILL_RST(REG,POS) while(REG&(1U<<POS))

void delay_ms(uint32_t time_ms);

#endif