#ifndef __HCSR04_H
#define __HCSR04_H

#define Trig_Port  GPIOB
#define Trig_Pin   GPIO_Pin_10
#define Trig_RCC	 RCC_APB2Periph_GPIOB

#define Echo_Port  GPIOB
#define Echo_Pin   GPIO_Pin_11
#define Echo_RCC	 RCC_APB2Periph_GPIOB

void HCSR04_Init();
uint16_t HCSR04_GetVale();
#endif