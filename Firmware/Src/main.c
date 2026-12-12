
#include "../Inc/f446all.h"
#include <stdint.h>


char cmd_ch = '\0';
MODE_Type_t MODE_STATUS = STANDBY_MODE;
float accl;
uint8_t MODE_CHANGE_BIT = 0;
#define MS_1 (1150U)
//-------------------------------------MAIN-----------------------------------------
int main(void)
{

    Headlight_init();
    Indicator_init();
    MOTOR_init();
    SETUP_Timer3_PWM();
    LDR_init();
    ADXL_init();
    LCD_init();
    Bluetooth_init();
    MOTOR_STOP();
    LCD_Standby_Mode();
    while(1)
    {
       for(int i=0;i<101*MS_1;i++)  // to add slight delay between the different tasks
        {
            if(MODE_STATUS == STANDBY_MODE && MODE_CHANGE_BIT == 1)
            {
                MOTOR_STOP();
                LCD_Clean();
                LCD_Standby_Mode();
                ADXL_Caliberate();
                MODE_CHANGE_BIT = 0;
            }

            if(MODE_STATUS == ACTIVE_MODE)
            {

                if(MODE_CHANGE_BIT ==1)
                {
                    LCD_Clean();
                    ADXL_Caliberate();
                    MODE_CHANGE_BIT =0;
                }


                if((i==(50*MS_1) || i==(100*MS_1)) )
                {
                    if(cmd_ch == '2')
                    {
                        MOTOR_FWD();
                        cmd_ch = '\0';
                    }
                    else if(cmd_ch=='3')
                    {
                        Left_Signal_Indicator();
                        MOTOR_LEFT_TURN();
                        cmd_ch = '\0';
                    }
                    else if(cmd_ch=='1')
                    {
                        Right_Signal_Indicator();
                        MOTOR_RIGHT_TURN();
                        cmd_ch = '\0';
                    }
                    else if(cmd_ch=='4')
                    {
                        MOTOR_RWD();
                        cmd_ch = '\0';
                    }
                    else if (cmd_ch == '0')  {
                        MOTOR_STOP();
                        cmd_ch = '\0';
                    }
                    else {
                        cmd_ch = '\0';
                    }
                    accl = ADXL_Calculate_acceleration();
                    LCD_Display_acceleration();
                    if(accl > 5.1 || accl < (-5.1))
                        Bluetooth_Send_Speed_Warning();
                }


               if(i==(100*MS_1))
                    LDR_Check_Headlight_Control();
            }
            else {
                cmd_ch = '\0';
            }
       }
    }

}

void USART1_IRQHandler()
{
    if(USART_1->SR & (1U<<5))
    {
      char rx = USART_1->DR;
        if(rx == '2')
            cmd_ch = rx;
        else if (rx =='1')
            cmd_ch = rx;
        else if (rx =='3')
            cmd_ch = rx;
        else if (rx =='4')
            cmd_ch = rx;
        else if (rx == '0')
            cmd_ch = rx;
        else if (rx == 's' || rx == 'S')
        {
            if(MODE_STATUS == STANDBY_MODE)
                MODE_CHANGE_BIT = 1;
            MODE_STATUS = ACTIVE_MODE;
        }
        else if (rx == 'd')
        {
            if(MODE_STATUS == ACTIVE_MODE)
                MODE_CHANGE_BIT = 1;

            MODE_STATUS = STANDBY_MODE;
        }
        else
            return;
    }
}
