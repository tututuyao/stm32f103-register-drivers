#include "sb_rain.h"
#include "Delay.h"
 u8 times=10;
void RAIN_Init(void)
{
	
	{
		GPIO_InitTypeDef GPIO_InitStructure;
		
		RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA, ENABLE );	// ?? ADC IO????
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;					// ?? ADC IO ????
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		// ???????
		
		GPIO_Init(GPIOA, &GPIO_InitStructure);				// ??? ADC IO
 
	  RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
		ADC_DeInit(ADC1);

	RCC_ADCCLKConfig(RCC_PCLK2_Div6);

	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//????
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//?????
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//????
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;	//????
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;	//?????
	ADC_InitStructure.ADC_NbrOfChannel = 1;	//????
	ADC_Init(ADC1, &ADC_InitStructure);	//???ADC1

	ADC_Cmd(ADC1, ENABLE);

	ADC_ResetCalibration(ADC1);
	while(ADC_GetResetCalibrationStatus(ADC1) == SET);
	ADC_StartCalibration(ADC1);
	while(ADC_GetCalibrationStatus(ADC1) == SET);	
	}

}
 

uint16_t RAIN_ADC_Read(u8 ch)
{
	ADC_RegularChannelConfig(ADC1,ch,1,ADC_SampleTime_55Cycles5);
	ADC_SoftwareStartConvCmd(ADC1,ENABLE);
	while(!ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC));
	return ADC_GetConversionValue(ADC1);
}
 
u16 RAIN_GetData_Valus(u8 ch,u8 times)
{
	
	uint32_t  tempData = 0;
	u8 t;
	for (uint8_t i = 0; i < times; i++)
	{
		tempData += RAIN_ADC_Read(ch);
		Delay_ms(5);
	}
 
	tempData /= times;
	return tempData;
}
 