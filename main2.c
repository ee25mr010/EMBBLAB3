#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"
/**
 * main.c
 */
int main(void)
{
    SYSCTL_RCGC2_R |=   0x00000020;      // ENABLE CLOCK TO GPIOF
    GPIO_PORTF_LOCK_R = 0x4C4F434B;      // UNLOCK COMMIT REGISTER
    GPIO_PORTF_CR_R   = 0x1F;            // MAKE PORTF0 CONFIGURABLE
    GPIO_PORTF_DEN_R  = 0x1F;            // SET PORTF PINS 4 PIN
    GPIO_PORTF_DIR_R  = 0x0E;            // SET PORTF4 PIN AS INPUT USER SWITCH PIN
    GPIO_PORTF_PUR_R  = 0x11;            // PORTF4 IS PULLED UP
    GPIO_PORTF_DATA_R = 0x0;             // LED OFF

    uint8_t led_state = 0;

    while(1)
    {
        uint8_t SW2= GPIO_PORTF_DATA_R & 0X01;
        uint8_t SW1= GPIO_PORTF_DATA_R & 0x10;

           if(SW1==0|| SW2==0)
           {
               if(led_state<4)
                   led_state++;
               else
                   led_state =1;
           }

           if(led_state==1)
           {
               GPIO_PORTF_DATA_R=0X02;
           }
           if(led_state==2)
           {
               GPIO_PORTF_DATA_R=0X04;
           }
           if(led_state==3)
           {
               GPIO_PORTF_DATA_R=0X08;
           }
    }
}

