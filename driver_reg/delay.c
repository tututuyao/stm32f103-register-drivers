#include "stm32f10x.h"
#include "delay.h"

/*==============================================================================
 * 寄存器版 SysTick 延时（HCLK = 72MHz）
 *   SysTick->CTRL  0xE000E010  bit0 ENABLE  bit2 CLKSOURCE(1=HCLK)  bit16 COUNTFLAG
 *   SysTick->LOAD  0xE000E014  重装值（计数 N 次要写 N-1）
 *   SysTick->VAL   0xE000E018  当前计数值，写任意值清零
 * 计数到 1→0 时硬件把 COUNTFLAG 置 1，读 CTRL 即可看到，写 0 清除。
 * ★坑：关闭时写 CTRL &= ~1，不要写成 CTRL &=-1 —— 后者是 &0xFFFFFFFF，等于没关。
 *============================================================================*/

void Delay_us(uint32_t us)
{
    if(us==0) return;
    if(us>233015) us = 233015;
    SysTick->LOAD =72*us-1;//* TODO ① LOAD = 72 * us - 1（72MHz → 1us 计 72 次）
    SysTick->VAL=0;//* TODO ② VAL = 0 清计数
    SysTick->CTRL |=0x00000005; //* TODO ③ CTRL 打开 ENABLE 且 CLKSOURCE 选 HCLK
    while (!(SysTick->CTRL&(1u<<16)));
        /* code */
    
     //* TODO ④ 轮询 CTRL 的 COUNTFLAG 等它变 1
    SysTick->CTRL &=~1; //* TODO ⑤ 关闭 ENABLE
    
     //* 边界：us 别超过 2^24/72 ≈ 233015，超了要分段
     //*/
}

void Delay_ms(uint32_t ms)
{
    while (ms!=0)
    {
        Delay_us(1000);/* code */
        ms--;
    }
    
    /* TODO 循环调用 Delay_us(1000)，或直接按 72000 算一次装载 */
}

void Delay_s(uint32_t s)
{
    while (s!=0)
    {
        Delay_ms(1000);/* code */
        s--;
    }/* TODO 循环调用 Delay_ms(1000) */
}
