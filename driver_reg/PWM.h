#ifndef __PWM_H
#define __PWM_H

#include "stm32f10x.h"

/* TIM2_CH1 → PA0，50Hz（20ms）舵机 PWM */
void PWM_Init(void);
void PWM_SetCompare(uint16_t compare);      /* 500~2500 对应 0.5ms~2.5ms */

#endif
