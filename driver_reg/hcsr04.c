#include "stm32f10x.h"
#include "hcsr04.h"
#include "delay.h"

/*==============================================================================
 * 寄存器版 HC-SR04 超声波
 * 引脚：PB10 → GPIOB->CRH [11:8] = 0b0011（推挽输出，TRIG）
 *       PB11 → GPIOB->CRH [15:12]= 0b0100（浮空输入，ECHO；模块自带驱动）
 * 时序：TRIG 拉高 ≥10us → 拉低 → ECHO 变高，持续时长 t(us)
 *       距离(mm) = t * 0.34 / 2，即 t * 3 / 2（原代码 t/2*3 的由来）
 * 测法（二选一，推荐 B）：
 *   A 中断计数：TIM3 配 10us 中断，ISR 里看 ECHO 是否为高计数（原 HC-SR.c/time.c 的做法）
 *   B 输入捕获：TIM3_CH2 捕获 PA7? → PB11 需要重映射到 TIM3_CH2，或换 TIM4_CH2。
 *     捕获上升沿记 t1、下降沿记 t2，宽度 = t2 - t1，精度最高也不占 CPU。
 * 计时：TIM3 RCC->APB1ENR bit1；PSC=71（1us 一个计数）、ARR=65535 → 最长 65ms ≈ 11m
 *============================================================================*/

void HCSR04_Init(void)
{
    /* TODO ① 开 GPIOB、TIM3 时钟 ② TRIG 推挽、ECHO 输入
     * TODO ③ TIM3 时基（1us 计数）④ TRIG 默认低
     */
}

int32_t HCSR04_GetDistance_mm(void)
{
    /* TODO ① TRIG 拉高 10~15us 再拉低
     * TODO ② 等 ECHO 上升沿（带超时，别死等）→ 开计时
     * TODO ③ 等 ECHO 下降沿 → 读耗时 t(us)
     * TODO ④ 返回 t*3/2（mm），超时返回 -1
     */
    return -1;
}

/* 若采用方案 A，需要这个函数（启动文件里已声明为弱符号），
 * 且不要和 hardware/time.c 同时进工程，否则重复定义。 */
void TIM3_IRQHandler(void)
{
    /* TODO 判 SR bit0 UIF → 清标志 → 若 ECHO 为高则计数 +1
     *      注意读 DR 或写 0 清 UIF，别只判不清，会一直进中断
     */
}
