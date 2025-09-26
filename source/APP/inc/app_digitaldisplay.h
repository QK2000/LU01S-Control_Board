#ifndef APP_DIGITALDISPLAY_H
#define APP_DIGITALDISPLAY_H

#include "bsp.h"
///  #include "app_74hc595.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define USE_HC595_DISPLAY  ///  使用HC595显示。。。
#define USE_HC595_DISPLAY_DATA_BIT  (2)

#define DIG_DISPLAY_BIT  (4)

////////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum {
    DIG_0 = 0, DIG_1, DIG_2, DIG_3, DIG_4,
    DIG_5, DIG_6, DIG_7, DIG_8, DIG_9,
    DIG_A, DIG_B, DIG_C, DIG_D, DIG_E,
    DIG_F, DIG_H, DIG_L, DIG_N, DIG_U,
    DIG_P, DIG_O, DIG_MINUS, DIG_DP, DIG_OFF
} EDigitSymbol;

typedef struct 
{
	const uint8_t *Seg_Code_Table;  ///  段码表
	
	EDigitSymbol Display_Num_Bit[DIG_DISPLAY_BIT];  ///  每一位的数字
	uint8_t Display_Buff_Bit[DIG_DISPLAY_BIT];  ///  每一位对应的显示buff
	
	uint8_t Display_Buff_HC595[USE_HC595_DISPLAY_DATA_BIT];  ///  给HC595用的缓存。。。
	uint8_t Display_Buff_HC595_Last_2x4bit[USE_HC595_DISPLAY_DATA_BIT];  ///  给后四位的bit缓存。。。
	
}SDigDisplay;




uint8_t Bit_Operation_U8(uint8_t Data, uint8_t Bit, uint8_t Set);

void Dig_Set_Seg_Code_Table(SDigDisplay *Display);
void Dig_Set_Segments(uint8_t Seg_Code);
uint8_t Dig_Set_Segments_Add_Point(uint8_t Seg_Code);
uint8_t Dig_Get_Symbol_Code(SDigDisplay *Display, EDigitSymbol Symbol);

void Dig_Display_Refresh(SDigDisplay *Display);

void Dig_Display_HC595_Refresh(SDigDisplay *Display);

void Dig_Display_HC595_Set_Other_4highbit(SDigDisplay *Display , uint8_t Value);

//////////////////////////////////////////////////////////////////////
void Dig_Display_Reset_All_Val(SDigDisplay *Display);
/////////////////////////////////////////////////////////////////////

void Dig_Display_Set_HELO_Bit4(SDigDisplay *Display);
void Dig_Display_Set_Off_None_Bit4(SDigDisplay *Display);
void Dig_Display_Set_Flow_HELLO_Bit4(SDigDisplay *Display);
void Dig_Display_Num_Set_Bit4_U16(SDigDisplay *Display,uint16_t Num);

void Dig_Display_Err_Num_Set_Bit4_U16(SDigDisplay *Display,uint16_t Err_Num);
void Dig_Display_Err_Code_Set_Bit4_U16(SDigDisplay *Display,EDigitSymbol Symbol_Err_Code1,EDigitSymbol Symbol_Err_Code2);
void Dig_Display_Code_Set_Bit4_U16(SDigDisplay *Display,EDigitSymbol Symbol_Err_Code1,EDigitSymbol Symbol_Err_Code2,EDigitSymbol Symbol_Err_Code3, EDigitSymbol Symbol_Err_Code4);
void Dig_Display_Gear_Code_Set_Bit4_U16(SDigDisplay *Display,uint16_t Gear_Num);



///////////////////////////////////////////////////////////////////////
void Dig_Display_Num_Set_Bit3_U16(SDigDisplay *Display,uint16_t Num);
void Dig_Display_Err_Num_Set_Bit3_U16(SDigDisplay *Display,uint16_t Err_Num);
void Dig_Display_Err_Code_Set_Bit3_U16(SDigDisplay *Display,EDigitSymbol Symbol_Err_Code1,EDigitSymbol Symbol_Err_Code2);
void Dig_Display_Code_Set_Bit3_U16(SDigDisplay *Display,EDigitSymbol Symbol_Err_Code1,EDigitSymbol Symbol_Err_Code2,EDigitSymbol Symbol_Err_Code3);

void Dig_Display_Gear_Code_Set_Bit3_U16(SDigDisplay *Display,uint16_t Gear_Num);



#endif


