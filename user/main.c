#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "usart1.h"       // 串口驱动
#include "dht11.h"        // DHT11温湿度
#include <string.h>
#include <ctype.h>

int main(void)
{
    // 只保留必要外设初始化
    OLED_Init();
    Serial_Init();
    DHT11_Init();

    // OLED界面只保留标题+温湿度显示，清空其他多余行
    OLED_Clear();
    OLED_ShowString(1, 1, "DHT11 Temp&Humi");
    OLED_ShowString(3, 1, "Temp: -- C");
    OLED_ShowString(4, 1, "Humi: -- %RH");

    // 温湿度变量
    uint8_t temperature = 0;
    uint8_t humidity = 0;

    while (1)
    {
        // 读取DHT11温湿度
        if (DHT11_Read_Data(&temperature, &humidity) == 0)
        {
            // 读取成功，刷新OLED数值
            OLED_ShowNum(3, 7, temperature, 2);
            OLED_ShowNum(4, 7, humidity, 2);

            // ========== 串口数据包：只存放温度、湿度 ==========
            Serial_TxPacket[0] = temperature;
            Serial_TxPacket[1] = humidity;
            Serial_SendPacket();
        }
        else
        {
            // DHT11读取失败，OLED显示--
            OLED_ShowString(3, 7, "--");
            OLED_ShowString(4, 7, "--");
        }

        Delay_ms(500);
    }
}