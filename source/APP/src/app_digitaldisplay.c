#include "app_digitaldisplay.h"


void Dig_Set_Seg_Code_Table(SDigDisplay *Display)
{
	///  这个初始化可以理解为：每次调用这张表，都去这个函数中定义的表地址找
	const static uint8_t Seg_Code_Table_[25]=
	{
		0x3F,  //"0"
    0x06,  //"1"
    0x5B,  //"2"
    0x4F,  //"3"
    0x66,  //"4"
    0x6D,  //"5"
    0x7D,  //"6"
    0x07,  //"7"
    0x7F,  //"8"
    0x6F,  //"9"
    0x77,  //"A"10
    0x7C,  //"B"11
    0x39,  //"C"12
    0x5E,  //"D"13
    0x79,  //"E"14
    0x71,  //"F"15
    0x76,  //"H"16
    0x38,  //"L"17
    0x37,  //"n"18
    0x3E,  //"u"19
    0x73,  //"P"20
    0x5C,  //"o"21
    0x40,  //"-"22
		0x80,  //".-DP"23
    0x00  //熄灭24
	};
	
	Display ->Seg_Code_Table = Seg_Code_Table_;

}

uint8_t Bit_Operation_U8(uint8_t Data, uint8_t Bit, uint8_t Set)
{
	if (Bit > 7) return Data; // 确保bit在0-7范围内
	
    if (Set) 
		{
        // 置1操作：使用按位或设置指定位
        return Data | (1 << Bit);
    } else {
        // 清零操作：使用按位与清除指定位
        return Data & ~(1 << Bit);
    }
}

void Dig_Set_Segments(uint8_t Seg_Code)
{
	DIG_A_SET(Seg_Code&0x01);
	DIG_B_SET(Seg_Code&0x02);
	DIG_C_SET(Seg_Code&0x04);
	DIG_D_SET(Seg_Code&0x08);
	DIG_E_SET(Seg_Code&0x10);
	DIG_F_SET(Seg_Code&0x20);
	DIG_G_SET(Seg_Code&0x40);
	DIG_DP_SET(Seg_Code&0x80);
}

uint8_t Dig_Set_Segments_Add_Point(uint8_t Seg_Code)
{
	///  给数据加个点。。。
	uint8_t Seg_Code_Add_Point=0;
	
	Seg_Code_Add_Point = Bit_Operation_U8(Seg_Code,7,1);
	
	return Seg_Code_Add_Point;
}

uint8_t Dig_Get_Symbol_Code(SDigDisplay *Display, EDigitSymbol Symbol)
{
	if(Symbol >= 0 && Symbol <= DIG_OFF) {
        return Display->Seg_Code_Table[(uint8_t)(Symbol)];
    }
    return Display->Seg_Code_Table[DIG_OFF];  ///  越界返回熄灭
}



void Dig_Display_Refresh(SDigDisplay *Display)
{
	static uint8_t Now_Digit = 0;
	
	uint8_t Seg_Code =0;
	
	DIG_BIT1_SET(1);
	DIG_BIT2_SET(1);
	DIG_BIT3_SET(1);
	
	Seg_Code = Display->Display_Buff_Bit[Now_Digit];
	
	Dig_Set_Segments(Seg_Code);
	
	switch(Now_Digit)
	{
		case 0:
			DIG_BIT1_SET(0);
		break;
		
		case 1:
			DIG_BIT2_SET(0);
		break;
		
		case 2:
			DIG_BIT3_SET(0);
		break;
	}
	
	Now_Digit  = ((Now_Digit+1)%3);
}


void Dig_Display_HC595_Set_Other_4highbit(SDigDisplay *Display , uint8_t Value)
{
	Display->Display_Buff_HC595_Last_2x4bit[0] = (Value&0x0F) << 4;
}

