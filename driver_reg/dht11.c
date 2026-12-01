#include "stm32f10x.h"
#include "dht11.h"
#include "delay.h"

/*==============================================================================
 * 寄存器版 DHT11 单总线驱动（PA6）
 * 一根线两种角色，靠 CRL 的 4 位来回切：
 *   输出：PA6 → GPIOA->CRL [27:24] = 0b0011（50MHz 推挽）
 *   输入：PA6 → GPIOA->CRL [27:24] = 0b0100（浮空输入，外部已上拉）
 * 电平：GPIOA->IDR  bit6        拉低：GPIOA->BRR = DHT11_PIN
 * 时序（手册）：主机拉低 ≥18ms → 释放 20~40us →
 *   DHT11 回 80us 低 + 80us 高 → 40 bit，每 bit 先 50us 低，
 *   再高 26~28us 表示 0、高 70us 表示 1。
 * ★这里必须直接读 IDR 写 BSRR，不要调 GPIO_ReadInputDataBit：
 *   库函数每次多十几条指令，1us 级的时序会被吃掉。
 *============================================================================*/

static void DHT11_Mode(uint8_t out)
{
    /* TODO out=1 时把 CRL[27:24] 改成 0b0011（输出）
     *      out=0 时改成 0b0100（浮空输入）
     *      只改这 4 位，别用 = 直接覆盖整个 CRL，会把 PA1/PA2(LED) 的配置冲掉
     */
}

static void DHT11_Start(void)
{
    /* TODO ① 切输出 ② 拉低 ≥18ms ③ 拉高 20~30us（释放总线）④ 切输入 */
}

static uint8_t DHT11_WaitLevel(uint8_t level, uint16_t timeout_us)
{
    /* TODO 等 IDR bit6 变成 level，超时返回 1
     * 建议写成通用函数：应答检测和读位都能复用
     */
    return 1;
}

static uint8_t DHT11_ReadByte(void)
{
    /* TODO 循环 8 次：
     *   等低电平结束（50us）→ Delay_us(40) 后读电平 → 高则 bit=1
     *   拼成一个字节
     */
    return 0;
}

void DHT11_Init(void)
{
    /* TODO ① 开 GPIOA 时钟 ② PA6 配推挽输出 ③ 默认输出高
     * 注意：不要在这里死等 DHT11 应答，上电后器件要 1s 稳定
     */
}

uint8_t DHT11_Read_Data(uint8_t *temp, uint8_t *humi)
{
    /* TODO ① Start ② 检测应答（80us 低 + 80us 高）失败就 return 1
     * TODO ③ 连读 5 字节：湿度整数/湿度小数/温度整数/温度小数/校验和
     * TODO ④ 前 4 字节之和的低 8 位 == 第 5 字节才算成功
     * TODO ⑤ 写入 *temp / *humi
     * 两次读取间隔要 ≥1s
     */
    return 1;
}
