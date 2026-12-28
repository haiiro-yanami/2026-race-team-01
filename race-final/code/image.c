/*
 * image.c
 *
 *  Created on: 2026年11月26日
 *      Author: cosypoo
 */
#include "image.h"

uint8 bin_image[MT9V03X_H][MT9V03X_W];
int16 line_left[MT9V03X_H];
int16 line_right[MT9V03X_H];
int16 line_mid[MT9V03X_H];
int16 line_width[MT9V03X_H];
int16 r_center = MT9V03X_W / 2;
int16 image_error = 0;       //这两个都是标志位
uint8 line_valid = 0;
uint8 c_state = 0;

Point r_D;
Point r_B;
Point l_A;
uint8 er = BIN_THRSEH;
uint8 f = WIDTH_FAR;
uint8 n = WIDTH_NEAR;

void image_init (void) //清数组
{
    uint16 r, c;
    for (r = 0; r < MT9V03X_H; r++)
    {
        for (c = 0; c < MT9V03X_W; c++)
        {
            bin_image[r][c] = 0;
        }
        line_left[r] = -1;
        line_right[r] = -1;
        line_mid[r] = -1;
    }
    r_center = MT9V03X_W / 2;
    image_error = 0;
    line_valid = 0;

}
uint8 otsu_threshold ()  //大津法
{
    int32 hist[256] = {0}; //直方图
    uint16 r, c;
    int32 N = 0; //灰度像素个数
    int32 sum = 0; //灰度总和
    uint8 u; //平均灰度值
    uint32 n0 = 0;    //暗类个数
    uint32 s0 = 0;     //暗类灰度和
    uint32 n1 = 0;    //亮类个数
    uint32 s1 = 0;     //亮类灰度和

    float u0 = 0, u1 = 0, w0 = 0, w1 = 0, diff = 0, g = 0, gMax = -1;
    uint8 bestT = BIN_THRSEH; //用BIN_THRSEH兜底
    for (r = ROW_START; r <= ROW_END; r++) //求出直方图hist
    {
        for (c = 0; c < MT9V03X_W; c++)
        {
            hist[mt9v03x_image[r][c]]++;

        }
    }
    uint16 k;
    for (k = 0; k <= 255; k++) //求灰度个数与灰度和
    {
        N += hist[k];
        sum += k * hist[k];
    }
    uint16 t;
    for (t = 0; t <= 255; t++) //算g
    {
        n0 += hist[t];
        s0 += t * hist[t];
        n1 = N - n0;
        s1 = sum - s0;
        if (n0 == 0)
            continue;
        if (n1 == 0)
            break;
        u0 = (float) s0 / n0;
        u1 = (float) s1 / n1;
        w0 = (float) n0 / N;
        w1 = (float) n1 / N;
        diff = u0 - u1;
        g = w0 * w1 * diff * diff;
        if (g >= gMax)
        {
            gMax = g;
            bestT = t;

        }
    }
    return bestT;

}
void binarize (void) //二值化
{
    uint16 r, c;
    for (r = ROW_START; r < 50; r++)
        for (c = 0; c < MT9V03X_W; c++)
        {
            if (mt9v03x_image[r][c] > er + 20)   //fenduan
                bin_image[r][c] = 255;
            else
                bin_image[r][c] = 0;
        }
    for (r = 50; r <= ROW_END; r++)
        for (c = 0; c < MT9V03X_W; c++)
        {
            if (mt9v03x_image[r][c] > er)
                bin_image[r][c] = 255;
            else
                bin_image[r][c] = 0;
        }
}
void width_road (void)
{
    uint16 r;
    for (r = ROW_START; r <= ROW_END; r++)
    {
        line_width[r] = f + (int16) ((r - ROW_START) * (n-f) / (ROW_END - ROW_START));
    }

}
void find_base (void)     //左右扫法
{
    uint16 r;
    int16 c;
    int16 l = -1, rt = -1;
    for (r = ROW_START; r <= ROW_END; r++)
    {
        l = -1; //左右列号
        rt = -1;
        for (c = 0; c < MT9V03X_W; c++)
        {
            if (bin_image[r][c] == 255)
            {
                l = (int) c;
                break;
            }
        }
        for (c = MT9V03X_W - 1; c >= 0; c--)
        {
            if (bin_image[r][c] == 255)
            {
                rt = c;
                break;
            }
        }
        if (l != -1 && rt != -1 && rt > l)
        {
            line_left[r] = l;
            line_right[r] = rt;
            line_mid[r] = (l + rt) / 2;
        }
        else
        {
            line_left[r] = -1;
            ;
            line_right[r] = -1;
            line_mid[r] = -1;
        }
    }
}
void find_base2 (void)         //最长白列法
{
    uint16 r, c;
    int16 run_top, best_top, best_bottom;
    int16 best_len, len;

    static int16 col_top[MT9V03X_W];                     // 每列最长上端行号
    static int16 col_bottom[MT9V03X_W];      //下端行号
    static uint8 col_valid[MT9V03X_W];

    for (c = 0; c < MT9V03X_W; c++)
    {
        run_top = -1;                              // 当前白段还没开始
        best_len = 0;
        best_top = -1;
        best_bottom = -1;
        col_valid[c] = 0;

        for (r = ROW_START; r <= ROW_END; r++)
        {
            if (bin_image[r][c] == 255)             // 白
            {
                if (run_top < 0)
                    run_top = (int16) r;             //记起点行号
            }
            else if (run_top >= 0)                   // 白段被黑格断  结束
            {
                len = (int16) (r - run_top);
                if (len > best_len)
                {
                    best_len = len;
                    best_top = run_top;
                    best_bottom = (int16) (r - 1);
                }
                run_top = -1;
            }
        }

        if (run_top >= 0)             //结尾处理
        {
            len = (int16) (ROW_END + 1 - run_top);
            if (len > best_len)
            {
                best_len = len;
                best_top = run_top;
                best_bottom = (int16) ROW_END;
            }
        }

        col_top[c] = best_top;
        col_bottom[c] = best_bottom;
        col_valid[c] = (best_len >= 8) ? 1 : 0;   // 长度够8才算
    }

    for (r = ROW_START; r <= ROW_END; r++)
    {
        line_left[r] = -1;
        line_right[r] = -1;

        for (c = 0; c < MT9V03X_W; c++)
        {
            if (col_valid[c] && col_top[c] <= r && col_bottom[c] >= r) // 当前r落在这段白里才可以
            {
                if (line_left[r] == -1)
                    line_left[r] = (int16) c; // 第一个有效列=左边线
                line_right[r] = (int16) c;
            }
        }

        if (line_left[r] != -1 && line_right[r] != -1 && line_right[r] > line_left[r])
            line_mid[r] = (line_left[r] + line_right[r]) / 2;
        else
            line_mid[r] = -1;
    }
}

