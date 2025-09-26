#include "bsp.h"


void BSP_Init(void)
{
		BSP_SYS_Clk_Init();
		BSP_WDT_Init();
		BSP_CRC_Init();
		BSP_TIM0_Init(12000);  ///  定时器0
		
		///  BSP_ADC_Init();
		///  BSP_ADC_GPIO_Init();
	
		BSP_UART1_GPIO_Init();
		BSP_UART1_Init();
	
		///  BSP_GPIO_Init();
	  BSP_GPIO_Init_1();
	
	
}

///  配置PLL时钟48MHz
///  这玩意没有PLL，RCH最高24M，所以就是24M。。。
void BSP_SYS_Clk_Init(void)
{
//    stc_sysctrl_clk_cfg_t stcCfg;
//    stc_sysctrl_pll_cfg_t stcPLLCfg;    
//    
//    ///< 开启FLASH外设时钟
//    Sysctrl_SetPeripheralGate(SysctrlPeripheralFlash, TRUE);
//    
//    ///< 因将要倍频的PLL作为系统时钟HCLK会达到48MHz：所以此处预先设置FLASH 读等待周期为1 cycle(默认值为0 cycle)
//    Flash_WaitCycle(FlashWaitCycle2);
//    
//    ///< 时钟初始化前，优先设置要使用的时钟源：此处配置PLL
//    Sysctrl_SetRCHTrim(SysctrlRchFreq4MHz);             //PLL使用RCH作为时钟源，因此需要先设置RCH    
//    
//    stcPLLCfg.enInFreq    = SysctrlPllInFreq4_6MHz;     //RCH 4MHz
//    stcPLLCfg.enOutFreq   = SysctrlPllOutFreq36_48MHz;  //PLL 输出48MHz
//    stcPLLCfg.enPllClkSrc = SysctrlPllRch;              //输入时钟源选择RCH
//    stcPLLCfg.enPllMul    = SysctrlPllMul12;            //4MHz x 12 = 48MHz
//    Sysctrl_SetPLLFreq(&stcPLLCfg);       
//    
//    ///< 选择PLL作为HCLK时钟源;
//    stcCfg.enClkSrc  = SysctrlClkPLL;
//		///< HCLK 为SYSCLK
//    stcCfg.enHClkDiv = SysctrlHclkDiv1;
//    ///< PCLK 为HCLK
//    stcCfg.enPClkDiv = SysctrlPclkDiv1;
//    ///< 系统时钟初始化
//    Sysctrl_ClkInit(&stcCfg);    

/////////////////////////////////
		
		stc_sysctrl_clk_cfg_t stcCfg;

    ///< 开启FLASH外设时钟
    Sysctrl_SetPeripheralGate(SysctrlPeripheralFlash, TRUE);

    ///<========================== 时钟初始化配置 ===================================
    Flash_WaitCycle(FlashWaitCycle1);

    ///< 时钟初始化前，优先设置要使用的时钟源：此处设置RCH为4MHz
    Sysctrl_SetRCHTrim(SysctrlRchFreq24MHz);

    ///< 选择内部RCH作为HCLK时钟源;
    stcCfg.enClkSrc    = SysctrlClkRCH;
    ///< HCLK SYSCLK/1
    stcCfg.enHClkDiv   = SysctrlHclkDiv1;
    ///< PCLK 为HCLK/1
    stcCfg.enPClkDiv   = SysctrlPclkDiv1;
    ///< 系统时钟初始化
    Sysctrl_ClkInit(&stcCfg);
}

void BSP_CRC_Init(void)
{
	Sysctrl_SetPeripheralGate(SysctrlPeripheralCrc, TRUE);       ///< 开启CRC外设时钟模块
}

static void BSP_WDT_Init(void)
{
		///< 开启WDT外设时钟
    Sysctrl_SetPeripheralGate(SysctrlPeripheralWdt,TRUE);
    ///< WDT 初始化
    Wdt_Init(WdtResetEn, WdtT3s28);  ///  3.28s
	
		Wdt_Start();
	
}

