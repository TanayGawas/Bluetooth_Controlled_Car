#include"../Inc/nvic.h"


void NVIC_Enable_IRQ(IRQn_Type IRQn)
{
    NVIC_ISER->I[IRQn/32U] = (1U<<(IRQn%32U));
}

void NVIC_Disable_IRQ(IRQn_Type IRQn)
{
    NVIC_ICER->I[IRQn/32U] = (1U<<(IRQn%32U));
}

void NVIC_Set_PendingIRQ(IRQn_Type IRQn)
{
    NVIC_ISPR->I[IRQn/32U] = (1U<<(IRQn%32U));
}

void NVIC_ClearPendingIRQ(IRQn_Type IRQn)
{
    NVIC_ICPR->I[IRQn/32U] = (1U<<(IRQn%32U));
}

uint32_t NVIC_GetPendingIRQ(IRQn_Type IRQn)
{
    return ((NVIC_IABR->I[IRQn/32U])& (1U<<(IRQn%32U)));
}

void NVIC_Set_Priority(IRQn_Type IRQn, uint8_t interrupt_level)
{
    NVIC_IPR->I[IRQn]=(interrupt_level<<4);
}