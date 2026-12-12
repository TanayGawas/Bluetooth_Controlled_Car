#ifndef STM32F446RE_H
#define STM32F446RE_H
#include <stdio.h>
#include <stdint.h>

#define __IO volatile
#define __RO volatile const


//----------------------Reset and Clock Control---------------------------------------------------------
typedef struct {
    __IO uint32_t CR;          /*!< RCC clock control register,                                  Address offset: 0x00      */
    __IO uint32_t PLLCFGR;     /*!< RCC PLL configuration register,                              Address offset: 0x04      */
    __IO uint32_t CFGR;        /*!< RCC clock configuration register,                            Address offset: 0x08      */
    __IO uint32_t CIR;         /*!< RCC clock interrupt register,                                Address offset: 0x0C      */
    __IO uint32_t AHB1RSTR;    /*!< RCC AHB1 peripheral reset register,                          Address offset: 0x10      */
    __IO uint32_t AHB2RSTR;    /*!< RCC AHB2 peripheral reset register,                          Address offset: 0x14      */
    __IO uint32_t AHB3RSTR;    /*!< RCC AHB3 peripheral reset register,                          Address offset: 0x18      */
    uint32_t reserved;         /*!< Reserved,                                                    Address offset: 0x1C      */
    __IO uint32_t APB1RSTR;    /*!< RCC APB1 peripheral reset register,                          Address offset: 0x20      */
    __IO uint32_t APB2RSTR;    /*!< RCC APB2 peripheral reset register,                          Address offset: 0x24      */
    uint32_t reserved1[2];     /*!< Reserved,                                                    Address offset: 0x28-0x2C */
    __IO uint32_t AHB1ENR;     /*!< RCC AHB1 peripheral clock register,                          Address offset: 0x30      */
    __IO uint32_t AHB2ENR;     /*!< RCC AHB2 peripheral clock register,                          Address offset: 0x34      */
    __IO uint32_t AHB3ENR;     /*!< RCC AHB3 peripheral clock register,                          Address offset: 0x38      */
    uint32_t res3;             /*!< Reserved,                                                    Address offset: 0x3C      */
    __IO uint32_t APB1ENR;     /*!< RCC APB1 peripheral clock enable register,                   Address offset: 0x40      */
    __IO uint32_t APB2ENR;     /*!< RCC APB2 peripheral clock enable register,                   Address offset: 0x44      */
    uint32_t res[2];           /*!< Reserved,                                                    Address offset: 0x48-0x4C */
    __IO uint32_t AHB1LPENR;   /*!< RCC AHB1 peripheral clock enable in low power mode register, Address offset: 0x50      */
    __IO uint32_t AHB2LPENR;   /*!< RCC AHB2 peripheral clock enable in low power mode register, Address offset: 0x54      */
    __IO uint32_t AHB3LPENR;   /*!< RCC AHB3 peripheral clock enable in low power mode register, Address offset: 0x58      */
    uint32_t ress;             /*!< Reserved,                                                    Address offset: 0x5C      */
    __IO uint32_t APB1LPENR;   /*!< RCC APB1 peripheral clock enable in low power mode register, Address offset: 0x60      */
    __IO uint32_t APB2LPENR;   /*!< RCC APB2 peripheral clock enable in low power mode register, Address offset: 0x64      */
    uint32_t resv[2];          /*!< Reserved,                                                    Address offset: 0x68-0x6C */
    __IO uint32_t BDCR;        /*!< RCC Backup domain control register,                          Address offset: 0x70      */
    __IO uint32_t CSR;         /*!< RCC clock control & status register,                         Address offset: 0x74      */
    uint32_t reserv[2];        /*!< Reserved,                                                    Address offset: 0x78-0x7C */
    __IO uint32_t SSCGR;       /*!< RCC spread spectrum clock generation register,               Address offset: 0x80      */
    __IO uint32_t PLLI2SCFGR;  /*!< RCC PLLI2S configuration register,                           Address offset: 0x84      */
    __IO uint32_t PLLSAICFGR;  /*!< RCC PLLSAI configuration register,                           Address offset: 0x88      */
    __IO uint32_t DCKCFGR;     /*!< RCC Dedicated Clocks configuration register,                 Address offset: 0x8C      */
    __IO uint32_t CKGATENR;    /*!< RCC Clocks Gated ENable Register,                            Address offset: 0x90      */
    __IO uint32_t DCKCFGR2;    /*!< RCC Dedicated Clocks configuration register 2,               Address offset: 0x94      */
}RCC_TypeDef;