void Dig_Display_HC595_Refresh(SDigDisplay *Display)
{
	static uint8_t Now_Digit = 0;
	uint8_t Seg_Code =0;
	
	Display->Display_Buff_HC595[0] = Display->Display_Buff_Bit[Display->Display_Buff_HC595_Last_2x4bit[1]];
	Display->Display_Buff_HC595[1] = Display->Display_Buff_HC595_Last_2x4bit[0] | (0x01 << Display->Display_Buff_HC595_Last_2x4bit[1]);

	
	/// 移动到下一位
  Display->Display_Buff_HC595_Last_2x4bit[1] = (Display->Display_Buff_HC595_Last_2x4bit[1] + 1) % 4;
	Now_Digit  = ((Now_Digit+1)%4);
}

///////////////////////////////////////////////////////////////////////////
void Dig_Display_Reset_All_Val(SDigDisplay *Display)
{
	
	for(int n=0; n<DIG_DISPLAY_BIT; n++)
	{
		Display->Display_Buff_Bit[n] = 0;
		Display->Display_Num_Bit[n] = 0;
	}
	for(int n=0; n<USE_HC595_DISPLAY_DATA_BIT; n++)
	{
		Display->Display_Buff_HC595[n] = 0;
		Display->Display_Buff_HC595_Last_2x4bit[n] = 0;
	}
}
///////////////////////////////////////////////////////////////////////////

void Dig_Display_Set_HELO_Bit4(SDigDisplay *Display)
{
		Display->Display_Num_Bit[0] = DIG_H;
		Display->Display_Num_Bit[1] = DIG_E;
		Display->Display_Num_Bit[2] = DIG_L;
		Display->Display_Num_Bit[3] = DIG_0;  ///  数字0。。。
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
	Display->Display_Buff_Bit[3] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[3]);
}

void Dig_Display_Set_Off_None_Bit4(SDigDisplay *Display)
{
		Display->Display_Num_Bit[0] = DIG_OFF;
		Display->Display_Num_Bit[1] = DIG_OFF;
		Display->Display_Num_Bit[2] = DIG_OFF;
		Display->Display_Num_Bit[3] = DIG_DP;
	
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
	Display->Display_Buff_Bit[3] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[3]);
}

void Dig_Display_Set_Flow_HELLO_Bit4(SDigDisplay *Display)
{
	static uint8_t Flow_Val = 0;

	static const uint8_t HELLO_CHARS[] = {DIG_H, DIG_E, DIG_L, DIG_L, DIG_0};
	
	
	for(int i = 0; i < 4; i++) {
    Display->Display_Num_Bit[i] = DIG_OFF;
	}
	
	if(Flow_Val < 5 + 4)
	{  ///  +4是为了让所有字符都能完全移出显示
		 ///  计算当前应该显示哪些字符
			for(int i = 0; i < 4; i++)
		{
				int char_index = Flow_Val - (3 - i);
				if(char_index >= 0 && char_index < 5)
				{
						Display->Display_Num_Bit[i] = HELLO_CHARS[char_index];
				}
				else
				{
						Display->Display_Num_Bit[i] = DIG_OFF;
				}
		}
			
			Flow_Val++;
	}
	else
	{
			Flow_Val = 0;
	}
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
	Display->Display_Buff_Bit[3] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[3]);
}

void Dig_Display_Num_Set_Bit4_U16(SDigDisplay *Display,uint16_t Num)
{
	if(Num>9999)
	{
		///  显示EEE		
		Display->Display_Num_Bit[0] = DIG_E;
		Display->Display_Num_Bit[1] = DIG_E;
		Display->Display_Num_Bit[2] = DIG_E;
		Display->Display_Num_Bit[3] = DIG_E;
	}
	else
	{
		Display->Display_Num_Bit[0] = (EDigitSymbol)((Num/1000)%10);
		Display->Display_Num_Bit[1] = (EDigitSymbol)((Num/100 )%10);
		Display->Display_Num_Bit[2] = (EDigitSymbol)((Num/10  )%10);
		Display->Display_Num_Bit[3] = (EDigitSymbol)((Num     )%10);
	}
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
	Display->Display_Buff_Bit[3] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[3]);
}

