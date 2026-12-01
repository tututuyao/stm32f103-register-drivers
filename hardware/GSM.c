#include "stm32f10x.h"
#include "Delay.h"
#include <time.h>
#include <string.h>
#include <stdio.h>
#include "OLED.h"
static unsigned int next = 1;
int rand(void) {
    next = next * 1103515245 + 12345;
    return (unsigned int)(next / 65536) % 32768;
}

void srand(unsigned int seed) {
    next = seed;
}
void Generate_AccessCode(char* code, uint8_t length)   
{
    static uint8_t initialized = 0;
    uint8_t i;
    const char charset[] = "123456789";
    
    if (!initialized) {
        srand(TIM2->CNT);
        initialized = 1;
    }
    
    for (i = 0; i < length; i++)
    {
        code[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    code[length] = '\0';
}
char * DisplayAccessCodeOnOLED(uint8_t Line, uint8_t Column, uint8_t length) {
    char code[17]; 
    Generate_AccessCode(code, length);
    OLED_ShowString(Line, Column, code);
	return code ;
}

