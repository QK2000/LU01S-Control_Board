#include "app_adc.h"
#include "stdio.h"
#include "math.h"
ADC_SAMPLE s_tAdc_Sample[ADC_CH_COUNT];

//uint16_t ADC_TEST_Val_CH0 = 0;
//uint16_t ADC_TEST_Val_CH1 = 0;
//uint16_t ADC_TEST_Val_CH2 = 0;
//uint16_t ADC_TEST_Val_CH3 = 0;

extern SAppSta Sta;
/***************************************************************
*函数名称	：	TaskAdc
*功能说明	：	ADC任务部分，读ADC计算电流值
*形参			：	NULL
*返回值		：	NULL
***************************************************************/
void TaskAdc(void)
{
		///  static uint16_t inVolOKTime=0;
		///  static uint16_t inVolNotOKTime=0;
		///  uint8_t i;
		BSP_ADC_Start();
    ADC_Sample(RES_IN_CH,ADC_SAMPLE_SIZE,&(s_tAdc_Sample[AD_RES_IN0]));
    ///  ADC_Sample(KEY_IN_CH,ADC_SAMPLE_SIZE,&(s_tAdc_Sample[AD_KEY_IN1]));
    ///  ADC_Sample(OTHER_IN_CH,ADC_SAMPLE_SIZE,&(s_tAdc_Sample[AD_OTHER_IN3]));
    ///  ADC_Sample(Cur_IN3CH,ADC_SAMPLE_SIZE,&(s_tAdc_Sample[AD_IN3_CUR]));

		///////////////////
		
		if (ADC_bufIsFull(&(s_tAdc_Sample[AD_RES_IN0])))
    {
      
			///  Sta.ResIn.Res_In_Val = ADCValue_handle(&(s_tAdc_Sample[AD_RES_IN0]),ADC_SAMPLE_SIZE);
			
			ADC_ClearFullFlag(&(s_tAdc_Sample[AD_RES_IN0]));
    }
//		if (ADC_bufIsFull(&(s_tAdc_Sample[AD_KEY_IN1])))
//    {/*输出电流转化完成*/
//			
//			Sta.ResIn.Key_In_Val = ADCValue_handle(&(s_tAdc_Sample[AD_KEY_IN1]),ADC_SAMPLE_SIZE);
//			///  aSta.adcV.ADOutputCurValue = ADCValue_handle(&(s_tAdc_Sample[ADOutputCur]),ADC_SAMPLE_SIZE);
//			///  aSta.adcV.OutputCurValue=GetOutputCur(0.005,40.0,5.0,aSta.adcV.ADOutputCurValue);
//			ADC_ClearFullFlag(&(s_tAdc_Sample[AD_KEY_IN1]));
//    }
//		if (ADC_bufIsFull(&(s_tAdc_Sample[AD_OTHER_IN3])))
//    {/*输出电流转化完成*/
//			
//			Sta.ResIn.Other_IN_Val = ADCValue_handle(&(s_tAdc_Sample[AD_OTHER_IN3]),ADC_SAMPLE_SIZE);
//			///  aSta.adcV.ADOutputCurValue = ADCValue_handle(&(s_tAdc_Sample[ADOutputCur]),ADC_SAMPLE_SIZE);
//			///  aSta.adcV.OutputCurValue=GetOutputCur(0.005,40.0,5.0,aSta.adcV.ADOutputCurValue);
//			ADC_ClearFullFlag(&(s_tAdc_Sample[AD_OTHER_IN3]));
//    }
//		if (ADC_bufIsFull(&(s_tAdc_Sample[AD_IN3_CUR])))
//    {/*输出电流转化完成*/
//      
//			ADC_TEST_Val_CH0 = ADCValue_handle(&(s_tAdc_Sample[AD_IN3_CUR]),ADC_SAMPLE_SIZE);
//			///  aSta.adcV.ADOutputCurValue = ADCValue_handle(&(s_tAdc_Sample[ADOutputCur]),ADC_SAMPLE_SIZE);
//			///  aSta.adcV.OutputCurValue=GetOutputCur(0.005,40.0,5.0,aSta.adcV.ADOutputCurValue);
//			ADC_ClearFullFlag(&(s_tAdc_Sample[AD_IN3_CUR]));
//    }
    

}