#define RCC ((RCC_TypeDef *)0x40023800U)  // RCC BASE address
// ------------------------------------------------------------------------------------------------------------------------------




//--------------------GPIO-------------------------------------------------------------------------------------------------------
typedef struct {
    __IO uint32_t MODER;    /*!< GPIO port mode register,               Address offset: 0x00      */
    __IO uint32_t OTYPER;   /*!< GPIO port output type register,        Address offset: 0x04      */
    __IO uint32_t OSPEEDR;  /*!< GPIO port output speed register,       Address offset: 0x08      */
    __IO uint32_t PUPDR;    /*!< GPIO port pull-up/pull-down register,  Address offset: 0x0C      */
    __RO uint32_t IDR;      /*!< GPIO port input data register,         Address offset: 0x10      */
    __IO uint32_t ODR;      /*!< GPIO port output data register,        Address offset: 0x14      */
    __IO uint32_t BSRR;     /*!< GPIO port bit set/reset register,      Address offset: 0x18      */
    __IO uint32_t LCKR;     /*!< GPIO port configuration lock register, Address offset: 0x1C      */
    __IO uint32_t AFR[2];   /*!< GPIO alternate function registers,     Address offset: 0x20-0x24 */
}GPIO_TypeDef;

#define GPIOA ((GPIO_TypeDef *)0x40020000U)
#define GPIOB ((GPIO_TypeDef *)0x40020400U)
#define GPIOC ((GPIO_TypeDef *)0x40020800U)
#define GPIOD ((GPIO_TypeDef *)0x40020C00U)
#define GPIOE ((GPIO_TypeDef *)0x40021000U)
#define GPIOF ((GPIO_TypeDef *)0x40021400U)
#define GPIOG ((GPIO_TypeDef *)0x40021800U)
#define GPIOH ((GPIO_TypeDef *)0x40021C00U)
//----------------------------------------------------------------------------------------




//--------------------------------SYSCFG--------------------------------------------------
typedef struct
{
    __IO uint32_t MEMRMP;     /*!< SYSCFG memory remap register,                      Address offset: 0x00      */
    __IO uint32_t PMC;        /*!< SYSCFG peripheral mode configuration register,     Address offset: 0x04      */
    __IO uint32_t EXTICR[4];  /*!< SYSCFG external interrupt configuration registers, Address offset: 0x08-0x14 */
    uint32_t reserved[2];     /*!< Reserved,                                          Address offset: 0x18-0x1C */
    __IO uint32_t CMPCR;      /*!< SYSCFG Compensation cell control register,         Address offset: 0x20      */
    uint32_t reserved1[2];    /*!< Reserved,                                          Address offset: 0x24-0x28 */
    __IO uint32_t CFGR;       /*!< SYSCFG Configuration register,                     Address offset: 0x2C      */
}SYSCFG_TypeDef;

#define SYSCFG ((SYSCFG_TypeDef *) 0x40013800U)
//----------------------------------------------------------------------------------------




//--------------------------------EXTI----------------------------------------------------
typedef struct
{
    __IO uint32_t IMR;    /*!< EXTI Interrupt mask register,            Address offset: 0x00 */
    __IO uint32_t EMR;    /*!< EXTI Event mask register,                Address offset: 0x04 */
    __IO uint32_t RTSR;   /*!< EXTI Rising trigger selection register,  Address offset: 0x08 */
    __IO uint32_t FTSR;   /*!< EXTI Falling trigger selection register, Address offset: 0x0C */
    __IO uint32_t SWIER;  /*!< EXTI Software interrupt event register,  Address offset: 0x10 */
    __IO uint32_t PR;     /*!< EXTI Pending register,                   Address offset: 0x14 */
}EXTI_TypeDef;

#define EXTI ((EXTI_TypeDef *)0x40013C00U)
//----------------------------------------------------------------------------------------




//--------------------------------NVIC----------------------------------------------------
// Register names/offsets from CMSIS core_cm4.h (NVIC_Type); offsets are from NVIC base 0xE000E100
// NVIC_ISER
typedef struct{
    __IO uint32_t I[8];   /*!< NVIC Interrupt Set Enable Registers ISER0-ISER7,    Address offset: 0x000-0x01C */
}ISER_TypeDef;
#define NVIC_ISER ((ISER_TypeDef *) 0xE000E100U)

