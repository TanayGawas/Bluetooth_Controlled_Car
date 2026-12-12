#include"../Inc/motors.h"

static gpio_config_t INT1_PB12 = {
    .MODER = GPIO_GENERAL_PURPOSE_OUTPUT_MODE,
    .PIN_NO = 12,
    .PORT = GPIOB,
    .PORT_NAME = GPIO__B
};
static gpio_config_t INT2_PB2 = {
    .MODER = GPIO_GENERAL_PURPOSE_OUTPUT_MODE,
    .PIN_NO = 2,
    .PORT = GPIOB,
    .PORT_NAME = GPIO__B
};
static gpio_config_t INT3_PA1 = {
    .MODER = GPIO_GENERAL_PURPOSE_OUTPUT_MODE,
    .PIN_NO = 1,
    .PORT = GPIOA,
    .PORT_NAME = GPIO__A
};
static gpio_config_t INT4_PA4 = {
    .MODER = GPIO_GENERAL_PURPOSE_OUTPUT_MODE,
    .PIN_NO = 4,
    .PORT = GPIOA,
    .PORT_NAME = GPIO__A
};


// FUNCTIONS------------------------

static void Motor_accelerate()
{
        // to go from 0 to 100%
        for(int i=0;i<1000;i+=10)
        {
            TIM3->CCR1=i;
            TIM3->CCR2=i;
            delay_ms(7);
        }

}

static void Motor_deaccelerate()
{
   for(int i=999;i>=0;i-=10)
        {
            TIM3->CCR1=i;
            TIM3->CCR2=i;
            delay_ms(5);
        }
}

static void RIGHT_CONFIG()
{
    for(int i=0;i<451;i+=30)
    {
        TIM3->CCR1 = i*2;
        TIM3->CCR2 = i;
        delay_ms(5);
    }

    delay_ms(2000);

    for(int i=450;i>=0;i-=30)
    {
        TIM3->CCR1 = i*2;
        TIM3->CCR2 = i;
        delay_ms(5);
    }
}

static void LEFT_CONFIG()
{
for(int i=0;i<451;i+=30)
    {
        TIM3->CCR1 = i;
        TIM3->CCR2 = i*2;
        delay_ms(5);
    }

    delay_ms(2000);

    for(int i=450;i>=0;i-=30)
    {
        TIM3->CCR1 = i;
        TIM3->CCR2 = i*2;
        delay_ms(5);
    }
}

void MOTOR_init()
{

    // USING TIMERS TO GAVE A FADING EFFECT TO THE SIGNAL INDICATOR

    GPIO_init(&INT1_PB12);
    GPIO_init(&INT2_PB2);
    GPIO_init(&INT3_PA1);
    GPIO_init(&INT4_PA4);
    GPIO_clear_pin(&INT1_PB12);
    GPIO_clear_pin(&INT2_PB2);
    GPIO_clear_pin(&INT3_PA1);
    GPIO_clear_pin(&INT4_PA4);

    // TIMER2_CH3
    gpio_config_t TIM3CH1_PC6_LEFT_MOTOR = {
        .AFRX = AF2,
        .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
        .PORT_NAME = GPIO__C,
        .PORT = GPIOC,
        .PIN_NO = 6
    };

    // TIMER2_CH4
    gpio_config_t TIM3CH2_PC7_RIGHT_MOTOR = {
        .AFRX = AF2,
        .MODER = GPIO_ALTERNATE_FUNCTION_MODE,
        .PORT_NAME = GPIO__C,
        .PORT = GPIOC,
        .PIN_NO = 7
    };

    GPIO_init(&TIM3CH1_PC6_LEFT_MOTOR);
    GPIO_init(&TIM3CH2_PC7_RIGHT_MOTOR);
}

void MOTOR_FWD()
{
    GPIO_clear_pin(&INT1_PB12);
    GPIO_set_pin(&INT2_PB2);
    GPIO_clear_pin(&INT3_PA1);
    GPIO_set_pin(&INT4_PA4);
    Motor_accelerate();
}

void MOTOR_RWD()
{
    GPIO_set_pin(&INT1_PB12);
    GPIO_clear_pin(&INT2_PB2);
    GPIO_set_pin(&INT3_PA1);
    GPIO_clear_pin(&INT4_PA4);
    Motor_accelerate();
}

void MOTOR_RIGHT_TURN()
{

    MOTOR_STOP();
    //Right_Signal_Indicator();
    GPIO_set_pin(&INT2_PB2);
    GPIO_set_pin(&INT3_PA1);
    RIGHT_CONFIG();;
    GPIO_clear_pin(&INT2_PB2);
    GPIO_clear_pin(&INT3_PA1);
}

void MOTOR_LEFT_TURN()
{
    MOTOR_STOP();
    //Left_Signal_Indicator();
    GPIO_set_pin(&INT1_PB12);
    GPIO_set_pin(&INT4_PA4);
    LEFT_CONFIG();
    GPIO_clear_pin(&INT1_PB12);
    GPIO_clear_pin(&INT4_PA4);
}

void MOTOR_STOP()
{
    Motor_deaccelerate();
    GPIO_clear_pin(&INT1_PB12);
    GPIO_clear_pin(&INT2_PB2);
    GPIO_clear_pin(&INT3_PA1);
    GPIO_clear_pin(&INT4_PA4);
}
