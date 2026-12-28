/*
 * Servo.c
 *
 *  Created on: 2026Äê11ÔÂ24ÈÕ
 *      Author: cosypoo
 */
#include "Servo.h"

uint16 pwm=SERVO_PWMMID;
uint16 real=SERVO_PWMMID;

void servo_init()
{
    pwm_init(ATOM1_CH1_P33_9,50,SERVO_PWMMID);

}
void servo_ctrl(uint16 pwm)
{
    if(pwm>SERVO_PWMMAX)
    {
      real=SERVO_PWMMAX;
  }
   else if(pwm<SERVO_PWMMIN)
    {
        real=SERVO_PWMMIN;
    }
    else
    {
      real=pwm;
    }
    pwm_set_duty(ATOM1_CH1_P33_9,real);
}
