#include "../Inc/led_ldr.h"

static void Idicator_Fading(Indicator_Status Turning_Dir_)
{
    if(Turning_Dir_ == LEFT_LED_INDICATOR)
    {
        for(int j=0;j<3;j++)
        {
            // to go from 0 to 100%
        for(int i=0;i<1000;i+=20)
        {
            TIM3->CCR3=i;
            delay_ms(5);
        }

        for(int i=980;i>=0;i-=20)
        {
    	    TIM3->CCR3=i;
    	    delay_ms(5);
        }
        }
    }

    if(Turning_Dir_ == RIGHT_LED_INDICATOR)
    {
    for(int j=0;j<3;j++)
        {
            // to go from 0 to 100%
        for(int i=0;i<1000;i+=20)
        {
            TIM3->CCR4=i;
            delay_ms(5);
        }

        for(int i=980;i>=0;i-=20)
        {
    	    TIM3->CCR4=i;
    	    delay_ms(5);
        }
        }
    }
}


void Headlight_init()
{
    gpio_config_t HEAD_LIGHT_LED ={
        .MODER = GPIO_GENERAL_PURPOSE_OUTPUT_MODE,
        .PIN_NO = 3,
        .PORT_NAME = GPIO__C,
        .PORT = GPIOC
    };
    GPIO_init(&HEAD_LIGHT_LED);
}

static void HeadLigh_On()
{
    GPIOC->BSRR = (1U<<3);
}

static void HeadLight_Off()
{
    GPIOC->BSRR = (1U<<19);
}

void LDR_init()
{
    gpio_config_t LDR_INPUT = {
        .MODER = GPIO_INPUT_MODE,
        .PIN_NO = 0,
        .PORT_NAME = GPIO__A,
        .PORT = GPIOA
    };
    GPIO_init(&LDR_INPUT);
}

void LDR_Check_Headlight_Control()
{
    if(GPIOA->IDR & (1U<<0))
        HeadLigh_On();
    else
        HeadLight_Off();
}

void Indicator_init()
{
    // USING TIMERS TO GAVE A FADING EFFECT TO THE SIGNAL INDICATOR


    // TIMER2_CH3
    gpio_config_t LEFT_PB0 = {
        .AFRX = AF2,
        .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
        .PORT_NAME = GPIO__B,
        .PORT = GPIOB,
        .PIN_NO = 0
    };

    // TIMER2_CH4
    gpio_config_t RIGHT_PB1 = {
        .AFRX = AF2,
        .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
        .PORT_NAME = GPIO__B,
        .PORT = GPIOB,
        .PIN_NO = 1
    };

    GPIO_init(&LEFT_PB0);
    GPIO_init(&RIGHT_PB1);
}

void Right_Signal_Indicator()
{
        Idicator_Fading(RIGHT_LED_INDICATOR);
}

void Left_Signal_Indicator()
{
        Idicator_Fading(LEFT_LED_INDICATOR);
}