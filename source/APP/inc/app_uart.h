#ifndef APP_UART_H
#define APP_UART_H

#include "app.h"

#define CON_PC DE  ///  485DE使能

///  #define CRC_ON  ///  CRC校验是否启用

#define	COMMAXROW_PC			10
#define COMMAXLEN_PC			20
#define COMMAXUPPERLEN_PC 38
#define MAXOUTTIME_PC			20
#define TDATACD_PC				50
#define UARTTBUF_PC		M0P_UART1->SBUF_f.SBUF
#define UARTRBUF_PC		M0P_UART1->SBUF_f.SBUF

///  定义帧头帧尾
#define UARTDATAHEAD1 0x55
#define UARTDATAHEAD2 0xAA
#define UARTDATAEND1 0xFF
#define UARTDATAEND2 0xFF

#define UARTRDATAFROMKEYLEN 0x04  ///  从上板来的数据判断，包长度=4
#define UARTRDATAFROMUPPERLEN  0x1C  ///  从上板来的数据判断，包长度=13

#define UARTTDATASENDUPPERLEN  0x1D  ///  发给上位机的数据长度，包长度=29 =1D

#define UARTRDATAFROMCONTROLLEN  0x03  ///  从下板来的数据判断，包长度=3

#define CRCOFFSET 2 ///  CRC计算偏移量


///  定义位运算宏，DDL自带一个，不过是用来设置寄存器的。。。
#define SETBIT(x,y) x|=(1<<y)  ///  将X的第Y位置1
#define CLRBIT(x,y) x&=~(1<<y)  ///  将X的第Y位清0


typedef struct
{
	uint8_t Data[COMMAXROW_PC][COMMAXLEN_PC];
	uint8_t WriteRow;
	uint8_t ReadRow;
	uint8_t WriteLen;
	uint8_t OutTime;
}RData_PC;

typedef struct
{
	uint8_t Data[COMMAXROW_PC][COMMAXLEN_PC];
  uint8_t Len[COMMAXROW_PC];
  uint8_t WriteRow;
	uint8_t ReadRow;
  uint8_t ReadLen;
	uint8_t sendCD;
}TData_PC;

extern TData_PC tdata_PC;
extern RData_PC rdata_PC;
void UartDeal_PC(uint8_t *data);
void SendData_PC();
void SendDataUpper_PC(uint8_t ID,uint8_t cmd,uint8_t* data,uint8_t len);
uint8_t Crc8Calculate_PC(uint8_t *data,uint8_t len);
uint16_t Crc16Calculate_PC(uint8_t *data,uint8_t len);
uint8_t Crc16Check_PC(uint8_t *data,uint8_t len,uint16_t u16CrcResult);
uint16_t crc16_CCITT(uint8_t *ptr, uint16_t len);
void TaskUart_PC(void);
void ComTimeUpdate_PC(void);
void SendNbyte_PC(uint8_t *data,uint8_t len);
void TaskUartTx_PC(void);
void TaskUartRx_PC(void);
#endif