void find_turn_right (void)        //找圆环中右的拐点
{
    uint16 r;
    int16 prevR, prevL, deltaL, deltaR;
    uint8 left_straight = 1;
    r_B.r = -1;
    r_B.c = -1;
    r_D.r = -1;
    r_D.c = -1;

    prevL = line_left[ROW_START];
    for (r = ROW_START + 1; r <= ROW_END; r++)
    {
        if (line_left[r] == -1 || prevL == -1)
        {
            left_straight = 0;         //丢线，不算直线
            break;
        }
        deltaL = line_left[r] - prevL;
        if (deltaL < 0)
            deltaL = -deltaL;
        if (deltaL > TURN)
        {
            left_straight = 0;         // 不算直线
            break;
        }
        prevL = line_left[r];
    }
    prevR = line_right[ROW_START];
    for (r = ROW_START + 1; r <= ROW_END; r++)
    {
        if (line_right[r] == -1 || prevR == -1)    // 右边丢线，不算
        {
            prevR = line_right[r];
            continue;
        }

        deltaR = line_right[r] - prevR;
        if (deltaR < 0)
            deltaR = -deltaR;

        if (deltaR > TURN && left_straight == 1)
        {
            if (r >= SPLIT)
            {
                r_B.r = (int16) r;
                r_B.c = line_right[r];
            }
            else
            {
                r_D.r = (int16) r;
                r_D.c = line_right[r];
            }
        }
        prevR = line_right[r];

    }

}
void find_turn_left (void)        //找圆环中左的拐点
{
    uint16 r;
    int16 prevR, prevL, deltaL, deltaR;
    uint8 right_straight = 1;
    l_A.r = -1;
    l_A.c = -1;

    prevR = line_right[ROW_START];
    for (r = ROW_START + 1; r <= ROW_END; r++)
    {
        if (line_right[r] == -1 || prevR == -1)
        {
            right_straight = 0;         // 丢线，不算直线
            break;
        }
        deltaR = line_right[r] - prevR;
        if (deltaR < 0)
            deltaR = -deltaR;
        if (deltaR > TURN)
        {
            right_straight = 0;         // 不算直线
            break;
        }
        prevR = line_right[r];
    }
    prevL = line_left[ROW_START];
    for (r = ROW_START + 1; r <= ROW_END; r++)
    {
        if (line_left[r] == -1 || prevL == -1)    // 右边丢线，不算
        {
            prevL = line_left[r];
            continue;
        }

        deltaL = line_left[r] - line_left[r - 3];
        if (deltaL < 0)
            deltaL = -deltaL;

        if (deltaL > TURN && right_straight == 1)
        {
            if (r < SPLIT)
            {
                l_A.r = (int16) r;
                l_A.c = line_left[r];
            }

        }
        prevL = line_left[r];

    }

}
void fill_line (Point p1, Point p2, int16 line[])      //两点补线
{
    uint16 r;
    Point a, b;    //a是远b近
    float k;

    if (p1.r == p2.r || p1.r == -1 || p1.c == -1 || p2.r == -1 || p2.c == -1)
        return;
    if (p1.r <= p2.r)
    {
        a = p1;
        b = p2;
    }
    else
    {
        a = p2;
        b = p1;
    }
    k = (float) (b.c - a.c) / (b.r - a.r);
    for (r = a.r; r <= b.r; r++)
    {

        line[r] = (int16) (a.c + k * (r - a.r));
    }
}
void weighted_mid (void)    //求实际的中心值偏差量
{
    uint16 r;
    int32 sum = 0; //加权和
    int32 wsum = 0; //权重和
    int16 w; //权重
    for (r = ROW_START; r <= ROW_END; r++)
    {
        if (line_mid[r] == -1)
            continue;
        w = (int16) (r - ROW_START + 1); //行号越大权重越大
        sum += (int32) w * line_mid[r];
        wsum += w;
    }
    if (wsum > 0)
    {
        r_center = (int16) (sum / wsum); //加权平均
        line_valid = 1;

    }
    else
    {
        line_valid = 0;
        r_center = MT9V03X_W / 2;
    }

}
void right_circle_fsm (void)
{
    static car_state circlea_state = RUN;
    static uint8 r_cnt = 0;
    uint16 r;
    uint16 cnt_left;
    static uint16 into_cnt = 0;
    static uint16 out_cnt = 0;
    static uint8 see_D = 0;
    static uint8 circle_done = 0;
    switch (circlea_state)
    {
        case RUN :
            c_state = 0;
            weighted_mid();
            if(circle_done == 0 && tick_ms >= CIRCEL_LOCK)   //一次圆环   CIRCEL_LOCK后才能进
            {cnt_left = 0;
            for (r = ROW_START; r <= 50; r++)
            {
                if (line_left[r] != -1 && line_left[r] <= 3)
                    cnt_left++;
            }
            if (r_D.c != -1 && r_D.r != -1 && cnt_left < 3)
            {
                if (see_D == 0)
                {
                    see_D = 1;
                    r_cnt = 0;

                }
                else if (see_D == 1)
                {
                    r_cnt = 0;
                }

                else
                {
                    r_cnt++;
                    if (r_cnt >= 5)
                    {
                        circlea_state = INTO_CIRCLE;
                        r_cnt = 0;
                        see_D = 0;
                    }
                }
            }
            else
            {
                r_cnt = 0;
                if (see_D == 1)
                    see_D = 2;

            }
            }
            break;
        case INTO_CIRCLE :

            c_state = 1;

            for (r = ROW_START; r <= ROW_END; r++)
            {
                if (r < CIRCLE_ROW_START)
                {
                    line_mid[r] = -1;
                    continue;
                }
                if (line_right[r] != -1)
                {
                    line_mid[r] = line_right[r] - line_width[r] / 2;
                }
                else
                    line_mid[r] = -1;
            }
            weighted_mid();
            if (r_D.c == -1)
            {
                into_cnt++;
                if (into_cnt >= 5)
                {
                    circlea_state = IN_CIRCLE;
                    into_cnt = 0;
                }
            }
            else
            {
                into_cnt = 0;
            }
            break;
        case IN_CIRCLE :
            c_state = 2;
            for (r = ROW_START; r < CIRCLE_ROW_START; r++)
                line_mid[r] = -1;

            weighted_mid();
            {
                uint16 near_ok = 0;

                for (r = SPLIT; r <= ROW_END; r++)
                {
                    if (line_left[r] != -1 && line_right[r] != -1 && (line_right[r] - line_left[r]) > 165)  // 行宽恢复直道量级
                    {
                        near_ok++;
                    }
                }

                if (near_ok >= 45)                           //至少45行
                {
                    out_cnt++;
                    if (out_cnt >= 3)                 // 连续 3 帧确认
                    {
                        circlea_state = OUT_CIRCLE;
                        out_cnt = 0;
                        see_D = 0;                          // 进 OUT先清零，等见到D再判消失
                    }
                }
                else
                {
                    out_cnt = 0;
                }
            }
            break;
        case OUT_CIRCLE :
            c_state = 3;
            if (see_D == 0)
            {
                for (r = ROW_START; r <= ROW_END; r++)
                {
                    if (line_right[r] != -1)
                        line_mid[r] = line_right[r] - line_width[r] / 2;
                    else
                        line_mid[r] = -1;
                }
                weighted_mid();

                if (r_D.c != -1 && r_D.r != -1)
                {
                    see_D = 1;
                    out_cnt = 0;
                }
            }
            else
            {
                weighted_mid();

                if (r_D.c == -1)                 // D 点消失
                {
                    out_cnt++;
                    if (out_cnt >= 5)            // 连续5回RUN
                    {
                        circlea_state = RUN;
                        out_cnt = 0;
                        see_D = 0;
                        circle_done = 1;
                    }
                }
                else
                {
                    out_cnt = 0;
                }
            }

            break;
    }
}
void image_process (void)
{
    er = otsu_threshold();
    uint16 r;

    binarize();
    find_base2();
    width_road();
    find_turn_right();
    right_circle_fsm();

    if (line_valid == 1)
    {
        image_error = r_center - (MT9V03X_W / 2);
    }
    else
    {
        image_error = 0;
    }

}

