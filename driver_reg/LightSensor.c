#include "stm32f10x.h"
#include "LightSensor.h"

/*==============================================================================
 * 寄存器版光敏（PB13 数字输入，上拉）
 *   RCC   ->APB2ENR bit3 IOPBEN
 *   GPIOB ->CRH     bit[23:20] = 0b1000（CNF 10 上下拉输入 + MODE 00 输入）
 *   GPIOB ->BSRR    bit13 = 1   ← 这一步才把"上下拉"定成"上拉"
 *   GPIOB ->IDR     bit13       ← 读电平
 *============================================================================*/

void LightSensor_Init(void)
{
    RCC->APB2ENR |=(1u<<3);// TODO ① 开 GPIOB 时钟（APB2ENR 第 3 位）
    GPIOB->CRH &=~(0xf<<(4*5)); // TODO ② CRH 的 [19:16] 写 0b0011（50MHz 推挽输出）
    GPIOB->CRH |=(0x8<<(4*5)); // TODO ③ 默认不响（输出高）
    GPIOB->BSRR =(1u<<13); ///* TODO 开时钟 → CRH 配 0b1000 → ODR bit13 置 1 */
}

uint8_t LightSensor_Get(void)
{
   return (GPIOB->IDR & (1u << 13)) ? 1 : 0;
}
