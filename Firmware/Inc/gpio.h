#ifndef GPIO_H
#define GPIO_H
#include"stm32f446re.h"
#include <stdint.h>



//--------------------------------------ENUMERATIONS------------------------------------------------------------------


typedef enum{
    GPIO_PIN_LOW = 0,
    GPIO_PIN_HIGH =1
}pin_level_t;

typedef enum{
    GPIO__A = 0,
    GPIO__B = 1,
    GPIO__C = 2,
    GPIO__D = 3,
    GPIO__E = 4,
    GPIO__F = 5,
    GPIO__G = 6,
    GPIO__H = 7
}GPIOX_t ;

typedef enum {
    GPIO_INPUT_MODE = 0U,
    GPIO_GENERAL_PURPOSE_OUTPUT_MODE = 1U,
    GPIO_ALTERNATE_FUNCTION_MODE = 2U,
    GPIO_ANALOG_MODE = 3U
}gpio_mode_t;

typedef enum{
    GPIO_OUTPUT_PUSH_PULL = 0U,
    GPIO_OUTPUT_OPEN_DRAIN = 1U
}gpio_otype_t;

typedef enum{
    GPIO_LOW_SPEED = 0U,
    GPIO_MEDIUM_SPEED = 1U,
    GPIO_FAST_SPEED = 2U,
    GPIO_HIGH_SPEED = 3U
}gpio_ospeed_t;

typedef enum{
    GPIO_NO_PULL_UP_NO_PULL_DOWN = 0U,
    GPIO_PULL_UP = 1U,

}gpio_pupd_t;

typedef enum{
    AF0 = 0U,
    AF1 = 1U,
    AF2 = 2U,
    AF3 = 3U,
    AF4 = 4U,
    AF5 = 5U,
    AF6 = 6U,
    AF7 = 7U,
    AF8 = 8U,
    AF9 = 9U,
    AF10 = 10U,
    AF11 = 11U,
    AF12 = 12U,
    AF13 = 13U,
    AF14 = 14U,
    AF15 = 15U
}gpio_AFRX_t;


//--------------------------------------------STRUCTURES------------------------------------------------------------
typedef struct
{
    GPIO_TypeDef *PORT;
    GPIOX_t PORT_NAME;
    uint8_t PIN_NO;
    gpio_mode_t MODER;
    gpio_otype_t OTYPER;
    gpio_ospeed_t OSPEEDR;
    gpio_pupd_t PUPDR;
    uint8_t AFRX;
}gpio_config_t;

//-----------------------------------------------------------------------------------------------------------



//-----------------------------------------------------------------------------------------------------------
// HELPER FUNCTIONS
void GPIO_init(gpio_config_t *gpio_cfg);
void GPIO_deinit(GPIOX_t PORT_NAME);

pin_level_t GPIO_read_pin( gpio_config_t *gpio_cfg);
void GPIO_set_pin( gpio_config_t *gpio_cfg);
void GPIO_clear_pin( gpio_config_t *gpio_cfg);
void GPIO_toggle_pin( gpio_config_t *gpio_cfg);

void GPIO_write_port(gpio_config_t *gpio_cfg, uint32_t gpio_out_data);
uint32_t GPIO_read_port(gpio_config_t *gpio_cfg);


#endif