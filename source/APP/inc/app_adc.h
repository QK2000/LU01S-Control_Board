#ifndef APP_ADC_H
#define APP_ADC_H

#include "app.h"
#include "bsp_adc.h"

#define	ADC_CH_COUNT		1


#define AD_RES_IN0 0 //P34 (AIN4)  ///  ADC通道0，IN0电流
///  #define AD_KEY_IN1 1 //PB12 (AIN19)  ///  ADC通道1，IN1电流
///  #define AD_OTHER_IN3 2 //PA07 (AIN7)  ///  ADC通道2，IN2电流
///  #define AD_IN3_CUR 3 //PA03 (AIN3)  ///  ADC通道3，IN3电流


#define	ADC_SAMPLE_SIZE		2        /*ADC检测次数 50*/
#define	ADC_BUF_NOT_FULL	0xFFFF    /*ADC未完成检测*/


#define B 			3950.0 		//温度系数
#define TN 			298.15		//额定温度(绝对温度加常温:273.15+25)
#define RN 			10				//额定阻值(绝对温度时的电阻值10k)
#define BaseVol 5.0				//ADC基准电压

///  电流计算纠偏系数
#define CURADCCURRENT 1.0f

#define ADCVREF 5.0f  ///  ADC参考电压，单位V
#define ADCRS 0.1f  ///  采样电阻，单位Ω

typedef struct 
{
	uint16_t buf[ADC_SAMPLE_SIZE]; /*储存ADC数据 */
	uint8_t	write;                 /*当前存储ADC数据位置*/
	uint8_t	fullflag;              /*标志50次ADC检测完成*/      
}ADC_SAMPLE;

extern ADC_SAMPLE s_tAdc_Sample[ADC_CH_COUNT];
void TaskAdc(void);

float	GetActCur(float Rs, float Vref, uint16_t AdcVal);  ///  这里输出为mA
///  double ReadNtcValue(uint16_t dat);

uint8_t ADC_bufIsFull(ADC_SAMPLE *p_Sample);
void ADC_ClearFullFlag(ADC_SAMPLE *p_Sample);
uint16_t ADCValue_handle(ADC_SAMPLE *p_Sample,uint8_t ADC_Buf_SIZE_X);
void ADC_Sample(AdcChEnum ch,uint8_t ADC_Buf_SIZE_X,ADC_SAMPLE *p_Sample);



#endif

