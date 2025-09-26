#ifndef BSP_ADC_H
#define BSP_ADC_H


#include "bsp.h"

///  由于没看懂其采样过程所以这里移植充电器的采样流程

#define RES_IN AdcExInputCH4 //P34 (AIN4)
///  #define KEY_IN AdcExInputCH1 //PA01 (AIN1)
///  #define OTHER_IN AdcExInputCH3 //PA02 (AIN2)
///  #define CUR_IN3 AdcExInputCH3 //PA03 (AIN3)


typedef enum
{
	RES_IN_CH=RES_IN,
	///  KEY_IN_CH=KEY_IN,
	///  OTHER_IN_CH=OTHER_IN
	
}AdcChEnum;

void BSP_ADC_Init(void);
void BSP_ADC_GPIO_Init(void);
void BSP_ADC_Start(void);
uint16_t BSP_ADC_GetCHxValue(AdcChEnum ch);

#endif
