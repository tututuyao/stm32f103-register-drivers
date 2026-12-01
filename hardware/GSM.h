#ifndef __RAND_H
#define __RAND_H
int rand(void);
void srand(unsigned int seed);
void Generate_AccessCode(char* code, uint8_t length);
void DisplayAccessCodeOnOLED(uint8_t Line, uint8_t Column, uint8_t length);
#endif