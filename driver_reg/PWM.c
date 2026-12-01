#include "stm32f10x.h"
#include "PWM.h"

/*==============================================================================
 * 寄存器版 PWM（TIM2 通道1 → PA0）
 * 时钟：RCC->APB1ENR bit0 TIM2EN、RCC->APB2ENR bit2 IOPAEN
 * 引脚：PA0 → GPIOA->CRL [3:0] = 0b1011（复用推挽 50MHz）★复用功能才出波形
 * 时基：PSC=71（72 分频 → 计数频率 1MHz）、ARR=19999（20ms 周期 → 50Hz）
 *       写 PSC/ARR 后必须 EGR bit0 UG 产生一次更新事件，新值才立即生效
 * 通道：CCMR1 bit[6:4] OC1M=110（PWM1 模式）、bit3 OC1PE=1（预装载）
 *       CCER  bit0 CC1E=1（输出使能）、bit1 CC1P=0（高电平有效）
 * 启动：CR1 bit0 CEN=1
 * 占空比：TIM2->CCR1，脉宽(us) = CCR1（因为 1 个计数 = 1us）
 *============================================================================*/

void PWM_Init(void)
{
    /* TODO ① 开 TIM2、GPIOA 时钟 ② PA0 配复用推挽
     * TODO ③ PSC / ARR / 计数方向 ④ UG 立即生效
     * TODO ⑤ CCMR1 / CCER 配 PWM1 模式 ⑥ CR1 启动
     */
}

void PWM_SetCompare(uint16_t compare)
{
    /* TODO 写 CCR1；上限由 ARR 决定 */
}
