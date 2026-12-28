/*
 * image.h
 *
 *  Created on: 2026年11月26日
 *      Author: cosypoo
 */

#ifndef CODE_IMAGE_H_
#define CODE_IMAGE_H_

#include "zf_common_headfile.h"

#define BIN_THRSEH  229
#define ROW_START 25
#define ROW_END (MT9V03X_H-3)
#define CIRCLE_ROW_START  40

#define TURN        20   // 相邻行差超它判拐点
#define SPLIT       60   //r>60  近  >60远
#define WIDTH_FAR        70   //远处赛道宽
#define WIDTH_NEAR       160   //近处赛道宽

#define CIRCEL_LOCK 9000  //多少毫秒后进圆环

typedef struct {
    int16 r;
    int16 c;
} Point;         //点
typedef enum {BEFOR_RUN,RUN,INTO_CIRCLE,IN_CIRCLE ,OUT_CIRCLE} car_state;

extern uint8  bin_image[MT9V03X_H][MT9V03X_W];
extern int16  line_left[MT9V03X_H];
extern int16  line_right[MT9V03X_H];
extern int16  line_mid[MT9V03X_H];
extern int16  line_width[MT9V03X_H];    //赛道宽


extern int16  r_center;                  // 加权综合中点列号
extern int16  image_error;
extern uint8  line_valid;                       // 1=有效 0=无效
extern uint8 er;
extern uint8  c_state;

extern uint8 f;
extern uint8 n;

extern Point r_B;   // 近处右下拐点B
extern Point r_D;   // 远处右上拐点 D
extern Point l_A;   // 远左上拐点 A

extern volatile uint32 tick_ms ;
void image_init(void);
void image_process(void);

// 图像处理各步（image.c 中定义）
uint8 otsu_threshold(void);                        // 大津法求阈值
void  binarize(void);                              // 二值化
void  width_road(void);                            // 算每行理论赛道宽
void  find_base(void);                             // 左右扫线
void  find_base2(void);                            // 最长白列法找左右线
void  find_turn_right(void);                       // 找右侧拐点 B / D
void  find_turn_left(void);                        // 找左侧拐点 A
void  fill_line(Point p1, Point p2, int16 line[]); // 两点补线
void  weighted_mid(void);                          // 加权求中线 -> r_center
void  right_circle_fsm(void);                      // 圆环状态机


#endif /* CODE_IMAGE_H_ */