void BSP_Feed_WDT(void)
{
	
		Wdt_Feed();
}

void BSP_SYS_Soft_Reset(void)
{
		///  关闭所有中断
    ///  __set_FAULTMASK(1); 
    ///  复位
    NVIC_SystemReset(); 
}

///  配置系统定时器1ms中断
///  华大的库使用重载系统定时器进行delay，故放弃该中断
void BSP_SYS_TIM_Init(void)
{
		SysTick_Config(Sysctrl_GetHClkFreq()/1000);
}


///  Timer0 配置; 4分频,周期12000-->12000*(1/48M) * 4 = 0.001s
///  中断优先级0
void BSP_TIM0_Init(uint16_t u16Period)
{
    uint16_t                  u16ArrValue;
    uint16_t                  u16CntValue;
    stc_bt_cfg_t     stcCfg;
    
    DDL_ZERO_STRUCT(stcCfg);
    
    Sysctrl_SetPeripheralGate(SysctrlPeripheralBt, TRUE); //Base Timer外设时钟使能
    
    stcCfg.enGateP = BtPositive;
    stcCfg.enGate  = BtGateDisable;
    stcCfg.enPRS   = BtPCLKDiv2;
    stcCfg.enTog   = BtTogDisable;
    stcCfg.enCT    = BtTimer;
    stcCfg.enMD    = BtMode2;
	
    Bt_Init(TIM0, &stcCfg);                   //TIM0 的模式0功能初始化
    
	
		
    u16ArrValue = 0x10000 - u16Period;
    Bt_ARRSet(TIM0, u16ArrValue);                        //设置重载值(ARR = 0x10000 - 周期)
    
    u16CntValue = 0x10000 - u16Period;
    Bt_Cnt16Set(TIM0, u16CntValue);                      //设置计数初值
    
		///  中断使能
    Bt_ClearIntFlag(TIM0);
    Bt_EnableIrq(TIM0);
    EnableNvic(TIM0_IRQn, IrqLevel3, TRUE);              //TIM0中断使能，优先级0
		
		///
		
		Bt_Run(TIM0);        //TIM0 运行。
		
}


void BSP_UART1_GPIO_Init(void)
{
	  stc_gpio_cfg_t stcGpioCfg;

    DDL_ZERO_STRUCT(stcGpioCfg);

    Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio,TRUE); //使能GPIO模块时钟

    ///<TX
    stcGpioCfg.enDir = GpioDirOut;
    Gpio_Init(GpioPort3, GpioPin5, &stcGpioCfg);
    Gpio_SetAfMode(GpioPort3, GpioPin5, GpioAf1);          //配置PA02 端口为URART1_TX

    ///<RX
    stcGpioCfg.enDir = GpioDirIn;
    Gpio_Init(GpioPort3, GpioPin6, &stcGpioCfg);
    Gpio_SetAfMode(GpioPort3, GpioPin6, GpioAf1);          //配置PA03 端口为URART1_RX
}

