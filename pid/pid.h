#ifndef PID_H
#define PID_H

#include "isr_config.h"
#include "zf_common_headfile.h"

#define ENCODER_2                   (TIM5_ENCODER)
#define ENCODER_2_A                 (TIM5_ENCODER_CH1_P10_3)
#define ENCODER_2_B                 (TIM5_ENCODER_CH2_P10_1)

#define ENCODER_3                   (TIM4_ENCODER)
#define ENCODER_3_A                 (TIM4_ENCODER_CH1_P02_8)
#define ENCODER_3_B                 (TIM4_ENCODER_CH2_P00_9)


#define CONTROL_PERIOD_MS   10
#define TARGET_SPEED_LEFT   250.0f
#define TARGET_SPEED_RIGHT  250.0f

typedef struct
{
    encoder_index_enum flag;
    float kp       ,  ki, kd  ;     //系数
    float out_min  ,  out_max ;     //输出限幅
    float i_min    ,  i_max   ;     //积分限幅
    volatile float    i_term  ;
    float e1;
    volatile float out;       // PID输出，当前电机函数还会乘20。
    volatile float measured;  // 本周期编码器计数；volatile不保证多字段同步。
} PID_Pos;

extern volatile float l_distance;
extern volatile float r_distance;

#define DIST_PER_PULSE              0.050f

extern int16 encoder_data_2;
extern int16 encoder_data_3;

extern PID_Pos  M1 ;
extern PID_Pos  M2 ;


float         max_value(float x, float max);
float         limit_value(float x, float max, float min);
void          encoder_init(PID_Pos * p1 ,PID_Pos *p2 );
void          all_pid_init    (void);

void PID_PosInit(PID_Pos *p,  float out_max  , float i_max , float i_min,
                              float kp       , float ki    , float kd    );


void          PID_PosReset    (PID_Pos *p);
float         PID_PosStep     (PID_Pos *p, float target);

#endif
