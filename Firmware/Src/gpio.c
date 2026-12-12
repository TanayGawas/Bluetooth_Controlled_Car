#include "../Inc/gpio.h"
#include "../Inc/opr.h"
#include <stdint.h>

#define GPIO_BASE ((uint32_t)0x40020000U)


// SETUP GPIO
void GPIO_init(gpio_config_t *gpio_cfg)
{

    if(gpio_cfg->PORT == NULL)
    {
        return; // call Default Handler for Debugging
    }

    SET_BIT(RCC->AHB1ENR, gpio_cfg->PORT_NAME);

    // WRITE GPIO CONFIGURATIONS

    // MODE SELECTION
    gpio_cfg->PORT->MODER |= (gpio_cfg->MODER<<gpio_cfg->PIN_NO*2);

    // only require if output is enable
    if(gpio_cfg->MODER != GPIO_INPUT_MODE )
    {
    // OUTPUT TYPE SELECTION
    gpio_cfg->PORT->OTYPER |= (gpio_cfg->OTYPER<<gpio_cfg->PIN_NO);

    // OUTPUT SPEED  SELECTION
    gpio_cfg->PORT->OSPEEDR |= (gpio_cfg->OSPEEDR<<gpio_cfg->PIN_NO*2);
    }


    // PORT PULL-UP or PULL-DOWN SELECTION
    gpio_cfg->PORT->PUPDR |=  (gpio_cfg->PUPDR<<gpio_cfg->PIN_NO*2);

    if(gpio_cfg->MODER == GPIO_ALTERNATE_FUNCTION_MODE)
    {
        if(gpio_cfg->PIN_NO>7)
            gpio_cfg->PORT->AFR[(gpio_cfg->PIN_NO)/8U] |= (gpio_cfg->AFRX<<(gpio_cfg->PIN_NO-8U)*4);
        else
            gpio_cfg->PORT->AFR[(gpio_cfg->PIN_NO)/8U] |= (gpio_cfg->AFRX<<(gpio_cfg->PIN_NO)*4);
    }
}


// RESET GPIO PORT
void GPIO_deinit(GPIOX_t PORT_NAME)
{

    SET_BIT(RCC->AHB1RSTR, PORT_NAME);
    RST_BIT(RCC->AHB1RSTR,PORT_NAME );
}


// READ PIN
pin_level_t GPIO_read_pin( gpio_config_t *gpio_cfg)
{
    if(gpio_cfg->PORT->IDR & (1U<<gpio_cfg->PIN_NO))
        return GPIO_PIN_HIGH;

    return GPIO_PIN_LOW;
}


void GPIO_set_pin( gpio_config_t *gpio_cfg)
{
    if(gpio_cfg->MODER == GPIO_GENERAL_PURPOSE_OUTPUT_MODE)
        gpio_cfg->PORT->BSRR = (1U<<gpio_cfg->PIN_NO);
}


void GPIO_clear_pin( gpio_config_t *gpio_cfg)
{
    if(gpio_cfg->MODER == GPIO_GENERAL_PURPOSE_OUTPUT_MODE)
        gpio_cfg->PORT->BSRR = (1U<<(gpio_cfg->PIN_NO+16U));
}

void GPIO_toggle_pin(gpio_config_t *gpio_cfg)
{
    if(gpio_cfg->MODER == GPIO_GENERAL_PURPOSE_OUTPUT_MODE)
        gpio_cfg->PORT->ODR ^= (1U<<gpio_cfg->PIN_NO);
}


// WRITE FULL PORT
void GPIO_write_port(gpio_config_t *gpio_cfg, uint32_t gpio_out_data)
{
    gpio_cfg->PORT->ODR = gpio_out_data;
}

uint32_t GPIO_read_port(gpio_config_t *gpio_cfg)
{
    return gpio_cfg->PORT->IDR;
}