//串口配置
void BSP_UART1_Init(void)
{
		uint16_t timer=0;

    stc_uart_baud_cfg_t stcBaud;
    stc_bt_cfg_t stcBtCfg;

    DDL_ZERO_STRUCT(stcBaud);
    DDL_ZERO_STRUCT(stcBtCfg);

    //外设时钟使能
    Sysctrl_SetPeripheralGate(SysctrlPeripheralBt,TRUE);//模式0/2可以不使能
    Sysctrl_SetPeripheralGate(SysctrlPeripheralUart1,TRUE);

    stcBaud.bDbaud  = 0u;//双倍波特率功能
    stcBaud.u32Baud = 9600u;//更新波特率位置
    stcBaud.enMode  = UartMode3; //计算波特率需要模式参数
    stcBaud.u32Pclk = Sysctrl_GetPClkFreq(); //获取PCLK
    timer = Uart_SetBaudRate(M0P_UART1, &stcBaud);

    stcBtCfg.enMD = BtMode2;
    stcBtCfg.enCT = BtTimer;
    Bt_Init(TIM1, &stcBtCfg);//调用basetimer1设置函数产生波特率
    Bt_ARRSet(TIM1,timer);
    Bt_Cnt16Set(TIM1,timer);
    Bt_Run(TIM1);
		
		///////////////////////////////////////////
		stc_uart_cfg_t  stcCfg;


    stcCfg.enRunMode = UartMode1;
    Uart_Init(M0P_UART1, &stcCfg);


		///<UART中断使能
    Uart_ClrStatus(M0P_UART1,UartRC);                ///<清接收请求
    Uart_ClrStatus(M0P_UART1,UartTC);                ///<清接收请求
    Uart_EnableIrq(M0P_UART1,UartRxIrq);             ///<使能串口接收中断
    Uart_EnableIrq(M0P_UART1,UartTxIrq);             ///<使能串口接收中断
    EnableNvic(UART1_IRQn, IrqLevel0, TRUE);       ///<系统中断使能


}

/////  GPIO配置


void BSP_GPIO_Init_1(void)
{
	
		stc_gpio_cfg_t stcGpioCfg;
    
    ///< 打开GPIO外设时钟门控
    Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE); 
    
    ///< 端口方向配置->输出(其它参数与以上（输入）配置参数一致)
    stcGpioCfg.enDir = GpioDirOut;
    stcGpioCfg.enPu = GpioPuEnable;
    stcGpioCfg.enPd = GpioPdDisable;
    stcGpioCfg.enDrv = GpioDrvH;
		stcGpioCfg.bOutputVal = FALSE;
		stcGpioCfg.enOD = GpioOdDisable;
		
    
    ///  初始化
		///  RCLK/STCP
    Gpio_Init(GpioPort2, GpioPin6, &stcGpioCfg);
		///  SRCLR/MR#
    Gpio_Init(GpioPort2, GpioPin4, &stcGpioCfg);
		///  DATA_IN
    Gpio_Init(GpioPort2, GpioPin5, &stcGpioCfg);
		///  SRCLK/SHCP
    Gpio_Init(GpioPort2, GpioPin3, &stcGpioCfg);

		Gpio_WriteOutputIO(GpioPort2, GpioPin6, TRUE);
		Gpio_WriteOutputIO(GpioPort2, GpioPin4, TRUE);
		Gpio_WriteOutputIO(GpioPort2, GpioPin5, TRUE);
		Gpio_WriteOutputIO(GpioPort2, GpioPin3, TRUE);
		
		///////////////////////////////////////////
		stcGpioCfg.enDir = GpioDirOut;
    stcGpioCfg.enPu = GpioPuEnable;
    stcGpioCfg.enPd = GpioPdDisable;
    stcGpioCfg.enDrv = GpioDrvH;
		stcGpioCfg.bOutputVal = TRUE;
		stcGpioCfg.enOD = GpioOdDisable;
		
		///  DE
    Gpio_Init(GpioPort3, GpioPin4, &stcGpioCfg);
		
		////////////////////////////////////////////////////////////////
		stcGpioCfg.enDir = GpioDirIn;
    stcGpioCfg.enPu = GpioPuDisable;
    stcGpioCfg.enPd = GpioPdDisable;
    stcGpioCfg.enDrv = GpioDrvH;
		stcGpioCfg.bOutputVal = FALSE;
		stcGpioCfg.enOD = GpioOdDisable;
		
		///  KEY2
    Gpio_Init(GpioPort0, GpioPin1, &stcGpioCfg);
		///  KEY5
    Gpio_Init(GpioPort0, GpioPin2, &stcGpioCfg);
		///  KEY3
    Gpio_Init(GpioPort0, GpioPin3, &stcGpioCfg);
		///  KEY1
		Gpio_Init(GpioPort3, GpioPin2, &stcGpioCfg);
		///  KEY4
		Gpio_Init(GpioPort3, GpioPin3, &stcGpioCfg);
		
		
}

