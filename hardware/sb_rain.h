#ifndef __RAIN_H
#define	__RAIN_H
#include "stm32f10x.h"
#include "math.h"

 
 
void RAIN_Init(void);
uint16_t RAIN_ADC_Read(u8 ch);
u16 RAIN_GetData_Valus(u8 ch,u8 times);
#endif /* __RAIN_H */
 