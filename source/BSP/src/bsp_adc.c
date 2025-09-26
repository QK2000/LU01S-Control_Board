#include "bsp_adc.h"

void BSP_ADC_Init(void)
{
//	M0P_SYSCTRL->PERI_CLKEN_f.ADC=1;	//使能ADC时钟
//	M0P_BGR->CR_f.BGR_EN=1;		//使能BGR模块
//	M0P_ADC->CR0_f.EN=1;		//使能ADC模块
//	delay10us(20);
//	M0P_ADC->CR1_f.MODE=1;		//连续转换模式
//	M0P_ADC->CR0_f.INREFEN=0;
//	M0P_ADC->CR1_f.REGCMP=0;	//禁止区间比较
//	M0P_ADC->CR1_f.HTCMP=0;		//禁止高阈值比较
//	M0P_ADC->CR1_f.LTCMP=0;		//禁止低阈值比较
//	M0P_ADC->CR0_f.REF=3;		//参考电压为VCC  ///  1为内部2.5V
//	M0P_ADC->CR0_f.SAM=3;		//12个采样周期
//	M0P_ADC->CR0_f.CLKDIV=2;
//	M0P_ADC->CR1_f.ALIGN=0;
//	M0P_ADC->SQR0_f.CH0MUX=RES_IN_CH;
//	M0P_ADC->SQR0_f.CH1MUX=KEY_IN_CH;
//	M0P_ADC->SQR0_f.CH2MUX=OTHER_IN_CH;
//	///  M0P_ADC->SQR0_f.CH3MUX=Cur_IN3CH;
//	M0P_ADC->SQR2_f.CNT=3;
//	M0P_ADC->ICR_f.SQRIC=0;
	
	  stc_adc_cfg_t             stcAdcCfg;
    stc_adc_cont_cfg_t        stcAdcContCfg;
    stc_adc_irq_t             stcAdcIrq;    
    
    DDL_ZERO_STRUCT(stcAdcCfg);
    DDL_ZERO_STRUCT(stcAdcContCfg);
    DDL_ZERO_STRUCT(stcAdcIrq);
     
    Sysctrl_SetPeripheralGate(SysctrlPeripheralAdcBgr, TRUE);  //ADCBGR 外设时钟使能
    
    //ADC配置
    Adc_Enable();

		Bgr_BgrEnable();
    
    stcAdcCfg.enAdcOpMode = AdcContMode;                //连续采样模式
    stcAdcCfg.enAdcClkSel = AdcClkSysTDiv1;             //PCLK
    stcAdcCfg.enAdcSampTimeSel = AdcSampTime12Clk;       //8个采样时钟
    stcAdcCfg.enAdcRefVolSel = RefVolSelAVDD;           //参考电压:AVDD
    stcAdcCfg.bAdcInBufEn = FALSE;                      //电压跟随器如果使能，SPS采样速率 <=200K
    stcAdcCfg.enAdcTrig0Sel = AdcTrigDisable;           //ADC转换自动触发设置
    stcAdcCfg.enAdcTrig1Sel = AdcTrigDisable;
    Adc_Init(&stcAdcCfg);    
    
    stcAdcIrq.bAdcIrq = FALSE;                            //转换完成中断函数入口配置使能  ///  ？？？这个是啥？
    stcAdcIrq.bAdcRegCmp = FALSE;
    stcAdcIrq.bAdcHhtCmp = FALSE;
    stcAdcIrq.bAdcLltCmp = FALSE;
    Adc_CmpCfg(&stcAdcIrq);                              //结果比较中断使能/禁止配置

    stcAdcContCfg.enAdcContModeCh = AdcExInputCH4;      //通道4 P34
    stcAdcContCfg.u8AdcSampCnt    = 1;                  //只有一个通道   ///  CR2_f.ADCCNT
    stcAdcContCfg.bAdcResultAccEn = FALSE;               //累加使能  ///  CR1_f.RACC_EN
    Adc_ConfigContMode(&stcAdcCfg, &stcAdcContCfg);

    ///  Adc_EnableIrq();                                     //中断使能
    ///  EnableNvic(ADC_IRQn, IrqLevel3, TRUE);
}

void BSP_ADC_GPIO_Init(void)
{
		///< 开启GPIO外设时钟
    Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE);
    
    Gpio_SetAnalogMode(GpioPort3, GpioPin4);
}

void BSP_ADC_Start(void)
{
		Adc_Start();
}

uint16_t BSP_ADC_GetCHxValue(AdcChEnum ch)
{
	uint16_t res=0xFFFF;
	switch(ch)
	{
		case RES_IN_CH:
			res=M0P_ADC->RESULT4_f.RESULT4;
			break;
//		case KEY_IN_CH:
//			res=M0P_ADC->SQRRESULT1_f.RESULT;
//			break;
//		case OTHER_IN_CH:
//			res=M0P_ADC->SQRRESULT2_f.RESULT;
//			break;
//		case Cur_IN3CH:
//			res=M0P_ADC->SQRRESULT3_f.RESULT;
//			break;
	}
	return res;
}

