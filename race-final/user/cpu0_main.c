#include "zf_common_headfile.h"
#include "isr_config.h"
#include "image.h"
#include "motor.h"
#include "pid.h"
#include "Servo.h"

#pragma section all "cpu0_dsram"

#define SERVO_KP        -2.2f   // 舵机比例：每 1 像素误差 -> 舵机 duty 变化量
#define SERVO_DEAD      2       // 误差死区（像素），|error| < 2 时舵机回中

int core0_main(void)
{
    // 系统初始化
    clock_init();
    debug_init();
    system_delay_init();

    // 各模块初始化
    image_init();               // 图像缓存清零
    motor_init();               // 电机 PWM / 方向脚
    encoder_init(&M1, &M2);     // 编码器（绑定 M1 / M2）
    all_pid_init();             // 速度环 PID 参数
    servo_init();               // 舵机 PWM

    encoder_clear_count(M1.flag);
    encoder_clear_count(M2.flag);

    // 摄像头初始化，失败重试
    while (mt9v03x_init())
    {
        system_delay_ms(500);
    }

    // 10ms 定时中断：跑电机速度环
    pit_ms_init(CCU60_CH0, CONTROL_PERIOD_MS);
    cpu_wait_event_ready();

    // 主循环：一帧图像 -> 图像处理 -> 打舵机
    while (TRUE)
    {
        if (mt9v03x_finish_flag)
        {
            int16 err;
            int16 servo_duty;

            mt9v03x_finish_flag = 0;    // 清标志
            image_process();            // 图像处理

            // 舵机
            err = image_error;
            if (err > -SERVO_DEAD && err < SERVO_DEAD)
            {
                err = 0;                // 小误差不动
            }
            servo_duty = (int16)SERVO_PWMMID + (int16)(SERVO_KP * err);
            if (servo_duty < (int16)SERVO_PWMMIN) servo_duty = (int16)SERVO_PWMMIN;   // 限幅
            if (servo_duty > (int16)SERVO_PWMMAX) servo_duty = (int16)SERVO_PWMMAX;
            servo_ctrl((uint16)servo_duty);
        }
    }
}

IFX_INTERRUPT(cc60_pit_ch0_isr, 0, CCU6_0_CH0_ISR_PRIORITY)
{
    interrupt_global_enable(0);
    pit_clear_flag(CCU60_CH0);

    motor_run(&M1, &M2);
}

#pragma section all restore
