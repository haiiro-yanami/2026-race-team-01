#include "zf_common_headfile.h"
#include "pid.h"

PID_Pos M1;
PID_Pos M2;

int16 encoder_data_2 = 0;
int16 encoder_data_3 = 0;

//最大值限制 
float max_value(float x, float max)
{
    if (x > max) return max;
    return x;
}

//限制最大和最小值 
float limit_value(float x, float max, float min)
{
    if (x > max) return max;
    if (x < min) return min;
    else return x;
}

//编码器初始化 
void encoder_init(PID_Pos *p1, PID_Pos *p2)
{
    encoder_dir_init(ENCODER_2, ENCODER_2_A, ENCODER_2_B);
    encoder_dir_init(ENCODER_3, ENCODER_3_A, ENCODER_3_B);

    p1->flag = ENCODER_2;
    p2->flag = ENCODER_3;

    encoder_clear_count(p1->flag);
    encoder_clear_count(p2->flag);
}

//重置i,e1,out参数 
void PID_PosReset(PID_Pos *p)
{
    p->i_term = 0.0f;
    p->e1 = 0.0f;
    p->out = 0.0f;
}

//初始化pid各参数  kp  ki  kd  轮子  duty_max  积分上下限
void PID_PosInit(PID_Pos *p     ,  float out_max, float i_max, float i_min,
                 float kp       ,  float ki     , float kd    )
{
    p->kp = kp           ; p->ki = ki           ; p->kd = kd;
    p->out_max = out_max ; p->i_max = i_max     ; p->i_min = i_min     ;
    p->measured = 0;
    PID_PosReset(p);
}

void all_pid_init (void)
{
    PID_PosInit(&M1,   3000.0f,   3000.0f, -3000.0f,//        kp    ki    kd
/*              轮子    duty_max    积分上下限         */ 20.0f, 0.4f, 15.0f);

    PID_PosInit(&M2,   3000.0f,   3000.0f, -3000.0f,//        kp    ki    kd
/*              轮子    duty_max    积分上下限         */ 20.0f, 0.4f, 15.0f);
}

//    根据“目标速度”和“实际速度”，完成一次位置式 PID 计算，得到本次应该设置的 PWM 输出
//    同时更新供下一次使用的状态。
float PID_PosStep(PID_Pos *p, float target)
{
    float   e  ,  p_term  ,  d_term ;
//      当前误差    p项        d项
    p->measured = encoder_get_count(p->flag);
    encoder_clear_count(p->flag);

    if (p == &M2)
    {
        p->measured = -p->measured;
    }

    e = target - p->measured ;

    p_term = p->kp * e;
    d_term = p->kd * (e - p->e1);

    p->i_term += p->ki * e;

    p->i_term = limit_value(p->i_term, p->i_max, p->i_min);


    p->out = limit_value(p_term + p->i_term + d_term,
                         p->out_max, 0.0f);

    p->e1 = e;

    return p->out;          //不要加，直接赋值
}

