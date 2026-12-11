#include "zf_common_headfile.h"
#pragma section all "cpu0_dsram"
#include "pid.h"
#include "motor.h"

//初始化电机 
void motor_init(void)
{
    gpio_init( DIR_2 , GPO , 0 , GPO_PUSH_PULL );
    gpio_init( DIR_1 , GPO , 1 , GPO_PUSH_PULL );
    pwm_init( PWM_1 , 17000 , 0 );
    pwm_init( PWM_2 , 17000 , 0 );
    uart_write_string(DEBUG_UART_INDEX, "INIT OK\r\n");
}

//左右马达一起跑 
void motor_run(PID_Pos* p1 , PID_Pos* p2)
{
    PID_PosStep(p1, TARGET_SPEED_LEFT);
    PID_PosStep(p2, TARGET_SPEED_RIGHT);

    gpio_set_level(DIR_2,0);
    gpio_set_level(DIR_1,1);  //正


    pwm_set_duty(PWM_1, (uint32)p1->out);
    pwm_set_duty(PWM_2, (uint32)p2->out);

}

#pragma section all restore
