/*
 * image.c
 *
 *  Created on: 2026年11月26日
 *      Author: cosypoo
 */
#include "image.h"

uint8 bin_image[MT9V03X_H][MT9V03X_W];
int16  line_left[MT9V03X_H];
int16  line_right[MT9V03X_H];
int16  line_mid[MT9V03X_H];
int16  weighted_center = MT9V03X_W / 2;
int16  image_error = 0;
uint8  line_valid  = 0;

uint8 er=BIN_THRSEH;

uint8 element_state=0;   //0为正常  1为十字  2为圆环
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
    weighted_center = MT9V03X_W / 2;
    image_error = 0;
    line_valid = 0;
}
static uint8 otsu_threshold() //大津法
{
    int32 hist[256]={0} ; //直方图
    uint16 r, c;
    int32 N=0; //灰度像素个数
    int32 sumAll=0; //灰度总和
    uint8 u; //平均灰度值
    uint32 n0=0; //暗类个数
    uint32 s0=0; //暗类灰度和
    uint32 n1=0; //亮类个数
    uint32 s1=0; //亮类灰度和
 //灰度差值
    float u0=0,u1=0,w0=0,w1=0,   diff=0,  g=0,gMax=-1;
    uint8 bestT= BIN_THRSEH; //用BIN_THRSEH兜底
    for (r = ROI_ROW_START; r <= ROI_ROW_END; r++) //求出直方图hist
    {
        for (c = 0; c < MT9V03X_W; c++)
        {
            hist[ mt9v03x_image[r][c]]++;

        }
    }
    uint16 k;
for(k=0;k<=255;k++) //求灰度个数与灰度和
{
    N+=hist[k];
    sumAll+=k*hist[k];
}
uint16 t;
for(t=0;t<=255;t++) //算g
{
        n0 += hist[t];
        s0 += t * hist[t];
        n1 = N - n0;
        s1 = sumAll - s0;
        if (n0 == 0)
            continue;
        if (n1 == 0)
            break; //除零保护
        u0 = (float) s0 / n0;
        u1 = (float) s1 / n1;
        w0 = (float) n0 / N;
        w1 = (float) n1 / N;
        diff = u0 - u1;
        g = w0 * w1 * diff * diff;    //公式
        if (g >= gMax)
        {
            gMax = g;
            bestT = t;

    }
}
 return bestT;

}
 void binarize(void) //二值化
{
    uint16 r, c;
    for (r = ROI_ROW_START; r < 50; r++)
        for (c = 0; c < MT9V03X_W; c++)
        {
            if (mt9v03x_image[r][c]>er+10)
                bin_image[r][c]=255; //白
                    else
                    bin_image[r][c] = 0; //黑
                }
    for (r = 50; r <= ROI_ROW_END; r++)
        for (c = 0; c < MT9V03X_W; c++)
        {
            if (mt9v03x_image[r][c]>er)
                bin_image[r][c]=255; //白
                    else
                    bin_image[r][c] = 0; //黑
                }
}
static void find_base (void)
{
    uint16 r;
    uint16 c;
    int16 l = -1, rt = -1;

    uint8 wide_cnt=0;
    for (r = ROI_ROW_START; r <= ROI_ROW_END; r++)
    {
        l = -1; //左右基点列号
        rt = -1;
        for (c = 0; c < MT9V03X_W; c++) //左扫找左基点
        {
            if (bin_image[r][c] == 255)
            {
                l = (int) c;
                break;
            }
        }
        for(c=MT9V03X_W-1;c>=0;c--) //右扫找右基点
                {
                    if(bin_image[r][c]==255)
                    {
                        rt=c;
                        break;
                    }
                }

   line_left[r]=l;      //3道检验通过才可以
  line_right[r]=rt;
  line_mid[r]=(rt+l)/2;
   wide_cnt=0;
   element_state=0;
          }
    }
static void weighted_mid (void)
{
    uint16 r;
    int32 sum = 0; //加权和
    int32 wsum = 0; //权重和
    int16 w; //权重
    for (r = ROI_ROW_START; r <= ROI_ROW_END; r++)
    {
        if (line_mid[r] == -1)continue;
            w = (int16) (r - ROI_ROW_START + 1); //行号越大权重越大
        sum += (int32) w * line_mid[r];
        wsum += w;
    }
    if (wsum > 0)
    {
        weighted_center = (int16) (sum / wsum); //加权平均
        line_valid = 1;

    }
    else
    {
        line_valid = 0;
        weighted_center = MT9V03X_W / 2;
    }

}

void image_process(void)
{   er=otsu_threshold();
    binarize();
    find_base();
    weighted_mid();

if (line_valid == 1)
{
    image_error = weighted_center - (MT9V03X_W / 2);
}
else
{
    image_error = 0;
}

    }

