#include "app_uart.h"

extern SAppSta Sta;


TData_PC tdata_PC;
RData_PC rdata_PC;


///////////////////////////////////////////////////////
static const uint8_t Crc8_Table[256] = {
    0x00, 0x07, 0x0E, 0x09, 0x1C, 0x1B, 0x12, 0x15, 0x38, 0x3F, 0x36, 0x31, 0x24, 0x23, 0x2A, 0x2D,
    0x70, 0x77, 0x7E, 0x79, 0x6C, 0x6B, 0x62, 0x65, 0x48, 0x4F, 0x46, 0x41, 0x54, 0x53, 0x5A, 0x5D,
    0xE0, 0xE7, 0xEE, 0xE9, 0xFC, 0xFB, 0xF2, 0xF5, 0xD8, 0xDF, 0xD6, 0xD1, 0xC4, 0xC3, 0xCA, 0xCD,
    0x90, 0x97, 0x9E, 0x99, 0x8C, 0x8B, 0x82, 0x85, 0xA8, 0xAF, 0xA6, 0xA1, 0xB4, 0xB3, 0xBA, 0xBD,
    0xC7, 0xC0, 0xC9, 0xCE, 0xDB, 0xDC, 0xD5, 0xD2, 0xFF, 0xF8, 0xF1, 0xF6, 0xE3, 0xE4, 0xED, 0xEA,
    0xB7, 0xB0, 0xB9, 0xBE, 0xAB, 0xAC, 0xA5, 0xA2, 0x8F, 0x88, 0x81, 0x86, 0x93, 0x94, 0x9D, 0x9A,
    0x27, 0x20, 0x29, 0x2E, 0x3B, 0x3C, 0x35, 0x32, 0x1F, 0x18, 0x11, 0x16, 0x03, 0x04, 0x0D, 0x0A,
    0x57, 0x50, 0x59, 0x5E, 0x4B, 0x4C, 0x45, 0x42, 0x6F, 0x68, 0x61, 0x66, 0x73, 0x74, 0x7D, 0x7A,
    0x89, 0x8E, 0x87, 0x80, 0x95, 0x92, 0x9B, 0x9C, 0xB1, 0xB6, 0xBF, 0xB8, 0xAD, 0xAA, 0xA3, 0xA4,
    0xF9, 0xFE, 0xF7, 0xF0, 0xE5, 0xE2, 0xEB, 0xEC, 0xC1, 0xC6, 0xCF, 0xC8, 0xDD, 0xDA, 0xD3, 0xD4,
    0x69, 0x6E, 0x67, 0x60, 0x75, 0x72, 0x7B, 0x7C, 0x51, 0x56, 0x5F, 0x58, 0x4D, 0x4A, 0x43, 0x44,
    0x19, 0x1E, 0x17, 0x10, 0x05, 0x02, 0x0B, 0x0C, 0x21, 0x26, 0x2F, 0x28, 0x3D, 0x3A, 0x33, 0x34,
    0x4E, 0x49, 0x40, 0x47, 0x52, 0x55, 0x5C, 0x5B, 0x76, 0x71, 0x78, 0x7F, 0x6A, 0x6D, 0x64, 0x63,
    0x3E, 0x39, 0x30, 0x37, 0x22, 0x25, 0x2C, 0x2B, 0x06, 0x01, 0x08, 0x0F, 0x1A, 0x1D, 0x14, 0x13,
    0xAE, 0xA9, 0xA0, 0xA7, 0xB2, 0xB5, 0xBC, 0xBB, 0x96, 0x91, 0x98, 0x9F, 0x8A, 0x8D, 0x84, 0x83,
    0xDE, 0xD9, 0xD0, 0xD7, 0xC2, 0xC5, 0xCC, 0xCB, 0xE6, 0xE1, 0xE8, 0xEF, 0xFA, 0xFD, 0xF4, 0xF3
};

///  uint8_t Crc8_Table_Test[256] ={0};

void Crc8_Creat_Crc8_Table(void)
{
	int16_t i = 0;
	int16_t j = 0;
	
	uint8_t crc8 = 0;
	
	for (i = 0; i < 256; i++) 
	{
		crc8 = i;
		for (j = 0; j < 8; j++) 
		{
			if (crc8 & 0x80)
			{
				crc8 = (crc8 << 1) ^ 0x07;
			}
			else
			{
				crc8 = (crc8 << 1);
			}
		}
		///  Crc8_Table_Test[i] = crc8;
	}
}

