/*
 * image.h
 *
 *  Created on: 2026年11月26日
 *      Author: cosypoo
 */

#ifndef CODE_IMAGE_H_
#define CODE_IMAGE_H_

#include "zf_common_headfile.h"

#define BIN_THRSEH  229  //二维化阈值
#define ROI_ROW_START 25  //计算起始行
#define ROI_ROW_END (MT9V03X_H-3)//结束行
#define LINE_W_MIN    4    //白段的最小宽度
#define LINE_W_MAX    110  //白段的最大宽度
#define LINE_DELTA    30   //行与行之间白点最大间隔
#define CROSS_ROW_CNT  3   //连续超过3行就为十字


extern uint8  bin_image[MT9V03X_H][MT9V03X_W];  // 二值图 255=白线 0=黑底
extern int16  line_left[MT9V03X_H];             // 每行左基点列号
extern int16  line_right[MT9V03X_H];            // 每行右基点列号
extern int16  line_mid[MT9V03X_H];             // 每行中点列号
extern int16  weighted_center;                  // 加权综合中点列号
extern int16  image_error;                     // 偏差 = 中点 - 画面中心
extern uint8  line_valid;                       // 1=本帧有效 0=丢线
extern uint8 er;
extern uint8 element_state;   //0为正常  1为十字  2为圆环

void image_init(void);
void image_process(void);



#endif /* CODE_IMAGE_H_ */
