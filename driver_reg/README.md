# driver_reg —— 寄存器版驱动训练区

这里的 11 个模块是**空骨架**：头文件写好了函数原型，`.c` 里只有注释形式的施工单（该动哪个寄存器、哪一位、要注意什么），函数体留空**由你自己写**。

目标：把 `hardware/` 里用标准外设库（`GPIO_Init` / `RCC_APB2PeriphClockCmd` …）实现的驱动，逐个用裸寄存器重写一遍。

- 所有 `.c` 已用工程同款编译器和同一套头文件验证过：**0 Error / 0 Warning**，你从干净状态开始写。
- 本目录**没有**加进 Keil 工程，也**不要**加进 Include Path（原因见下）。

## 文件与目标 API

| 模块 | 文件 | 要写的函数 | 寄存器训练点 |
|---|---|---|---|
| LED | `led.c/h` | `LED_Init`、`LED1/2_ON/OFF/Turn` | CRL 4 位编码、BSRR/BRR 原子写、读 ODR |
| 蜂鸣器 | `Buzzer.c/h` | `Buzzer_Init/ON/OFF/Turn` | CRH（高 8 位引脚） |
| 光敏 | `LightSensor.c/h` | `LightSensor_Init/Get` | 上拉输入 = CRH 写 `1000` **且** ODR 置 1 |
| 延时 | `delay.c/h` | `Delay_us/ms/s` | SysTick 三个寄存器、COUNTFLAG、`&= ~1` 的坑 |
| 矩阵键盘 | `Key.c/h` | `Button4_4_Init/Scan` | 输出/输入混配、逐行拉低读列 |
| 温湿度 | `dht11.c/h` | `DHT11_Init`、`DHT11_Read_Data` | 同一引脚动态切 CRL、直接读 IDR、us 级时序 |
| ADC | `adc.c/h` | `ADCx_Init`、`ADC_GetValue` | ADCPRE 分频、ADON、两级校准、EOC 读 DR 自清 |
| PWM/舵机 | `PWM.c/h` | `PWM_Init`、`PWM_SetCompare` | 复用推挽、PSC/ARR、UG 生效、CCMR1/CCER |
| OLED | `OLED.c/h` | `OLED_Init/Clear/Show*` | 开漏输出、软件 I2C 时序、SSD1306 命令 |
| 串口 | `usart1.c/h` | `Serial_Init`、`Send*`、`USART1_IRQHandler` | BRR 分频计算、CR1 位域、NVIC、中断清标 |
| 超声波 | `hcsr04.c/h` | `HCSR04_Init`、`HCSR04_GetDistance_mm` | 定时器时基、输入捕获 vs 中断计数 |

建议顺序（由易到难）：**led → Buzzer → LightSensor → delay → Key → dht11 → adc → PWM → OLED → usart1 → hcsr04**

## 怎么把一个模块换成寄存器版（关键：只换 .c）

1. Keil 左侧分组里，**移除**该模块的旧 `.c`（例如 `hardware\OLED.c`）。右键 → Remove File。
2. **加入**新文件：右键分组 → Add Existing Files → `driver_reg\OLED.c`。
3. 编译。**不要动** Include Path，也**不要**把 `driver_reg` 加进去。

为什么这样就行：
- `#include "OLED.h"` 在带引号时**先搜索"当前文件所在目录"**，所以 `driver_reg\OLED.c` 会优先看见同目录的 `OLED.h`；
- `main.c` 里的 `#include "OLED.h"` 仍然解析到 `hardware\OLED.h`，但两个头文件的函数原型**完全一致**，所以 `main.c` 一行都不用改；
- 只要新旧 `.c` 不同时进工程，就不会有重复符号（multiple definition）。

> 想 A/B 对比两种实现、或者想保留库版做参照？那就不要移除旧 `.c`，改为给寄存器版函数加前缀（`Reg_LED_Init`）。但最终交作业/简历项目建议只留一套。

## 每写完一个模块怎么自测

```bat
:: ① 单文件语法自检（不用开 Keil，改完随手跑）
"C:\Keil_v5\ARM\ARMCC\Bin\armcc.exe" -c --cpu Cortex-M3 ^
  -D STM32F10X_MD -D USE_STDPERIPH_DRIVER ^
  -I start -I user -I library -I hardware -I system -I driver_reg ^
  -o %TEMP%\chk.o driver_reg\led.c

:: ② 整工程编译（换进分组后）
"C:\Keil_v5\UV4\UV4.exe" -b znkdxxt.uvprojx -j0 -o build.txt
:: 日志末行必须是 0 Error(s)
```

烧进去之后用这些手段确认寄存器真的写对了：

