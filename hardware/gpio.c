#include "stm32f10x.h"
#include "delay.h"
#include "gpio.h"
#include "usart1.h"
void Gpio_Init(void)
{    	 
	GPIO_InitTypeDef GPIO_InitStructure;                     //??????GPIO???
	
	
 RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA, ENABLE);   //??GPIOA????
 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;       //??PA0/1
//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;   		   //????,????????
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   		   //????,???????? 
 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;    //????
 GPIO_Init(GPIOA, &GPIO_InitStructure);            		 //??PA
	
}
 
int Gpio_read(void)
{
	if(gpio_readA == 1)
	{ 
		Delay_ms(100);
		return 1;
	}
	return 0;
}