// NVIC_ICER
typedef struct{
    __IO uint32_t I[8];   /*!< NVIC Interrupt Clear Enable Registers ICER0-ICER7,  Address offset: 0x080-0x09C */
}ICER_TypeDef;
#define NVIC_ICER ((ICER_TypeDef *) 0XE000E180U)

// NVIC_ISPR
typedef struct {
    __IO uint32_t I[8];   /*!< NVIC Interrupt Set Pending Registers ISPR0-ISPR7,   Address offset: 0x100-0x11C */
}ISPR_TypeDef;
#define NVIC_ISPR ((ISPR_TypeDef *) 0xE000E200U)

// NVIC_ICPR
typedef struct {
    __IO uint32_t I[8];   /*!< NVIC Interrupt Clear Pending Registers ICPR0-ICPR7, Address offset: 0x180-0x19C */
}ICPR_TypeDef;
#define NVIC_ICPR ((ICPR_TypeDef *) 0xE000E280U)

// NVIC_IABR
typedef struct {
    __RO uint32_t I[8];   /*!< NVIC Interrupt Active bit Registers IABR0-IABR7,    Address offset: 0x200-0x21C */
}IABR_TypeDef;
#define NVIC_IABR ((IABR_TypeDef *) 0xE000E300U)

// NVIC_IPR
typedef struct {
    __IO uint8_t I[240];  /*!< NVIC Interrupt Priority Registers (8Bit wide),      Address offset: 0x300-0x3EF */
}IPR_TypeDef;
#define NVIC_IPR ((IPR_TypeDef *) 0xE000E400U)

#define NVIC_STIR (*(volatile uint32_t *) 0xE000EF00U)  /*!< NVIC Software Trigger Interrupt Register, Address offset: 0xE00 */
//----------------------------------------------------------------------------------------




//-----------------------------------ADC--------------------------------------------------
typedef struct
{
    __IO uint32_t SR;     /*!< ADC status register,                         Address offset: 0x00 */
    __IO uint32_t CR1;    /*!< ADC control register 1,                      Address offset: 0x04 */
    __IO uint32_t CR2;    /*!< ADC control register 2,                      Address offset: 0x08 */
    __IO uint32_t SMPR1;  /*!< ADC sample time register 1,                  Address offset: 0x0C */
    __IO uint32_t SMPR2;  /*!< ADC sample time register 2,                  Address offset: 0x10 */
    __IO uint32_t JOFR1;  /*!< ADC injected channel data offset register 1, Address offset: 0x14 */
    __IO uint32_t JOFR2;  /*!< ADC injected channel data offset register 2, Address offset: 0x18 */
    __IO uint32_t JOFR3;  /*!< ADC injected channel data offset register 3, Address offset: 0x1C */
    __IO uint32_t JOFR4;  /*!< ADC injected channel data offset register 4, Address offset: 0x20 */
    __IO uint32_t HTR;    /*!< ADC watchdog higher threshold register,      Address offset: 0x24 */
    __IO uint32_t LTR;    /*!< ADC watchdog lower threshold register,       Address offset: 0x28 */
    __IO uint32_t SQR1;   /*!< ADC regular sequence register 1,             Address offset: 0x2C */
    __IO uint32_t SQR2;   /*!< ADC regular sequence register 2,             Address offset: 0x30 */
    __IO uint32_t SQR3;   /*!< ADC regular sequence register 3,             Address offset: 0x34 */
    __IO uint32_t JSQR;   /*!< ADC injected sequence register,              Address offset: 0x38 */
    __RO uint32_t JDR1;   /*!< ADC injected data register 1,                Address offset: 0x3C */
    __RO uint32_t JDR2;   /*!< ADC injected data register 2,                Address offset: 0x40 */
    __RO uint32_t JDR3;   /*!< ADC injected data register 3,                Address offset: 0x44 */
    __RO uint32_t JDR4;   /*!< ADC injected data register 4,                Address offset: 0x48 */
    __RO uint32_t DR;     /*!< ADC regular data register,                   Address offset: 0x4C */
}ADC_TypeDef;


typedef struct{
    __IO uint32_t CSR;  /*!< ADC Common status register,                                 Address offset: ADC1 base address + 0x300 */
    __IO uint32_t CCR;  /*!< ADC common control register,                                Address offset: ADC1 base address + 0x304 */
    __IO uint32_t CDR;  /*!< ADC common regular data register for dual AND triple modes, Address offset: ADC1 base address + 0x308 */
}ADC_Common_TypeDef;

