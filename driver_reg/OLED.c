#include "stm32f10x.h"
#include "OLED.h"
#include "OLED_Font.h"      /* 字模沿用 hardware/OLED_Font.h */

/*==============================================================================
 * 寄存器版 OLED（SSD1306，软件 I2C：SCL=PB8，SDA=PB9）
 * 引脚配置（都在 CRH，因为 PB8/PB9 是高 8 位）：
 *   PB8 → GPIOB->CRH [3:0]，PB9 → GPIOB->CRH [7:4]
 *   写 0b0111 = CNF 01（通用开漏输出）+ MODE 11（50MHz）
 *   ★必须开漏：I2C 是线与总线，靠外部上拉拉高；配成推挽会和对端"顶牛"
 * 电平：GPIOB->BSRR / BRR 的 bit8(SCL)、bit9(SDA)
 * 协议：START = SCL 高时 SDA 下降沿；STOP = SCL 高时 SDA 上升沿
 *   从机地址 0x78；控制字 0x00 后面跟命令，0x40 后面跟显存数据
 *============================================================================*/

static void OLED_W_SCL(uint8_t x)
{
    /* TODO 按 x 用 BSRR/BRR 输出 PB8 */
}

static void OLED_W_SDA(uint8_t x)
{
    /* TODO 按 x 用 BSRR/BRR 输出 PB9 */
}

static void OLED_I2C_Start(void)
{
    /* TODO SDA/SCL 都在高电平 → SDA 拉低 → SCL 拉低 */
}

static void OLED_I2C_Stop(void)
{
    /* TODO SDA 先低、SCL 拉高、SDA 再拉高 */
}

static void OLED_I2C_SendByte(uint8_t byte)
{
    /* TODO 8 次：先放 SDA(取 bit7 起逐位)，再 SCL 高→低 产生一个时钟
     * 最后额外一个时钟用于收 ACK（本项目不判 ACK 也可以）
     */
}

static void OLED_WriteCommand(uint8_t cmd)
{
    /* TODO Start → 0x78 → 0x00 → cmd → Stop */
}

static void OLED_WriteData(uint8_t dat)
{
    /* TODO Start → 0x78 → 0x40 → dat → Stop */
}

static void OLED_SetCursor(uint8_t y, uint8_t x)
{
    /* TODO 三条命令：0xB0|y（页地址）、0x10|(x>>4)、0x00|(x&0x0F) */
}

void OLED_Init(void)
{
    /* TODO ① 开 GPIOB 时钟 ② PB8/PB9 配 0b0111 开漏 ③ 默认两根线都拉高
     * TODO ④ 上电延时 100ms，然后发 SSD1306 初始化命令序列
     *      （0xAE 关显示、0xD5 时钟、0xA8 复用率 0x3F、0xD3 偏移、0x40 起始行、
     *        0x8D 电荷泵 0x14、0x20 寻址模式、0xA1 段重映射、0xC8 扫描方向、
     *        0xDA 0x12 硬件引脚配置、0x81 对比度、0xD9 预充电、0xDB VCOMH、
     *        0xA4/0xA6/0xAF 开显示）—— 具体参数查 SSD1306 手册
     */
}

void OLED_Clear(void)
{
    /* TODO 8 页 × 128 列全部写 0x00（每页先 SetCursor 再连续写数据） */
}

void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char)
{
    /* TODO 用 OLED_Font[][16] 取字模，逐字节写；只对可显示 ASCII 范围有效 */
}

void OLED_ShowString(uint8_t Line, uint8_t Column, const char *String)
{
    /* TODO 逐字符 ShowChar，Column 每次 +2（8x16 字模占 2 列）*/
}

void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
    /* TODO 按位取（10 的幂取模）→ 转 ASCII → 逐位显示 */
}

void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length)
{
    /* TODO 先显示符号位，再显示绝对值 */
}

void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
    /* TODO 每 4 位一组转 0~9/A~F */
}

void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
    /* TODO 逐位显示 '0'/'1' */
}