//void BSP_GPIO_Init(void)
//{
//		///  DE
//		M0P_GPIO->PCADS_f.PC15=0;   //数字端口
//		M0P_GPIO->PC15_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PCDIR_f.PC15=0;   //输出模式
//		M0P_GPIO->PCDR_f.PC15=0;   //驱动能力高
//		M0P_GPIO->PCOUT_f.PC15=0;		//输出高电平
//		///  LED1
//		M0P_GPIO->PAADS_f.PA09=0;   //数字端口
//		M0P_GPIO->PA09_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADIR_f.PA09=0;   //输出模式
//		M0P_GPIO->PADR_f.PA09=0;   //驱动能力高
//		M0P_GPIO->PAOUT_f.PA09=1;		//输出高电平
//		///  LED2
//		M0P_GPIO->PAADS_f.PA10=0;   //数字端口
//		M0P_GPIO->PA10_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADIR_f.PA10=0;   //输出模式
//		M0P_GPIO->PADR_f.PA10=0;   //驱动能力高
//		M0P_GPIO->PAOUT_f.PA10=1;		//输出高电平
//		///  LED3
//		M0P_GPIO->PAADS_f.PA11=0;   //数字端口
//		M0P_GPIO->PA11_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADIR_f.PA11=0;   //输出模式
//		M0P_GPIO->PADR_f.PA11=0;   //驱动能力高
//		M0P_GPIO->PAOUT_f.PA11=1;		//输出高电平
//		///  LED4
//		M0P_GPIO->PAADS_f.PA12=0;   //数字端口
//		M0P_GPIO->PA12_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADIR_f.PA12=0;   //输出模式
//		M0P_GPIO->PADR_f.PA12=0;   //驱动能力高
//		M0P_GPIO->PAOUT_f.PA12=1;		//输出高电平
//		///  Buzz
//		M0P_GPIO->PAADS_f.PA07=0;   //数字端口
//		M0P_GPIO->PA07_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADIR_f.PA07=0;   //输出模式
//		M0P_GPIO->PADR_f.PA07=0;   //驱动能力高
//		M0P_GPIO->PAOUT_f.PA07=0;		//输出低电平
//		
//		///  LED_Balance
//		M0P_GPIO->PBADS_f.PB00=0;   //数字端口
//		M0P_GPIO->PB00_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PBDIR_f.PB00=0;   //输出模式
//		M0P_GPIO->PBDR_f.PB00=0;   //驱动能力高
//		M0P_GPIO->PBOUT_f.PB00=1;		//输出高电平
//		
//		////////////////////////////////
//		///  反一下？
//		///  R1
//		M0P_GPIO->PAADS_f.PA00=0;   //数字端口
//		M0P_GPIO->PA00_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADR_f.PA00=1;   //驱动能力低
//		M0P_GPIO->PADIR_f.PA00=1;   //输入模式
//		M0P_GPIO->PAPD_f.PA00=1;   //内部上拉  PD上拉,PU上拉