uint8_t Crc8_Calculate_Table(uint8_t *data, uint8_t len)
{
  uint8_t crc8 = 0x00;
 	uint8_t i;
  for (i = 0; i < len; i++)
	{
		crc8 = Crc8_Table[crc8 ^ *data++];
  }
  return crc8;
}

uint8_t Crc8_Calculate(uint8_t *data,uint8_t len)
{
	uint8_t crc8=0x00;
	uint8_t i;
	 while(len--){
        crc8 ^= *data++;                        /* 每次先与需要计算的数据异或,计算完指向下一数据 */  
        for (i = 8; i > 0; --i) {         /* 下面这段计算过程与计算一个字节crc一样 */  
            crc8 = ( crc8 & 0x80 )
              ? (crc8 << 1) ^ 0x07
              : (crc8 << 1);
        }
			}
	return (uint8_t)crc8;
}

uint16_t Combine_U8_To_U16(uint8_t High, uint8_t Low) {
    return (uint16_t)((High << 8) | Low);
}

uint8_t Get_U8_From_U16(uint16_t Data, uint8_t Is_high_byte) {
    if(Is_high_byte) {
        return (uint8_t)(Data >> 8);    // 返回高位字节
    } else {
        return (uint8_t)(Data & 0xFF);  // 返回低位字节
    }
}


uint8_t Assign_Nibbles(uint8_t High_Nibble, uint8_t Low_Nibble) {
    // 确保只使用低4位 (0x0F = 0b00001111)
    High_Nibble &= 0x0F;  // 保留低4位，清除其他位
    Low_Nibble &= 0x0F;   // 保留低4位，清除其他位
    
    // 组合高低半字节
    return (High_Nibble << 4) | Low_Nibble;
}


