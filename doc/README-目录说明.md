# znkdx 工程目录说明

STM32F103C8T6 + 标准外设库（StdPeriph V3.5）+ Keil MDK 4/5 工程。
本文件用于说明每个目录放什么、新文件该放哪、哪些文件不参与编译。

## 目录结构

```
znkd\
├─ znkdx\                        Keil 工程根（打开 znkdxxt.uvprojx）
│  ├─ znkdxxt.uvprojx            Keil 工程文件（已同步下面的目录结构）
│  ├─ znkdxxt.uvoptx             调试/窗口配置
│  ├─ user\                      ★ 应用层：只放 main 和中断入口
│  │   ├─ main.c
│  │   ├─ stm32f10x_it.c/.h      中断服务函数（SysTick_Handler 等）
│  │   └─ stm32f10x_conf.h       库的开关：裁剪哪个外设驱动就改这里
│  ├─ hardware\                  ★ 板级驱动：一个外设一对 .c/.h
│  │   ├─ LED.c/.h               PA1/PA2 指示灯
│  │   ├─ Key.c/.h               按键扫描
│  │   ├─ Buzzer.c/.h            PB12 蜂鸣器
│  │   ├─ OLED.c/.h              PB8/PB9 软件 I2C，OLED_Font.h 字模
│  │   ├─ PWM.c/.h               TIM2_CH1 → PA0
│  │   ├─ Servo.c/.h             舵机（基于 PWM）
│  │   ├─ dht11.c/.h             PA6 单总线温湿度
│  │   ├─ HC-SR.c / HC_SR04.h    PB10/PB11 超声波（配 time.c）
│  │   ├─ time.c/.h              TIM3 中断计时
│  │   ├─ sb_rain.c/.h           雨滴传感器（ADC）
│  │   ├─ LightSensor.c/.h       PB13 光敏
│  │   ├─ adc.c/.h               ADC1 通用采样
│  │   ├─ gpio.c/.h              PA0 输入读取
│  │   ├─ usart.c / usart1.h     USART1 收发（含 HEX/文本帧、printf 重定向）
│  │   └─ GSM.c/.h               随机验证码 + OLED 显示（名字不符内容，见下方说明）
│  ├─ library\                   ☆ 只读的官方 StdPeriph 库，不要手改
│  │   └─ stm32f10x_xxx.c/.h, misc.c/.h（46 个文件）
│  ├─ start\                     ☆ CMSIS 与启动文件
│  │   ├─ stm32f10x.h            ★ 全部外设结构体与基地址的唯一定义处
│  │   ├─ core_cm3.c/.h          Cortex-M3 内核寄存器与 __IO(=volatile)
│  │   ├─ system_stm32f10x.c/.h  时钟树初始化（SystemInit）
│  │   └─ startup_stm32f10x_*.s  各容量型号的启动文件，工程只用 _md.s
│  ├─ system\                    系统级通用函数
│  │   └─ Delay.c/.h             SysTick 精确延时（us/ms/s）
│  ├─ driver_reg\                ★ 寄存器版驱动训练区（不参与编译，见其 README.md）
│  │   └─ led / Buzzer / LightSensor / delay / Key / dht11 / adc / PWM / OLED / usart1 / hcsr04
│  ├─ archive\                   已归档：不参与编译，留作参考
│  ├─ doc\                       文档
│  │   ├─ 嵌入式系统设计I课程设计.docx
│  │   ├─ 项目文档.docx
│  │   └─ README-目录说明.md      本文件
│  ├─ Objects\                   Keil 编译输出（.o/.axf/.map，可随时删）
│  ├─ Listings\                  汇编清单（.lst）
│  └─ DebugConfig\               调试器配置
└─ _备份_znkdx_<时间戳>.zip       重构前的完整备份
```

## 分类规则（新增文件按这个放）

| 你要加的东西 | 放哪 | 要不要加进 Keil 分组 |
|---|---|---|
| main / 中断服务函数 | `user\` | 是 |
| 某颗传感器、屏幕、通信模块驱动 | `hardware\` | 是（同名 .c 和 .h 一对） |
| 通用工具（延时、格式化、CRC 软件实现） | `system\` | 是 |
| 官方库（从库里拷出来从没改过） | `library\` | 可选 |
| 芯片头文件 / 启动文件 | `start\` | 是 |
| 原理图、手册、报告、word | `doc\` | 否 |
| 试验性代码、暂时不用的旧版本 | `archive\` | 否 |

`.c` 和 `.h` 一律放同一个目录，并在 Keil 里用**相对路径**添加（右键组 → Add Existing Files）；
`hardware\` 已经加进 Include Path，所以驱动里 `#include "dht11.h"` 不用写路径。

## archive\ 里是什么

| 文件 | 原因 |
|---|---|
| `sr04.c/.h` | 从 **STM32F4** 工程抄来：用了 `stm32f4xx.h`、`RCC_AHB1PeriphClockCmd`、`GPIO_OType_PP` 等 F4 独有 API，F103 上编译不过。超声波请用 `hardware\HC-SR.c` + `time.c` |
| `SysTick.c/.h` | 与 `system\Delay.c` 功能重复（两套都操作 SysTick，同时链接会互相打断）；且 `SysTick->CTRL &=-SysTick_CTRL_ENABLE_Msk;` 是**空操作**，定时器不会被关 |
| `randem.c/.h`、`randm.c` | 两个重复的随机数实现，功能已被 `GSM.c` 覆盖；`randm.c` 里的 `int c()` 是调试残留 |
| `chaoshengbo.h` | 只有一行 `IM_ICInitTypeDef TIM_ICInitStructure;` 的碎片，没有 include guard，无法编译 |

## 已知问题（不影响编译，改代码时注意）

| 位置 | 问题 |
|---|---|
| `hardware\GSM.c` | 文件名叫 GSM，内容是随机验证码生成；`DisplayAccessCodeOnOLED()` 返回局部数组指针（悬空指针） |
| `hardware\usart.c` | `atoi` 缺 `#include <stdlib.h>`（隐式声明）；`Serial_SendPacket()` 固定发 8 字节而 `main.c` 只填 2 个，其余为随机值 |
| `hardware\Key.c` | `Button4_4_Scan()` 缺 return |
| `hardware\dht11.h` | 注释嵌套（`/***.../***...***/`），编译器警告 |
| `hardware\HC_SR04.h`、`time.h` | 函数声明用了空参数表 `()` 而非 `(void)` |
| 多处 | 文件末尾缺换行（#1-D 警告，纯格式） |

编译状态：**0 Error，29 Warning**（全部为上述格式/写法类警告）。新增的 `adc.c`、`gpio.c`、`LED.c`、`LED.h` 已加入 hardware 分组并验证可编译；未被 main 调用的函数由链接器自动裁掉，不占 Flash。

## 修改工程结构时务必

1. 先备份（本仓库根有 `_备份_znkdx_<时间戳>.zip`）；
2. 移动文件后同步改 `znkdxxt.uvprojx` 里的 `<FilePath>` 和 `<IncludePath>`，否则 Keil 报 "cannot open source input file"；
3. 用命令行验证：
   ```
   "C:\Keil_v5\UV4\UV4.exe" -b znkdxxt.uvprojx -j0 -o build.txt
   ```
   `build.txt` 末尾 `0 Error(s), N Warning(s)` 才算结构没问题。