///  其实是有点懵逼的，就是一个H桥下桥臂电阻。但是吧，它给的是内部限流的公式，闹懵逼了。。。
///  嘛，感觉这个VCC参考源有点不准啊。。。
float	GetActCur(float Rs, float Vref, uint16_t AdcVal)
{
	float ActCur;
	ActCur = ((((float)(AdcVal*1.0f/4095.0))*Vref*1000.0)/Rs)*CURADCCURRENT;  ///  这里输出为mA
	
	return ActCur;
}




/*
///< 读取温度函数
double ReadNtcValue(uint16_t dat)
{ 
	double rv = 0;
	double rt = 0;
	double tmp = 0;
	
	//ADC为12位ADC,求出NTC电压:RV=ADCValu/4096*BaseVoltag
	rv = BaseVol/4096.0*(double)dat;
	rt=rv*2.0/(BaseVol-rv);//求出当前温度阻值 (BaseVoltage-RV)/上面分压电阻=RV/RT;
	tmp=1.0/(1.0/TN+(log(rt/RN)/B))-273.15;//%RT = RN exp*B(1/T-1/TN)%
	
	return tmp;
}
*/



uint16_t ADCValue_handle(ADC_SAMPLE *p_Sample,uint8_t ADC_Buf_SIZE_X)
{
   uint8_t i = 0;
   uint32_t Adc_Value = 0;
   
   if(ADC_bufIsFull(p_Sample))
   {
       for(i = 0; i < ADC_Buf_SIZE_X; i++)
       {
           Adc_Value += p_Sample->buf[i];
       }
       
       Adc_Value = Adc_Value / ADC_Buf_SIZE_X;

       return (uint16_t) Adc_Value;
   }
   else
   {
       return ADC_BUF_NOT_FULL; 
   }
}

/*******************************************************
*
* Function name : ADC_bufIsFull
* Description   : 返回ADC_SAMPLE fullflag的值
* Parameter     : 
*               @p_Sample ADC_SAMPLE       
* Return        : 
*              1：fullflag = 1
*              0：fullflag = 0   
**********************************************************/
uint8_t ADC_bufIsFull(ADC_SAMPLE *p_Sample) 
{
	if(p_Sample->fullflag)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}


/*******************************************************
*
* Function name : ADC_Sample
* Description   : 将ADC转化的结果存在ADC_SAMPLE中
* Parameter     : 
*               @ADC_Channel    ADC转化的通道
*               @ADC_Buf_SIZE_X 最多储存的次数 
*               @p_Sample       ADC_SAMPLE
* Return        : NULL
**********************************************************/
void ADC_Sample(AdcChEnum ch, uint8_t ADC_Buf_SIZE_X, ADC_SAMPLE *p_Sample)
{
	if( p_Sample->fullflag == 0 ) //p_Sample->fullflag == 0
	{
		p_Sample->buf[p_Sample->write] = BSP_ADC_GetCHxValue(ch);
       
		if(++p_Sample->write >= ADC_Buf_SIZE_X)/*AD转化完成*/
		{
			p_Sample->write = 0;
			p_Sample->fullflag = 1;
		}
	}
}

/*******************************************************
*
* Function name : ADC_ClearFullFlag
* Description   : 清除ADC_SAMPLE fullflag
* Parameter     :  
*               @p_Sample ADC_SAMPLE
*        
* Return        : NULL
**********************************************************/
void ADC_ClearFullFlag(ADC_SAMPLE *p_Sample)
{
   p_Sample->fullflag = 0;	
}