void Dig_Display_Err_Num_Set_Bit4_U16(SDigDisplay *Display,uint16_t Err_Num)
{
		///  这个函数用来显示有错误的状况，进到这里就说明有错误了，所以我不需要再判断有什么问题，嗯
	///  这里的问题是，错误码有16位。。。这样，把这16位转换为0-16。。。麻
	///  第一位加.
	
	uint8_t UG_u8FaultState = 0;
	uint8_t i = 0;
	
	for(i=0;i<16;i++)//判断报错标志在第几位
	{
		if((((Err_Num) >> i) & 0x1 ) == TRUE)
		{
			UG_u8FaultState = i + 1;break;
		}
	}
	
	Display->Display_Num_Bit[0] = DIG_F;
	Display->Display_Num_Bit[1] = DIG_MINUS;
	Display->Display_Num_Bit[2] = (EDigitSymbol)((UG_u8FaultState/10 )%10);
	Display->Display_Num_Bit[3] = (EDigitSymbol)((UG_u8FaultState    )%10);
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[0] = Dig_Set_Segments_Add_Point(Display->Display_Buff_Bit[0]);  ///  加个点

	
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
	Display->Display_Buff_Bit[3] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[3]);
}
void Dig_Display_Err_Code_Set_Bit4_U16(SDigDisplay *Display,EDigitSymbol Symbol_Err_Code1,EDigitSymbol Symbol_Err_Code2)
{
		///  第一位加.
	
	Display->Display_Num_Bit[0] = DIG_F;
	Display->Display_Num_Bit[1] = DIG_MINUS;
	Display->Display_Num_Bit[2] = Symbol_Err_Code1;
	Display->Display_Num_Bit[3] = Symbol_Err_Code2;
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[0] = Dig_Set_Segments_Add_Point(Display->Display_Buff_Bit[0]);  ///  加个点

	
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
	Display->Display_Buff_Bit[3] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[3]);
}

void Dig_Display_Code_Set_Bit4_U16(SDigDisplay *Display,EDigitSymbol Symbol_Err_Code1,EDigitSymbol Symbol_Err_Code2,EDigitSymbol Symbol_Err_Code3, EDigitSymbol Symbol_Err_Code4)
{
		///  第一位加.
	
	Display->Display_Num_Bit[0] = Symbol_Err_Code1;
	Display->Display_Num_Bit[1] = Symbol_Err_Code2;
	Display->Display_Num_Bit[2] = Symbol_Err_Code3;
	Display->Display_Num_Bit[3] = Symbol_Err_Code4;
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
	Display->Display_Buff_Bit[3] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[3]);
}

void Dig_Display_Gear_Code_Set_Bit4_U16(SDigDisplay *Display,uint16_t Gear_Num)
{
		///  第一位加.
	
	Display->Display_Num_Bit[0] = DIG_P;
	Display->Display_Num_Bit[1] = DIG_MINUS;
	Display->Display_Num_Bit[2] = (EDigitSymbol)((Gear_Num/10 )%10);
	Display->Display_Num_Bit[3] = (EDigitSymbol)((Gear_Num    )%10);
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[0] = Dig_Set_Segments_Add_Point(Display->Display_Buff_Bit[0]);  ///  加个点

	
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
	Display->Display_Buff_Bit[3] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[3]);
}

///////////////////////////////////////////////////////////////////////////


