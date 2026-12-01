#include "stm32f10x.h"
#include "adc.h"

/*==============================================================================
 * 寄存器版 ADC1 单通道单次转换
 * 时钟：RCC->APB2ENR bit9 ADC1EN；RCC->CFGR bit[15:14] ADCPRE 选 6 分频 → 12MHz
 *       ★ADC 时钟不能超过 14MHz，72/6=12MHz 是唯一安全档
 * CR1：bit8 SCAN=0 单通道
 * CR2：bit0 ADON 上电、bit1 CONT=0 单次、bit11 ALIGN=0 右对齐、bit20 EXTTRIG=0 软件触发
 * SQR1：bit[23:20] L=0 表示规则组 1 个转换
 * 校准：CR2 bit2 RSTCAL → 等 SR bit3 RSTCAL 清 → CR2 bit3 CAL → 等 SR bit2 EOCAL 清
 * 转换：SQR3 bit[4:0] 通道号、SMPR1/2 采样时间、CR2 bit22 SWSTART 启动
 * 结果：SR bit1 EOC，读 DR 自动清 EOC（DR 只有低 12 位有效）
 *============================================================================*/

void ADCx_Init(void)
{
    /* TODO ① 开 ADC1 时钟、配 ADCPRE 分频
     * TODO ② CR1/CR2 按上面配置
     * TODO ③ ADON 置 1（第一次开启只是唤醒，建议再写一次确认）
     * TODO ④ 两级校准
     * 注意：模拟输入的引脚要配成 AIN（CRL/CRH 写 0b0000），不要配上拉/推挽
     */
}

uint16_t ADC_GetValue(uint8_t channel)
{
    /* TODO ① SQR3 写通道号 ② SMPR 选采样时间
     * TODO ② SWSTART 启动 ③ 等 EOC ④ 读 DR 返回
     */
    return 0;
}
