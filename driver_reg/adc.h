#ifndef _ADCX_H_
#define _ADCX_H_

#include "stm32f10x.h"

#define ADC_X        ADC1
#define ADC_X_CLK    RCC_APB2Periph_ADC1

void ADCx_Init(void);
uint16_t ADC_GetValue(uint8_t channel);      /* 单次转换，右对齐，返回 0~4095 */

#endif
