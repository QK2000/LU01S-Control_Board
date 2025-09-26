
#include "app_74hc595.h"


/********  74HC595 GPIO 配置 *************************/
void HC595_GPIO_Config(void)
{

}
 
 
/***
 *74HC595 发送一个字节 
 *即往74HC595的DS引脚发送一个字节
*/
void HC595_Send_Byte(uint8_t byte)
{
	uint8_t i;
	for (i = 0; i < 8; i ++)  //一个字节8位，传输8次，一次一位，循环8次，刚好移完8位
	{
	  /****  步骤1：将数据传到DS引脚    ****/
		if (byte & 0x80)        //先传输高位，通过与运算判断第八是否为1
			HC595_Data_High();    //如果第八位是1，则与 595 DS连接的引脚输出高电平
		else                    //否则输出低电平
			HC595_Data_Low();
		
		/*** 步骤2：SHCP每产生一个上升沿，当前的bit就被送入移位寄存器 ***/
		HC595_SHCP_Low();   // SHCP拉低
		HC595_Delay(1);           // 适当延时
		HC595_SHCP_High();  // SHCP拉高， SHCP产生上升沿
		///  HC595_Delay(1);
		
		byte <<= 1;		// 左移一位，将低位往高位移，通过	if (byte & 0x80)判断低位是否为1
	}
}
 
/**
 *74HC595输出锁存 使能 
**/
void HC595_CS(void) 
{
	/**  步骤3：STCP产生一个上升沿，移位寄存器的数据移入存储寄存器  **/
	HC595_STCP_Low();   // 将STCP拉低
	HC595_Delay(1);           // 适当延时
	HC595_STCP_High();  // 再将STCP拉高，STCP即可产生一个上升沿
	HC595_Delay(1);
}
 
/**
 *发送多个字节
 *便于级联时数据的发送
 *级联N级，就需要发送N个字节控制HC595
***/
void HC595_Send_Multi_Byte(uint8_t *data, uint16_t len)
{
	HC595_SRCLR_Low();
	HC595_SRCLR_High();
	uint8_t i;
	for (i = 0; i < len; i ++ ) // len 个字节
	{
		HC595_Send_Byte(data[i]);
	}
	
	HC595_CS(); //先把所有字节发送完，再使能输出
}
 
void HC595_Delay(uint16_t t)
{
	///  __NOP();
	for (; t != 0; t --);
}