//		///  R2
//		M0P_GPIO->PAADS_f.PA01=0;   //数字端口
//		M0P_GPIO->PA01_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADR_f.PA01=1;   //驱动能力低
//		M0P_GPIO->PADIR_f.PA01=1;   //输入模式
//		M0P_GPIO->PAPD_f.PA01=1;   //内部上拉  PD上拉,PU上拉
//		///  R3
//		M0P_GPIO->PAADS_f.PA02=0;   //数字端口
//		M0P_GPIO->PA02_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADR_f.PA02=1;   //驱动能力低
//		M0P_GPIO->PADIR_f.PA02=1;   //输入模式
//		M0P_GPIO->PAPD_f.PA02=1;   //内部上拉  PD上拉,PU上拉
//		
////		M0P_GPIO->PADIR_f.PA02=0;   //输出模式
////		M0P_GPIO->PADR_f.PA02=1;   //驱动能力高
////		M0P_GPIO->PAOUT_f.PA02=1;		//输出高电平
//		
//		///  LINE1
//		M0P_GPIO->PAADS_f.PA03=0;   //数字端口
//		M0P_GPIO->PA03_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADIR_f.PA03=0;   //输出模式
//		M0P_GPIO->PAOD_f.PA03=1;  ///  开漏
//		M0P_GPIO->PADR_f.PA03=0;   //驱动能力高
//		M0P_GPIO->PAOUT_f.PA03=1;		//输出高电平
//		///  LINE2
//		M0P_GPIO->PAADS_f.PA04=0;   //数字端口
//		M0P_GPIO->PA04_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADIR_f.PA04=0;   //输出模式
//		M0P_GPIO->PAOD_f.PA04=1;  ///  开漏
//		M0P_GPIO->PADR_f.PA04=0;   //驱动能力高
//		M0P_GPIO->PAOUT_f.PA04=1;		//输出高电平
//		///  LINE3
//		M0P_GPIO->PAADS_f.PA05=0;   //数字端口
//		M0P_GPIO->PA05_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADIR_f.PA05=0;   //输出模式
//		M0P_GPIO->PAOD_f.PA05=1;  ///  开漏
//		M0P_GPIO->PADR_f.PA05=0;   //驱动能力高
//		M0P_GPIO->PAOUT_f.PA05=1;		//输出高电平
//		///  LINE4
//		M0P_GPIO->PAADS_f.PA06=0;   //数字端口
//		M0P_GPIO->PA06_SEL_f.SEL=0; //通用端口
//		M0P_GPIO->PADIR_f.PA06=0;   //输出模式
//		M0P_GPIO->PAOD_f.PA06=1;  ///  开漏
//		M0P_GPIO->PADR_f.PA06=0;   //驱动能力高
//		M0P_GPIO->PAOUT_f.PA06=1;		//输出高电平
//		
//}



//#endif



/////////////////////////////////////////////////////////////
/////  系统时钟测试
//void BSP_SYS_Test(void)
//{
//    stc_gpio_cfg_t        stcGpioCfg;
//    
//    ///< 开启GPIO外设时钟
//    Sysctrl_SetPeripheralGate(SysctrlPeripheralGpio, TRUE);
//    
//    ///< 配置PLL从GPIO输出
//    ///< 端口方向配置->输出
//    stcGpioCfg.enDir = GpioDirOut;
//    ///< 端口驱动能力配置->高驱动能力
//    stcGpioCfg.enDrv = GpioDrvH;
//    ///< 端口上下拉配置->无上下拉
//    stcGpioCfg.enPu = GpioPuDisable;
//    stcGpioCfg.enPd = GpioPdDisable;
//    ///< 端口开漏输出配置->开漏输出关闭
//    stcGpioCfg.enOD = GpioOdDisable;
//    ///< GPIO IO PB00初始化
//    Gpio_Init(GpioPortB, GpioPin0, &stcGpioCfg);
//    ///< GPIO IO PA01初始化
//    Gpio_Init(GpioPortA, GpioPin1, &stcGpioCfg);
//    
//    ///< 设置PLL从PB00输出
//    Gpio_SetAfMode(GpioPortB, GpioPin0, GpioAf7);  ///  正确的48m
//    
//    ///< 设置HCLK从PA01输出
//    Gpio_SfHClkOutputCfg(GpioSfHclkOutEnable, GpioSfHclkOutDiv1);  ///  正确的48m
//    Gpio_SetAfMode(GpioPortA, GpioPin1, GpioAf6);

//}



