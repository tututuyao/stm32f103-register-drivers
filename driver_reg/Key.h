#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

/* 4x4 矩阵键盘
 *   行（输出）: PA2 PA3 PA4 PA5
 *   列（输入）: PA6 PA7 PB0 PB1   ← 内部上拉
 * 注意：PA6 同时被 DHT11 占用，两个模块不能同时用（见 driver_reg/README.md）
 */
void Button4_4_Init(void);
int  Button4_4_Scan(void);      /* 返回 1~15，无键按下返回 0 */

#endif
