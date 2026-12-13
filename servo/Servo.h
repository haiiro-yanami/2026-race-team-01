/*
 * Servo.h
 *
 *  Created on: 2026Äê11ÔÂ24ÈÕ
 *      Author: cosypoo
 */

#ifndef CODE_SERVO_H_
#define CODE_SERVO_H_
#include "zf_common_headfile.h"

#define SERVO_PWMMID 780
#define SERVO_PWMMAX 860
#define SERVO_PWMMIN 695

extern uint16 real;
extern  uint16 pwm;

void servo_init(void);
void servo_ctrl(uint16 pwm);
#endif /* CODE_SERVO_H_ */