#define ADC1 ((ADC_TypeDef *)0x40012000U)
#define ADC2 ((ADC_TypeDef *)0x40012100U)
#define ADC3 ((ADC_TypeDef *)0x40012200U)

#define ADC_C ((ADC_Common_TypeDef*) 0x40012300U)

//----------------------------------------------------------------------------------------




//-----------------------------UART-------------------------------------------------------
typedef struct {
    __IO uint32_t SR;    /*!< USART Status register,                   Address offset: 0x00 */
    __IO uint32_t DR;    /*!< USART Data register,                     Address offset: 0x04 */
    __IO uint32_t BRR;   /*!< USART Baud rate register,                Address offset: 0x08 */
    __IO uint32_t CR1;   /*!< USART Control register 1,                Address offset: 0x0C */
    __IO uint32_t CR2;   /*!< USART Control register 2,                Address offset: 0x10 */
    __IO uint32_t CR3;   /*!< USART Control register 3,                Address offset: 0x14 */
    __IO uint32_t GTPR;  /*!< USART Guard time and prescaler register, Address offset: 0x18 */
}USART_TypeDef;

// UASRT

// REQUIRES APB2 CLOCK
#define USART_1 ((USART_TypeDef*)0x40011000U)
#define USART_6 ((USART_TypeDef*)0x40011400U)

// REQUIRES APB1 CLOCK
#define USART_2 ((USART_TypeDef*)0x40004400U)
#define USART_3 ((USART_TypeDef*)0x40004800U)
#define UART_4 ((USART_TypeDef*)0x40004C00U)
#define UART_5 ((USART_TypeDef*)0x40005000U)

//----------------------------------------------------------------------------------------




//---------------------------SYSTICK------------------------------------------------------
typedef struct {
    __IO uint32_t CTRL;   /*!< SysTick Control and Status Register, Address offset: 0x00 */
    __IO uint32_t LOAD;   /*!< SysTick Reload Value Register,       Address offset: 0x04 */
    __IO uint32_t VAL;    /*!< SysTick Current Value Register,      Address offset: 0x08 */
    __RO uint32_t CALIB;  /*!< SysTick Calibration Register,        Address offset: 0x0C */
}SYSTICK_TypeDef;

#define STK ((SYSTICK_TypeDef*)0xE000E010U)
//----------------------------------------------------------------------------------------




//--------------------------General Purpose Timers-------------------------------------

//--------------------------------TIM2 - TIM5------------------------------------------
typedef struct {
    __IO uint32_t CR1;    /*!< TIM control register 1,              Address offset: 0x00 */
    __IO uint32_t CR2;    /*!< TIM control register 2,              Address offset: 0x04 */
    __IO uint32_t SMCR;   /*!< TIM slave mode control register,     Address offset: 0x08 */
    __IO uint32_t DIER;   /*!< TIM DMA/interrupt enable register,   Address offset: 0x0C */
    __IO uint32_t SR;     /*!< TIM status register,                 Address offset: 0x10 */
    __IO uint32_t EGR;    /*!< TIM event generation register,       Address offset: 0x14 */
    __IO uint32_t CCMR1;  /*!< TIM capture/compare mode register 1, Address offset: 0x18 */
    __IO uint32_t CCMR2;  /*!< TIM capture/compare mode register 2, Address offset: 0x1C */
    __IO uint32_t CCER;   /*!< TIM capture/compare enable register, Address offset: 0x20 */
    __IO uint32_t CNT;    /*!< TIM counter register,                Address offset: 0x24 */
    __IO uint32_t PSC;    /*!< TIM prescaler,                       Address offset: 0x28 */
    __IO uint32_t ARR;    /*!< TIM auto-reload register,            Address offset: 0x2C */
    uint32_t res;         /*!< Reserved,                            Address offset: 0x30 */
    __IO uint32_t CCR1;   /*!< TIM capture/compare register 1,      Address offset: 0x34 */
    __IO uint32_t CCR2;   /*!< TIM capture/compare register 2,      Address offset: 0x38 */
    __IO uint32_t CCR3;   /*!< TIM capture/compare register 3,      Address offset: 0x3C */
    __IO uint32_t CCR4;   /*!< TIM capture/compare register 4,      Address offset: 0x40 */
    uint32_t res1;        /*!< Reserved,                            Address offset: 0x44 */
    __IO uint32_t DCR;    /*!< TIM DMA control register,            Address offset: 0x48 */
    __IO uint32_t DMAR;   /*!< TIM DMA address for full transfer,   Address offset: 0x4C */
}TIM2_5_TypeDef;