/***************************************************************
*  功能 : 数据帧接收处理，用户需根据实际进行编写
*  参数 : *data : 接收的一帧数据包
*  返回值 : 无
****************************************************************/
void UartDeal_PC(uint8_t *data)
{
	uint8_t Crc8;
	uint8_t Crc8_Cac;
	
	///  清未回复状态，在这里仅处理Receive,Report丢出去
	Sta.UartSt.Receive_None_Cnt_u16 = 0;
	
	if((data[0]==UARTDATAHEAD1) && (data[1]==UARTDATAHEAD2))
	{
		if(data[7] == UARTDATAEND2)
		{
			Crc8 = data[6];
			Crc8_Cac = Crc8_Calculate_Table(data,6);
			#ifdef CRC_ON
			if(Crc8 == Crc8_Cac)
			#endif
			{
				///  帧正确
				///  整体通讯正常
				Sta.UartSt.Receive_State =    STATE_RECEIVE_OK;
				
				Sta.UartSt.Report_State = data[2];
				Sta.UartSt.Report_Send_Step = data[3];
				Sta.UartSt.Report_Data_u16 = Combine_U8_To_U16(data[4], data[5]);
					
			}
			#ifdef CRC_ON
			else
			{
				///  数据帧错误
				Sta.UartSt.Receive_State = STATE_RECEIVE_ERR;
			}
			#endif
			
		}
		else
		{
			///  数据帧错误
			Sta.UartSt.Receive_State = STATE_RECEIVE_ERR;
		}
	}
	else
	{
		///  数据帧错误
		Sta.UartSt.Receive_State = STATE_RECEIVE_ERR;
	}

}
/***************************************************************
*  功能 	: 数据帧发送，用户需根据实际进行编写
*  参数 	: ID 		: 数据帧id，根据id来发送不同帧定义的数据帧
*						cmd		:	发送的数据帧的命令
*						*data : 发送的数据帧的数据域
*						len		:	发送的数据帧的数据域长度
*  返回值 : 无
****************************************************************/
void SendData_PC()
{
	uint8_t Len=0;
	uint8_t Sdata[COMMAXLEN_PC]={0};
	
	uint8_t Crc8_Cac;

	Sdata[0]=UARTDATAHEAD1;
	Sdata[1]=UARTDATAHEAD2;
	Sdata[2]=Sta.UartSt.Command_State;
	Sdata[3]=0;
	Sdata[4]=Get_U8_From_U16(Sta.UartSt.Command_Data_u16,1);
	Sdata[5]=Get_U8_From_U16(Sta.UartSt.Command_Data_u16,0);
	Crc8_Cac = Crc8_Calculate_Table(Sdata,6);
	Sdata[6]=Crc8_Cac;
	Sdata[7]=UARTDATAEND2;
	
	Len = 8;

	SendNbyte_PC(Sdata,Len);
	
}
/***************************************************************
*  功能 	: 数据帧发送，用户需根据实际进行编写  ///  发送给上位机？
*  参数 	: ID 		: 数据帧id，根据id来发送不同帧定义的数据帧
*						cmd		:	发送的数据帧的命令
*						*data : 发送的数据帧的数据域
*						len		:	发送的数据帧的数据域长度
*  返回值 : 无
****************************************************************/
void SendDataUpper_PC(uint8_t ID,uint8_t cmd,uint8_t* data,uint8_t len)
{
	uint8_t Len=0;
	uint8_t Sdata[COMMAXUPPERLEN_PC]={0};
	uint8_t i;
	uint16_t CRC16=0;

	
	SendNbyte_PC(Sdata,Len);
}
/***************************************************************
*  功能 	: CRC8校验，用户需根据实际进行编写
*  参数 	: *data : 需进行校验计算的首地址
*						len		:	需进行校验计算的长度
*  返回值 : CRC
****************************************************************/
uint8_t Crc8Calculate_PC(uint8_t *data,uint8_t len)
{
	uint16_t crc=0x0000;
	uint8_t i;
	for(i=0;i<len;i++)
	{
		crc+=data[i];
	}
	return (uint8_t)crc;
}
/***************************************************************
*  功能 	: CRC16校验，HC硬件版，需要硬件依赖，不可移植
*  参数 	: *data : 需进行校验计算的首地址
*						len		:	需进行校验计算的长度
*  返回值 : CRC
****************************************************************/
uint16_t Crc16Calculate_PC(uint8_t *data,uint8_t len)
{
		uint16_t    u16CrcResult = 0;
		u16CrcResult =  CRC16_Get8(data, len);  ///< 产生CRC16编码
	
    ///< 检验待校验数据与校验值是否匹配，如果匹配返回TRUE,否则返回FALSE
    ///enResult = CRC16_Check8(data, len, u16CrcResult);
		return u16CrcResult;
}
/***************************************************************
*  功能 	: CRC16校验检查，HC硬件版，需要硬件依赖，不可移植
*  参数 	: *data : 需进行校验计算的首地址
*						len		:	需进行校验计算的长度
*						u16CrcResult：CRC值
*  返回值 : 0/1
****************************************************************/
uint8_t Crc16Check_PC(uint8_t *data,uint8_t len,uint16_t u16CrcResult)
{
		volatile en_result_t enResult = Error;
		///  检验待校验数据与校验值是否匹配，如果匹配返回TRUE,否则返回FALSE
    enResult = CRC16_Check8(data, len, u16CrcResult);
		
		return enResult;
		
}
/***************************************************************
*  功能 	: CRC16校验，查表版
*  参数 	: *data : 需进行校验计算的首地址
*						len		:	需进行校验计算的长度
*  返回值 : CRC
****************************************************************/

