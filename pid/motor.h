#ifndef CODE_MOTOR_H_
#define CODE_MOTOR_H_
#include "pid.h"


#define PWM_1                 (ATOM0_CH1_P21_3)
#define PWM_2                 (ATOM0_CH3_P21_5)

#define DIR_1                   (P21_2)
#define DIR_2                   (P21_4)


void motor_init(void);
void motor_run(PID_Pos* p1 , PID_Pos* p2);


#endif
