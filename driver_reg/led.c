#include "stm32f10x.h"
#include "led.h"
#define LED1_PIN  (1u<<1)
#define LED2_PIN  (1u<<2)
/*==============================================================================
 * 寄存器版 LED 驱动（PA1 / PA2，低电平点亮）
 * 涉及寄存器：
 *   RCC   ->APB2ENR  bit2  IOPAEN     开 GPIOA 时钟（不开时钟写谁都没反应）
 *   GPIOA ->CRL      bit[7:4]  =PA1    bit[11:8] =PA2
 *   GPIOA ->BSRR     bit1/bit2        置 1 = 输出高；写 0 的位不影响
 *   GPIOA ->BRR      bit1/bit2        置 1 = 输出低（等价于 BSRR 的高 16 位）
 *   GPIOA ->ODR      bit1/bit2        输出数据（只能读状态用，改它要读-改-写）
 * CRL 每 4 位描述一个引脚：高 2 位 CNF，低 2 位 MODE。
 *   要「50MHz 推挽输出」= CNF 00 + MODE 11 = 0b0011
 *============================================================================*/

void LED_Init(void)
{
    RCC->APB2ENR |= (1u<<2);// TODO ① RCC->APB2ENR 开 GPIOA 时钟
    GPIOA->CRL &=~(0xFF<<(4*1));
    GPIOA->CRL |=  (0x33u << (4*1));	// TODO ② GPIOA->CRL 清掉 PA1、PA2 的 8 个位，再写 0b0011
    GPIOA->BSRR =LED1_PIN|LED2_PIN; // TODO ③ 默认熄灭（PA1/PA2 输出高）：用 BSRR，一次写两位
     
}

void LED1_ON(void)
{
    GPIOA->BRR =LED1_PIN;/* TODO 让 PA1 输出低 */
}

void LED1_OFF(void)
{
    GPIOA->BSRR =LED1_PIN;/* TODO 让 PA1 输出高 */
}

void LED1_Turn(void)
{
    if (GPIOA->ODR & LED1_PIN){
			GPIOA->BRR =LED1_PIN;
		}
		else{
			GPIOA->BSRR =LED1_PIN;
		}/* TODO 读 ODR 的 bit1 判断当前电平（不是 IDR！IDR 是引脚实际电平）
     *      低就变高，高就变低
     */
}

void LED2_ON(void)
{
    GPIOA->BRR =LED2_PIN;/* TODO 让 PA2 输出低 */
}

void LED2_OFF(void)
{
    GPIOA->BSRR =LED2_PIN;/* TODO 让 PA2 输出高 */
}

void LED2_Turn(void)
{
    if (GPIOA->ODR & LED2_PIN){
			GPIOA->BRR =LED2_PIN;
		}
		else{
			GPIOA->BSRR =LED2_PIN;
		}/* TODO 翻转 PA2 */
}