void Dig_Display_Num_Set_Bit3_U16(SDigDisplay *Display,uint16_t Num)
{
	if(Num>9999)
	{
		///  显示EEE		
		Display->Display_Num_Bit[0] = DIG_E;
		Display->Display_Num_Bit[1] = DIG_E;
		Display->Display_Num_Bit[2] = DIG_E;
		Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
		Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
		Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
	}
	else if((Num>999)&&(Num<=9999))
	{
		Display->Display_Num_Bit[0] = (EDigitSymbol)((Num/1000)%10);
		Display->Display_Num_Bit[1] = (EDigitSymbol)((Num/100 )%10);
		Display->Display_Num_Bit[2] = (EDigitSymbol)((Num/10  )%10);
		
		Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
		Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
		Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
		///  省略后一位，后面加个点。。。
		Display->Display_Buff_Bit[2] = Dig_Set_Segments_Add_Point(Display->Display_Buff_Bit[2]);  ///  加个点
	}
	else if(Num<=999)
	{
		Display->Display_Num_Bit[0] = (EDigitSymbol)((Num/100)%10);
		Display->Display_Num_Bit[1] = (EDigitSymbol)((Num/10 )%10);
		Display->Display_Num_Bit[2] = (EDigitSymbol)((Num    )%10);
		
		Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
		Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
		Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
	}
}


void Dig_Display_Err_Num_Set_Bit3_U16(SDigDisplay *Display,uint16_t Err_Num)
{
	///  这个函数用来显示有错误的状况，进到这里就说明有错误了，所以我不需要再判断有什么问题，嗯
	///  这里的问题是，错误码有16位。。。这样，把这16位转换为0-16。。。麻
	///  第一位加.
	
	uint8_t UG_u8FaultState = 0;
	uint8_t i = 0;
	
	for(i=0;i<16;i++)//判断报错标志在第几位
	{
		if((((Err_Num) >> i) & 0x1 ) == TRUE)
		{
			UG_u8FaultState = i + 1;break;
		}
	}
	
	Display->Display_Num_Bit[0] = DIG_F;
	Display->Display_Num_Bit[1] = (EDigitSymbol)((UG_u8FaultState/10 )%10);
	Display->Display_Num_Bit[2] = (EDigitSymbol)((UG_u8FaultState    )%10);
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[0] = Dig_Set_Segments_Add_Point(Display->Display_Buff_Bit[0]);  ///  加个点

	
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
}

///  还缺一个
void Dig_Display_Err_Code_Set_Bit3_U16(SDigDisplay *Display,EDigitSymbol Symbol_Err_Code1,EDigitSymbol Symbol_Err_Code2)
{
	///  第一位加.
	
	Display->Display_Num_Bit[0] = DIG_F;
	Display->Display_Num_Bit[1] = Symbol_Err_Code1;
	Display->Display_Num_Bit[2] = Symbol_Err_Code2;
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[0] = Dig_Set_Segments_Add_Point(Display->Display_Buff_Bit[0]);  ///  加个点

	
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
}

///  还缺一个，用来显示OFF？
void Dig_Display_Code_Set_Bit3_U16(SDigDisplay *Display,EDigitSymbol Symbol_Err_Code1,EDigitSymbol Symbol_Err_Code2,EDigitSymbol Symbol_Err_Code3)
{
	///  第一位加.
	
	Display->Display_Num_Bit[0] = Symbol_Err_Code1;
	Display->Display_Num_Bit[1] = Symbol_Err_Code2;
	Display->Display_Num_Bit[2] = Symbol_Err_Code3;
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
}

///  还缺一个
void Dig_Display_Gear_Code_Set_Bit3_U16(SDigDisplay *Display,uint16_t Gear_Num)
{
	///  第一位加.
	
	Display->Display_Num_Bit[0] = DIG_P;
	Display->Display_Num_Bit[1] = (EDigitSymbol)((Gear_Num/10 )%10);
	Display->Display_Num_Bit[2] = (EDigitSymbol)((Gear_Num    )%10);
	
	Display->Display_Buff_Bit[0] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[0]);
	Display->Display_Buff_Bit[0] = Dig_Set_Segments_Add_Point(Display->Display_Buff_Bit[0]);  ///  加个点

	
	Display->Display_Buff_Bit[1] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[1]);
	Display->Display_Buff_Bit[2] = Dig_Get_Symbol_Code(Display,Display->Display_Num_Bit[2]);
}