#define TIM2 ((TIM2_5_TypeDef *)0x40000000U)
#define TIM3 ((TIM2_5_TypeDef *)0x40000400U)
#define TIM4 ((TIM2_5_TypeDef *)0x40000800U)
#define TIM5 ((TIM2_5_TypeDef *)0x40000C00U)

#define TIM2_OR (*(volatile uint32_t *)0x40000050U)  /*!< TIM2 option register, Address offset: 0x50 */
#define TIM5_OR (*(volatile uint32_t *)0x40000C50U)  /*!< TIM5 option register, Address offset: 0x50 */


//------------------------------TIM9 - TIM14--------------------------------------
//------------------------------TIM9 and TIM12------------------------------------
typedef struct {
    __IO uint32_t CR1;    /*!< TIM control register 1,              Address offset: 0x00      */
    uint32_t res1;        /*!< Reserved,                            Address offset: 0x04      */
    __IO uint32_t SMCR;   /*!< TIM slave mode control register,     Address offset: 0x08      */
    __IO uint32_t DIER;   /*!< TIM DMA/interrupt enable register,   Address offset: 0x0C      */
    __IO uint32_t SR;     /*!< TIM status register,                 Address offset: 0x10      */
    __IO uint32_t EGR;    /*!< TIM event generation register,       Address offset: 0x14      */
    __IO uint32_t CCMR1;  /*!< TIM capture/compare mode register 1, Address offset: 0x18      */
    uint32_t res2;        /*!< Reserved,                            Address offset: 0x1C      */
    __IO uint32_t CCER;   /*!< TIM capture/compare enable register, Address offset: 0x20      */
    __IO uint32_t CNT;    /*!< TIM counter register,                Address offset: 0x24      */
    __IO uint32_t PSC;    /*!< TIM prescaler,                       Address offset: 0x28      */
    __IO uint32_t ARR;    /*!< TIM auto-reload register,            Address offset: 0x2C      */
    uint32_t res3;        /*!< Reserved,                            Address offset: 0x30      */
    __IO uint32_t CCR1;   /*!< TIM capture/compare register 1,      Address offset: 0x34      */
    __IO uint32_t CCR2;   /*!< TIM capture/compare register 2,      Address offset: 0x38      */
    uint32_t res4[5];     /*!< Reserved,                            Address offset: 0x3C-0x4C */
}TIM9_12_TypeDef;

#define TIM9 ((TIM9_12_TypeDef *) 0x40014000U)
#define TIM12 ((TIM9_12_TypeDef *)0x40001800U)


//------------------------------TIM 10/11/13/14-----------------------------------
typedef struct {
    __IO uint32_t CR1;    /*!< TIM control register 1,              Address offset: 0x00      */
    uint32_t res1;        /*!< Reserved,                            Address offset: 0x04      */
    uint32_t res5 ;       /*!< Reserved,                            Address offset: 0x08      */
    __IO uint32_t DIER;   /*!< TIM DMA/interrupt enable register,   Address offset: 0x0C      */
    __IO uint32_t SR;     /*!< TIM status register,                 Address offset: 0x10      */
    __IO uint32_t EGR;    /*!< TIM event generation register,       Address offset: 0x14      */
    __IO uint32_t CCMR1;  /*!< TIM capture/compare mode register 1, Address offset: 0x18      */
    uint32_t res2;        /*!< Reserved,                            Address offset: 0x1C      */
    __IO uint32_t CCER;   /*!< TIM capture/compare enable register, Address offset: 0x20      */
    __IO uint32_t CNT;    /*!< TIM counter register,                Address offset: 0x24      */
    __IO uint32_t PSC;    /*!< TIM prescaler,                       Address offset: 0x28      */
    __IO uint32_t ARR;    /*!< TIM auto-reload register,            Address offset: 0x2C      */
    uint32_t res3;        /*!< Reserved,                            Address offset: 0x30      */
    __IO uint32_t CCR1;   /*!< TIM capture/compare register 1,      Address offset: 0x34      */
    uint32_t res4[6];     /*!< Reserved,                            Address offset: 0x38-0x4C */
}TIM10_11_13_14_TypeDef;

