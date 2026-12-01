#include "stm32f10x.h"
#include "usart1.h"
#include <stdio.h>
#include <stdarg.h>

/*==============================================================================
 * 寄存器版 USART1（PA9=TX，PA10=RX，115200 8N1，RXNE 中断收数据）
 * 引脚（都是高 8 位 → CRH）：
 *   PA9  → GPIOA->CRH [7:4]  = 0b1011（CNF 10 复用推挽 + MODE 11 50MHz）
 *   PA10 → GPIOA->CRH [11:8] = 0b1000（上拉输入），并把 ODR bit10 置 1 选"上拉"
 * 时钟：RCC->APB2ENR bit2 IOPAEN、bit14 USART1EN
 * 波特率：USART1->BRR = 72000000 / 115200 = 625 = 0x0271
 *   高 12 位是整数分频（39），低 4 位是小数分频（1）
 * CR1：bit13 UE 使能、bit3 TE 发送、bit2 RE 接收、bit5 RXNEIE 收中断、
 *      bit12 M=0 八位、bit10 PCE=0 无校验；停止位在 CR2 bit[13:12]=00（1 位）
 * 标志：SR bit7 TXE（发送寄存器空）、bit5 RXNE（收到数据）、bit6 TC（发送完）
 * 中断：NVIC->ISER[USART1_IRQn/32] |= 1 << (USART1_IRQn%32)
 *      ISR 名字必须叫 USART1_IRQHandler（启动文件向量表里就是这个名字）
 *      读 DR 会自动清 RXNE，不需要额外清标志
 *============================================================================*/

void Serial_Init(void)
{
    /* TODO ① 开 GPIOA、USART1 时钟
     * TODO ② PA9 复用推挽、PA10 上拉输入（含 ODR bit10 = 1）
     * TODO ③ 写 BRR
     * TODO ④ 配 CR1（UE/TE/RE/RXNEIE）
     * TODO ⑤ 开 NVIC 的 USART1 中断
     */
}

void Serial_SendByte(uint8_t Byte)
{
    /* TODO 等 SR 的 TXE=1 → 写 DR
     * 想清楚：先等 TXE 再写，还是先写再等？
     */
}

void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
    /* TODO 循环 SendByte */
}

void Serial_SendString(char *String)
{
    /* TODO 到 '\0' 为止 */
}

void Serial_SendNumber(uint32_t Number, uint8_t Length)
{
    /* TODO 按位取数字 + '0' */
}

void Serial_Printf(char *format, ...)
{
    /* TODO vsprintf 到缓冲区后 SendString */
}

int fputc(int ch, FILE *f)
{
    /* TODO printf 重定向到串口 */
    return ch;
}

void USART1_IRQHandler(void)
{
    /* TODO 判断 SR 的 RXNE，读 DR 取字节，塞进你自己的环形缓冲区/帧解析
     *      （协议参考原 hardware/usart.c：FF + 数据 + FE 的 HEX 帧、
     *        @开头 \r\n 结尾的文本帧）
     */
}
