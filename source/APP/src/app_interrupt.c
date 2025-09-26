#include "app_interrupt.h"

///  int32_t SYS_Test_Val = 0;
///  int32_t SYS_Test_Val_S = 0;


///  UART1中断函数
void Uart1_IRQHandler(void)
{
	///  注意清中断
	  if(Uart_GetStatus(M0P_UART1, UartRC))         //UART1数据接收
    {
        Uart_ClrStatus(M0P_UART1, UartRC);        //清中断状态位
        ///  u8RxData = Uart_ReceiveData(M0P_UART1);   //接收数据字节
        ///  u8RxCnt++;
			
				TaskUartRx_PC();
    }

    if(Uart_GetStatus(M0P_UART1, UartTC))         //UART1数据发送
    {
        Uart_ClrStatus(M0P_UART1, UartTC);        //清中断状态位
        ///  u8TxCnt++;
			
				TaskUartTx_PC();
    }

}

void Tim0_IRQHandler(void)
{
	
//	SYS_Test_Val++;
//	if(SYS_Test_Val >= 1000)
//	{
//		SYS_Test_Val = 0;
//		SYS_Test_Val_S++;
//		if(SYS_Test_Val_S%2 == 1)
//		{
//			DIG_A_SET(0);
//		}
//		else
//		{
//			DIG_A_SET(1);
//		}
//	}
	
	hsCH_Updata();
	
	ComTimeUpdate_PC();
	
	///  Display_Gear_Ticking_Updata();
	
	    //Timer0 模式0 溢出中断

		if (TRUE == Bt_GetIntFlag(TIM0))
    {
        Bt_ClearIntFlag(TIM0);
    }

}





//#endif


//#ifdef CONTROL_BOARD  ///  给下面

//void LpUart1_IRQHandler(void)
//{
//	///  注意清中断
//		if(LPUart_GetStatus(M0P_LPUART1, LPUartTC))
//    {
//        LPUart_ClrStatus(M0P_LPUART1, LPUartTC);   ///<清发送中断请求
//        
//        LPUart_DisableIrq(M0P_LPUART1,LPUartTxIrq);///<禁止发送中断
//        LPUart_EnableIrq(M0P_LPUART1,LPUartRxIrq); ///<使能接收中断
//			
//				///  TaskUartTx_PC();
//    }
//    
//    if(LPUart_GetStatus(M0P_LPUART1, LPUartRC))    ///接收数据
//    {
//        LPUart_ClrStatus(M0P_LPUART1, LPUartRC);   ///<清接收中断请求
//        ///  u8RxData = LPUart_ReceiveData(M0P_LPUART1);///读取数据
//        
//        LPUart_DisableIrq(M0P_LPUART1,LPUartRxIrq);///<禁止接收中断
//        LPUart_EnableIrq(M0P_LPUART1,LPUartTxIrq); ///<使能发送中断
//        
//        ///  LPUart_SendDataIt(M0P_LPUART1, ~u8RxData); ///把接收数据取反，并发送 
//				///  TaskUartTx_RC();
//    }
//	
//}


///*
//void Tim0_IRQHandler(void)
//{
//    
//    //Timer0 模式0 溢出中断
//    if(TRUE == Bt_GetIntFlag(TIM0, BtUevIrq))
//    {   
//        Bt_ClearIntFlag(TIM0,BtUevIrq); //中断标志清零
//    }
//}
//*/

//#endif