#define TIM10 ((TIM10_11_13_14_TypeDef*)0x40014400U)
#define TIM11 ((TIM10_11_13_14_TypeDef*)0x40014800U)
#define TIM13 ((TIM10_11_13_14_TypeDef*)0x40001C00U)
#define TIM14 ((TIM10_11_13_14_TypeDef*)0x40002000U)

#define TIM11_OR (*(volatile uint32_t *)0x40014850U)  /*!< TIM11 option register, Address offset: 0x50 */
//-----------------------END OF GENERAL PURPOSE TIMERS----------------------------
//--------------------------------------------------------------------------------




//--------------------------Basic Timers--------------------------------------------------
//--------------------------TIM6 & TIM7---------------------------------------------------
typedef struct {
    __IO uint32_t CR1;   /*!< TIM control register 1,            Address offset: 0x00      */
    __IO uint32_t CR2;   /*!< TIM control register 2,            Address offset: 0x04      */
    uint32_t res1;       /*!< Reserved,                          Address offset: 0x08      */
    __IO uint32_t DIER;  /*!< TIM DMA/interrupt enable register, Address offset: 0x0C      */
    __IO uint32_t SR;    /*!< TIM status register,               Address offset: 0x10      */
    __IO uint32_t EGR;   /*!< TIM event generation register,     Address offset: 0x14      */
    uint32_t res2[3];    /*!< Reserved,                          Address offset: 0x18-0x20 */
    __IO uint32_t CNT;   /*!< TIM counter register,              Address offset: 0x24      */
    __IO uint32_t PSC;   /*!< TIM prescaler,                     Address offset: 0x28      */
    __IO uint32_t ARR;   /*!< TIM auto-reload register,          Address offset: 0x2C      */
}TIM6_7_TypeDef;

#define TIM6 ((TIM6_7_TypeDef*)0x40001000U)
#define TIM7 ((TIM6_7_TypeDef*)0x40001400U)

//----------------------------END OF BASIC TIMERS-----------------------------------------




//---------------------------Advanced-Control Timers--------------------------------------
//-----------------------------------TIM1 & TIM8------------------------------------------
typedef struct {
    __IO uint32_t CR1;    /*!< TIM control register 1,              Address offset: 0x00 */
    __IO uint32_t CR2;    /*!< TIM control register 2,              Address offset: 0x04 */
    __IO uint32_t SMCR;   /*!< TIM slave mode control register,     Address offset: 0x08 */
    __IO uint32_t DIER;   /*!< TIM DMA/interrupt enable register,   Address offset: 0x0C */
    __IO uint32_t SR;     /*!< TIM status register,                 Address offset: 0x10 */
    __IO uint32_t EGR;    /*!< TIM event generation register,       Address offset: 0x14 */
    __IO uint32_t CCMR1;  /*!< TIM capture/compare mode register 1, Address offset: 0x18 */
    __IO uint32_t CCMR2;  /*!< TIM capture/compare mode register 2, Address offset: 0x1C */
    __IO uint32_t CCER;   /*!< TIM capture/compare enable register, Address offset: 0x20 */
    __IO uint32_t CNT;    /*!< TIM counter register,                Address offset: 0x24 */
    __IO uint32_t PSC;    /*!< TIM prescaler,                       Address offset: 0x28 */
    __IO uint32_t ARR;    /*!< TIM auto-reload register,            Address offset: 0x2C */
    __IO uint32_t RCR;    /*!< TIM repetition counter register,     Address offset: 0x30 */
    __IO uint32_t CCR1;   /*!< TIM capture/compare register 1,      Address offset: 0x34 */
    __IO uint32_t CCR2;   /*!< TIM capture/compare register 2,      Address offset: 0x38 */
    __IO uint32_t CCR3;   /*!< TIM capture/compare register 3,      Address offset: 0x3C */
    __IO uint32_t CCR4;   /*!< TIM capture/compare register 4,      Address offset: 0x40 */
    __IO uint32_t BDTR;   /*!< TIM break and dead-time register,    Address offset: 0x44 */
    __IO uint32_t DCR;    /*!< TIM DMA control register,            Address offset: 0x48 */
    __IO uint32_t DMAR;   /*!< TIM DMA address for full transfer,   Address offset: 0x4C */

}AC_TIM1_8_TypeDef;

#define TIM1 ((AC_TIM1_8_TypeDef*)0x40010000U)
#define TIM8 ((AC_TIM1_8_TypeDef*)0x40010400U)

