#ifndef __GPIO_H
#define __GPIO_H 
 
#define gpio_readA  GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0)  //??GPIOA?P0???(0/1)
 
void Gpio_Init(void);         //???????
int Gpio_read(void);        //??A0?
 
#endif
