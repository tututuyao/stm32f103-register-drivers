#ifndef __BUZZER_H
#define __BUZZER_H

#include "stm32f10x.h"

/* 有源蜂鸣器接 PB12，低电平响 */
void Buzzer_Init(void);
void Buzzer_ON(void);
void Buzzer_OFF(void);
void Buzzer_Turn(void);

#endif
