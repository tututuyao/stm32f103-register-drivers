#ifndef __LIGHT_SENSOR_H
#define __LIGHT_SENSOR_H

#include "stm32f10x.h"

/* 光敏模块 DO 接 PB13，数字量输出，上拉输入 */
void LightSensor_Init(void);
uint8_t LightSensor_Get(void);

#endif
