#include "stm32f10x.h"
#include "Buzzer.h"

/*==============================================================================
 * 寄存器版蜂鸣器（PB12，低电平响）
 *   RCC   ->APB2ENR  bit3  IOPBEN   开 GPIOB 时钟
 *   GPIOB ->CRH      bit[19:16]     PB12 的 4 位配置
 *   GPIOB ->BSRR / BRR             bit12
 * 注意：PB12 属于高 8 位引脚，用 CRH；CRL 只管 pin0~pin7。
 *============================================================================*/

void Buzzer_Init(void)
{
    RCC->APB2ENR |=(1u<<3);// TODO ① 开 GPIOB 时钟（APB2ENR 第 3 位）
    GPIOB->CRH &=~(0xf<<(4*4)); // TODO ② CRH 的 [19:16] 写 0b0011（50MHz 推挽输出）
    GPIOA->CRH |=(0x3<<(4*4)); // TODO ③ 默认不响（输出高）
    GPIOB->BSRR =(1u<<12); //
}

void Buzzer_ON(void)
{
    GPIOB->BRR =(1u<<12);/* TODO PB12 输出低 */
}

void Buzzer_OFF(void)
{
    GPIOB->BSRR =(1u<<12);/* TODO PB12 输出高 */
}

void Buzzer_Turn(void)
{
   if(GPIOB->ODR &(1u<<12)){
		GPIOB->BRR =(1u<<12);
	 }
	 else
		 GPIOB->BSRR =(1u<<12);/* TODO 读 ODR bit12 后翻转 */
}
