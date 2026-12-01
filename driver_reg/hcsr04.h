#ifndef __HCSR04_H
#define __HCSR04_H

#include "stm32f10x.h"

/* HC-SR04：TRIG=PB10（输出），ECHO=PB11（输入） */
void HCSR04_Init(void);
int32_t HCSR04_GetDistance_mm(void);        /* 失败返回 -1 */

#endif
