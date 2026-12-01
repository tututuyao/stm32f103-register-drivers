#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f10x.h"

/* DHT11 DQ = PA6（外部 4.7k 上拉到 3.3V） */
#define DHT11_PORT   GPIOA
#define DHT11_PIN    (1U << 6)

void DHT11_Init(void);
uint8_t DHT11_Read_Data(uint8_t *temp, uint8_t *humi);   /* 0=成功 1=失败 */

#endif