//---------------------------END OF ADVANCED CONTROL TIMERS----------------------------------------
//-------------------------------END OF TIMERS------------------------------------------------




//----------------------------Independent Watchdog Timers-------------------------------------------

typedef struct
{
  __IO uint32_t KR;   /*!< IWDG Key register,       Address offset: 0x00 */
  __IO uint32_t PR;   /*!< IWDG Prescaler register, Address offset: 0x04 */
  __IO uint32_t RLR;  /*!< IWDG Reload register,    Address offset: 0x08 */
  __IO uint32_t SR;   /*!< IWDG Status register,    Address offset: 0x0C */
} IWDG_TypeDef;

#define IWDG ((IWDG_TypeDef*)0x40003000U)



//----------------------------Serial Peripheral Interface (SPI)------------------------------------

typedef struct
{
  __IO uint32_t CR1;        /*!< SPI control register 1 (not used in I2S mode),      Address offset: 0x00 */
  __IO uint32_t CR2;        /*!< SPI control register 2,                             Address offset: 0x04 */
  __IO uint32_t SR;         /*!< SPI status register,                                Address offset: 0x08 */
  __IO uint32_t DR;         /*!< SPI data register,                                  Address offset: 0x0C */
  __IO uint32_t CRCPR;      /*!< SPI CRC polynomial register (not used in I2S mode), Address offset: 0x10 */
  __IO uint32_t RXCRCR;     /*!< SPI RX CRC register (not used in I2S mode),         Address offset: 0x14 */
  __IO uint32_t TXCRCR;     /*!< SPI TX CRC register (not used in I2S mode),         Address offset: 0x18 */
  __IO uint32_t I2SCFGR;    /*!< SPI_I2S configuration register,                     Address offset: 0x1C */
  __IO uint32_t I2SPR;      /*!< SPI_I2S prescaler register,                         Address offset: 0x20 */
} SPI_TypeDef;

// REQUIRES APB2 CLOCK
#define SPI1 ((SPI_TypeDef *)0x40013000U)
#define SPI4 ((SPI_TypeDef *)0x40013400U)

// REQUIRES APB1 CLOCK
#define SPI2 ((SPI_TypeDef *)0x40003800U)
#define SPI3 ((SPI_TypeDef *)0x40003C00U)
//-------------------------------------------------------------------------------------------------




//----------------------------Inter-integrated Circuit Interface (I2C)-----------------------------

typedef struct
{
  __IO uint32_t CR1;        /*!< I2C Control register 1,     Address offset: 0x00 */
  __IO uint32_t CR2;        /*!< I2C Control register 2,     Address offset: 0x04 */
  __IO uint32_t OAR1;       /*!< I2C Own address register 1, Address offset: 0x08 */
  __IO uint32_t OAR2;       /*!< I2C Own address register 2, Address offset: 0x0C */
  __IO uint32_t DR;         /*!< I2C Data register,          Address offset: 0x10 */
  __IO uint32_t SR1;        /*!< I2C Status register 1,      Address offset: 0x14 */
  __IO uint32_t SR2;        /*!< I2C Status register 2,      Address offset: 0x18 */
  __IO uint32_t CCR;        /*!< I2C Clock control register, Address offset: 0x1C */
  __IO uint32_t TRISE;      /*!< I2C TRISE register,         Address offset: 0x20 */
  __IO uint32_t FLTR;       /*!< I2C FLTR register,          Address offset: 0x24 */
} I2C_TypeDef;

// REQUIRES APB1 CLOCK
#define I2C1 ((I2C_TypeDef *)0x40005400U)
#define I2C2 ((I2C_TypeDef *)0x40005800U)
#define I2C3 ((I2C_TypeDef *)0x40005C00U)
//-------------------------------------------------------------------------------------------------




//----------------------------Window Watchdog (WWDG)-----------------------------------------------

typedef struct
{
  __IO uint32_t CR;   /*!< WWDG Control register,       Address offset: 0x00 */
  __IO uint32_t CFR;  /*!< WWDG Configuration register, Address offset: 0x04 */
  __IO uint32_t SR;   /*!< WWDG Status register,        Address offset: 0x08 */
} WWDG_TypeDef;

// REQUIRES APB1 CLOCK
#define WWDG ((WWDG_TypeDef *)0x40002C00U)
//-------------------------------------------------------------------------------------------------


#endif