/*
///  软件版未测试。。。
uint16_t Crc16Calculate_PC(uint8_t *data, uint8_t len) 
{
    uint16_t crc = 0xFFFF;  // 初始值通常设置为0xFFFF
		uint8_t i;
    for (i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i] << 8;  // 将数据字节左移8位，与CRC寄存器异或
        for (uint8_t j = 0; j < 8; j++) {  // 处理每一位
            if (crc & 0x8000)  // 如果最高位为1
                crc = (crc << 1) ^ 0x8005;  // 左移并通过生成多项式0x8005进行异或
            else
                crc <<= 1;  // 否则只左移
        }
    }
    return crc;
}
*/
/***************************************************************
*  功能 	: 数据接收进程，无需修改，用户需将其放入主函数运行
*  参数 	: 无
*  返回值 : 	无
****************************************************************/
void TaskUart_PC(void)
{
	uint8_t i;
	if(rdata_PC.ReadRow!=rdata_PC.WriteRow)
	{
		UartDeal_PC(rdata_PC.Data[rdata_PC.ReadRow]);
		for(i=0;i<COMMAXLEN_PC;i++)
		{
			rdata_PC.Data[rdata_PC.ReadRow][i]=0;
		}
		rdata_PC.ReadRow++;
		if(rdata_PC.ReadRow>=COMMAXROW_PC)
		{
			rdata_PC.ReadRow=0;
		}
	}
}
/***************************************************************
*  功能 	: 时间数据更新，无需修改，用户需将其放入定时器中断，定时1MS
*  参数 	: 无
*  返回值 : 	无
****************************************************************/
void ComTimeUpdate_PC(void)
{
	if(tdata_PC.sendCD>0)
	{
		tdata_PC.sendCD--;
	}
	else
	{
		if(tdata_PC.ReadRow!=tdata_PC.WriteRow&&tdata_PC.ReadLen==0)
		{
			#ifdef CON_PC
				CON_PC=1;
			#endif
			UARTTBUF_PC=tdata_PC.Data[tdata_PC.ReadRow][tdata_PC.ReadLen++];
		}
	}
	rdata_PC.OutTime++;
	if(rdata_PC.OutTime>=MAXOUTTIME_PC && rdata_PC.OutTime<MAXOUTTIME_PC+10)
	{
		rdata_PC.OutTime+=10;
		if(rdata_PC.WriteRow<COMMAXROW_PC-1)
		{
			rdata_PC.WriteRow++;
		}
		else
		{
			rdata_PC.WriteRow=0;
		}
		rdata_PC.WriteLen=0;
	}
	else if(rdata_PC.OutTime>=MAXOUTTIME_PC+10)
	{
		rdata_PC.OutTime=MAXOUTTIME_PC+10;
	}
}
/***************************************************************
*  功能 	: 将一帧数据放入发送缓存区，无需修改
*  参数 	: *data :	要发送的数据
*						len		:	要发送的数据的长度
*  返回值 : 	无
****************************************************************/
void SendNbyte_PC(uint8_t *data,uint8_t len)
{
	uint8_t i;
	for(i=0;i<len;i++)
	{
		tdata_PC.Data[tdata_PC.WriteRow][i]=*(data+i);
	}
	tdata_PC.Len[tdata_PC.WriteRow]=len;
	tdata_PC.WriteRow++;
	if(tdata_PC.WriteRow>=COMMAXROW_PC)
	{
		tdata_PC.WriteRow=0;
	}
}
/***************************************************************
*  功能 	: 发送发送缓存区一个字节，无需修改，需放入发送中断
*  参数 	: 无
*  返回值 : 	无
****************************************************************/
void TaskUartTx_PC(void)
{
	#ifdef CON_PC
		CON_PC=0;
	#endif
	if(tdata_PC.ReadRow!=tdata_PC.WriteRow)
	{
		if(tdata_PC.sendCD==0)
		{
			if(tdata_PC.ReadLen<tdata_PC.Len[tdata_PC.ReadRow])
			{
				#ifdef CON_PC
					CON_PC=1;
				#endif
				UARTTBUF_PC=tdata_PC.Data[tdata_PC.ReadRow][tdata_PC.ReadLen++];
			}
			else
			{
				tdata_PC.ReadRow++;
				tdata_PC.ReadLen=0;
				tdata_PC.sendCD=TDATACD_PC;
				if(tdata_PC.ReadRow>=COMMAXROW_PC)
				{
					tdata_PC.ReadRow=0;
				}
			}
		}
	}
}
/***************************************************************
*  功能 	: 接收一个字节，无需修改，需放入接收中断
*  参数 	: 无
*  返回值 : 	无
****************************************************************/
void TaskUartRx_PC(void)
{
	rdata_PC.OutTime=0;
	rdata_PC.Data[rdata_PC.WriteRow][rdata_PC.WriteLen]=UARTRBUF_PC;
	rdata_PC.WriteLen++;
	if(rdata_PC.WriteLen>=COMMAXLEN_PC)
	{
		rdata_PC.WriteLen=0;
	}
}