| 手段 | 看什么 |
|---|---|
| Keil 调试 → Peripherals → GPIO / TIM / USART | 你写的 `CRL`、`BSRR`、`CCR1`、`BRR` 值对不对（最直接，**先看这个**） |
| Peripherals → System Viewer → SysTick | LOAD/VAL/CTRL、COUNTFLAG |
| `printf` 打 `GPIOA->CRL` 等 | 形如 `0x0330` 就是 50MHz 推挽 |
| 实测 | LED 亮灭、串口能收到、OLED 有字、舵机角度、测距误差 |

## 寄存器操作 6 条铁律（写之前先读一遍）

1. **先开时钟**：`RCC->APB2ENR`（GPIO/USART/ADC1）或 `RCC->APB1ENR`（TIM2/TIM3）。不开时钟，写进去的位全部无效且不报错——最难查的 bug。
2. **只改自己的位**：置 1 用 `|=`，清 0 用 `&= ~`。`GPIOx->CRL = 0x00000030` 这种直接赋值会把同组其它引脚（LED、DHT11）的配置全冲掉。
3. **输出优先用 BSRR/BRR**，不要对 `ODR` 做 `|=`。前两者是硬件原子的，写 0 的位不受影响；`ODR |=` 是读-改-写，中断里改同组别的脚就会被覆盖。
4. **输入看 IDR，输出状态看 ODR**，别混用。
5. **`volatile` 不能少**：库已经用 `__IO`（= `volatile`）标好了自带的寄存器，你自己定义变量/指针指向寄存器时必须自己加，否则 `-O2` 下 `while(!(GPIOA->IDR & ...))` 会被优化成死循环。
6. **延时是时序的一部分**：DHT11、单总线、软件 I2C 这类，函数里不要调库函数（`GPIO_ReadInputDataBit` 每次十几条指令）。直接 `GPIOA->IDR & (1u<<6)` 一条搞定。

## 常用寄存器地址速查（F103C8T6，HCLK=72MHz）

| 外设 | 基址 | 你常动的偏移 |
|---|---|---|
| GPIOA | `0x4001 0800` | CRL 0x00、CRH 0x04、IDR 0x08、ODR 0x0C、BSRR 0x10、BRR 0x14 |
| GPIOB | `0x4001 0C00` | 同上 |
| GPIOC | `0x4001 1000` | 同上 |
| RCC | `0x4002 1000` | CFGR 0x04、APB2ENR 0x18、APB1ENR 0x1C |
| TIM2 | `0x4000 0000` | CR1 0x00、EGR 0x14、CCMR1 0x18、CCER 0x20、PSC 0x28、ARR 0x2C、CCR1 0x34 |
| TIM3 | `0x4000 0400` | 同上 |
| USART1 | `0x4001 3800` | SR 0x00、DR 0x04、BRR 0x08、CR1 0x0C、CR2 0x10 |
| ADC1 | `0x4001 2400` | SR 0x00、CR1 0x04、CR2 0x08、SMPR2 0x10、SQR1 0x2C、SQR3 0x34、DR 0x4C |
| SysTick | `0xE000 E010` | CTRL 0x00、LOAD 0x04、VAL 0x08 |
| NVIC | `0xE000 E100` | ISER[0] 0x00、ISER[1] 0x04 … |

RCC 使能位速查：APB2ENR 的 bit2=GPIOA、bit3=GPIOB、bit4=GPIOC、bit9=ADC1、bit14=USART1；APB1ENR 的 bit0=TIM2、bit1=TIM3。

## 引脚占用表（写驱动前必看，有冲突）

| 引脚 | 占用者 | 备注 |
|---|---|---|
| PA0 | PWM/舵机（TIM2_CH1） | 与 `gpio.c` 的输入脚冲突 |
| PA1 | LED1 | 与雨滴传感器 ADC 通道冲突 |
| PA2 | LED2 | **与矩阵键盘行 1 冲突** |
| PA3~PA5 | 矩阵键盘行 2~4 | |
| PA6 | DHT11 DQ | **与矩阵键盘列 1 冲突** |
| PA7 | 矩阵键盘列 2 | 也是 TIM3_CH2 的候选捕获脚 |
| PA9 / PA10 | USART1 TX / RX | |
| PB0 / PB1 | 矩阵键盘列 3 / 列 4 | |
| PB8 / PB9 | OLED SCL / SDA | |
| PB10 / PB11 | 超声波 TRIG / ECHO | |
| PB12 | 蜂鸣器 | |
| PB13 | 光敏 | |

同时用 DHT11 和 4x4 键盘会打架（PA6 被抢），写驱动时先想清楚用哪套。

## 进度表

| 模块 | 状态 |
|---|---|
| led | ☐ 待写 |
| Buzzer | ☐ 待写 |
| LightSensor | ☐ 待写 |
| delay | ☐ 待写 |
| Key | ☐ 待写 |
| dht11 | ☐ 待写 |
| adc | ☐ 待写 |
| PWM | ☐ 待写 |
| OLED | ☐ 待写 |
| usart1 | ☐ 待写 |
| hcsr04 | ☐ 待写 |
