# STM32F103 寄存器级驱动实践

在标准外设库（StdPeriph V3.5）工程之外，用**裸寄存器**再手写一份驱动，逐个设备对照实现——目的是把"库函数 → 寄存器位"的映射关系练到能默写，而不是只会调 `GPIO_Init()`。

- **芯片**：STM32F103C8T6（Blue Pill，Cortex-M3，64KB Flash / 20KB RAM）
- **工具链**：Keil MDK 5.24a + ARM Compiler 5.06u5（AC5）；也可用 VS Code + EIDE
- **库**：STM32F10x Standard Peripheral Library V3.5（`library/`、`start/` 为官方文件，未改动）
- **来源**：嵌入式系统设计 I 课程设计工程，后续作为寄存器操作的训练场持续扩充

## 目录结构

```
├─ driver_reg/          ★ 寄存器版驱动（本项目重点，逐个手写）
│   ├─ led.c/h          PA1 / PA2                 GPIO 推挽输出 + BSRR 原子写
│   ├─ Buzzer.c/h       PB12                      CRH 高 8 位引脚
│   ├─ LightSensor.c/h  PB13                      上拉输入（ODR 决定上下拉）
│   ├─ delay.c/h        SysTick                   24 位递减计数 + COUNTFLAG 轮询
│   ├─ Key / dht11 / adc / PWM / OLED / usart1 / hcsr04   骨架待写
│   └─ README.md        切换方法、验收数值、引脚冲突表
├─ hardware/            同一批外设的**库函数版**实现（原工程驱动，作对照）
├─ system/              Delay（库版 SysTick 延时）
├─ user/                main.c、中断入口、stm32f10x_conf.h
├─ library/ start/      StdPeriph 与 CMSIS/启动文件（只读）
└─ doc/                 目录说明
```

## 已完成并验证的寄存器驱动

| 模块 | 引脚 | 关键寄存器 / 位 | 验收值（Keil Peripherals 可对照） |
|---|---|---|---|
| `led.c` | PA1 / PA2 | `GPIOA->CRL[11:4]`、`BSRR`/`BRR` | `CRL = 0x44440330`，`ODR` bit1/bit2 = 1（熄灭） |
| `Buzzer.c` | PB12 | `GPIOB->CRH[19:16]` = `0b0011`、`BSRR`/`BRR` | `CRH = 0x44434444` |
| `LightSensor.c` | PB13 | `GPIOB->CRH[23:20]` = `0b1000` + `ODR13=1` | `CRH = 0x44844444`，`ODR = 0x2000` |
| `delay.c` | — | `SysTick->LOAD/VAL/CTRL` | `Delay_us(1000)` → `LOAD = 0x01193F`；启动后 `CTRL = 0x5`，关闭后 `CTRL = 0x4` |

全部经 `armcc` 编译 0 Error 0 Warning，并用 `armcc -S` 反汇编确认「原子写 / 位域提取 / 边界钳位」确实生成成预期指令。

## 用寄存器版替换库版（三个模块同一套流程）

1. Keil 分组里 **Remove** 对应的库版 `.c`（如 `hardware\Buzzer.c`、`system\Delay.c`）
2. **Add** `driver_reg\` 里的同名 `.c`
3. 编译。`main.c` 与头文件都不用改 —— 带引号的 `#include "Buzzer.h"` 会优先搜索"包含者自身所在目录"

> 新旧两份 `.c` 同时进组会报 `L6200E: Symbol xxx multiply defined`。

## 编译

**Keil MDK**：打开 `znkdxxt.uvprojx` → Build，或命令行：

```bat
"C:\Keil_v5\UV4\UV4.exe" -b znkdxxt.uvprojx -j0 -o build.txt
```

期望末行 `0 Error(s)`（当前基线：29 Warning，全是"文件末尾缺换行""嵌套注释"这类格式警告）。

**VS Code + EIDE**：导入 → Keil (uvprojx)，工具链选 AC5（`C:\Keil_v5\ARM\ARMCC`）。

## 寄存器操作的三条铁律

1. **先开时钟**再碰任何寄存器：`RCC->APB2ENR`（GPIO/USART/ADC1）或 `RCC->APB1ENR`（TIM2/3）。不开时钟时所有写入都**静默失效**。
2. **置位用 `|= mask`，清位用 `&= ~mask`**；`~` 只跟 `&=` 配对（`|= ~mask` 会把其余位全补 1）。输出统一用 `BSRR`/`BRR` 原子写，不要对 `ODR` 读-改-写。
3. **位宽要看清**：`CRL/CRH` 每个引脚 4 位（`CNF+MODE`），`IDR/ODR/BSRR/BRR` 每个引脚 1 位；`SysTick` 的 `LOAD/VAL` 只有 24 位。

## 许可与来源

`library/`、`start/` 为 STMicroelectronics 官方 StdPeriph 库与 ARM CMSIS 文件，版权归各自所有，此处仅随工程附带以便直接编译；`driver_reg/`、`hardware/`、`user/` 为本仓库作者编写。
