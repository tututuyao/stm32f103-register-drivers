#include "stm32f10x.h"
#include "Key.h"
#include "delay.h"

/*==============================================================================
 * 寄存器版 4x4 矩阵键盘
 *   行：PA2~PA5 → GPIOA->CRL 的 [11:8] [15:12] [19:16] [23:20]，写 0b0011（推挽输出）
 *   列：PA6 PA7 → GPIOA->CRL [27:24] [31:28]
 *       PB0 PB1 → GPIOB->CRL [3:0]  [7:4]     写 0b1000（上拉/下拉输入）
 *   ★关键点：0b1000 只说明"上下拉输入"，到底上拉还是下拉由 ODR 决定 —— 要上拉就把
 *            GPIOA->BSRR / GPIOB->BSRR 对应位置 1（这就是 GPIO_Init 里那段
 *            "Reset/Set the corresponding ODR bit" 在干的事）
 *   扫描：第 i 行拉低 → 读 4 列 IDR，谁为 0 就是 (i,j) 按下
 *============================================================================*/

void Button4_4_Init(void)
{
    /* TODO ① 开 GPIOA、GPIOB 时钟
     * TODO ② PA2~PA5 配 4 位为 0b0011
     * TODO ③ PA6/PA7/PB0/PB1 配 4 位为 0b1000，并把这些脚的 ODR 置 1 打开上拉
     * TODO ④ 4 行默认输出高（BSRR 一次写 4 位）
     */
}

int Button4_4_Scan(void)
{
    /* TODO 逐行扫描：
     *   for i in 0..3:
     *       第 i 行拉低（BRR），Delay_ms(5) 消抖
     *       读 4 个列的 IDR，为 0 则记录 key[i][j] = 1
     *       第 i 行恢复高（BSRR）
     * TODO 扫描完按你项目的键序返回 1~15，全没按返回 0
     *      （键序表见原 hardware/Key.c 末尾的 if 链，可照抄映射关系）
     */
    return 0;
}
