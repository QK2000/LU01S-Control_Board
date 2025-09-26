#ifndef APP_H
#define APP_H

#include "math.h"
#include "bsp.h"
#include "_task.h"
#include "app_adc.h"
#include "app_uart.h"
#include "app_74hc595.h"
#include "app_digitaldisplay.h"
#include "app_onebutton.h"


#define TESKKEYSCANUPDATATIME 1  ///  按键扫描任务时间

#define KEYDELAYTIME 5  ///  消抖时间，乘以上面扫描任务时间等于实际时间。。。且限制为1000

#define LEDON 0
#define LEDOFF 1
#define BUZZON 1
#define BUZZOFF 0

///////////////////////////////////////////

///  注意，这里均已12位ADC为基准计算。。。

#define KEY1_VAL 144
#define KEY2_VAL 954
#define KEY3_VAL 2050
#define KEY4_VAL 2760
#define KEY5_VAL 3516


////////////////////////////////////////////////////////////////////////////////////////////////

#define REPORT_DATA_FRAME_ERR_STATE_REMAN_TIME_S 13

#define RECEIVE_NONE_STOP_TIME_S 10

#define RECEIVE_ERR_STOP_TIME_S 12

#define SEND_INTERVAL_TIME_MS 500

#define UART_TASK_TIME_BASE_MS 100
#define REPORT_DATA_FRAME_ERR_STATE_REMAN_TIME_CNT    (uint16_t)(REPORT_DATA_FRAME_ERR_STATE_REMAN_TIME_S*1000/UART_TASK_TIME_BASE_MS)
#define RECEIVE_NONE_STOP_TIME_CNT                    (uint16_t)(RECEIVE_NONE_STOP_TIME_S*1000/UART_TASK_TIME_BASE_MS)
#define RECEIVE_ERR_STOP_TIME_CNT                     (uint16_t)(RECEIVE_ERR_STOP_TIME_S*1000/UART_TASK_TIME_BASE_MS)
#define SEND_INTERVAL_TIME_CNT                        (uint16_t)(SEND_INTERVAL_TIME_MS/UART_TASK_TIME_BASE_MS)


typedef enum
{
	STATE_COMMAND_DATA_ON                = 0x01,
	STATE_COMMAND_DATA_OFF               = 0x00
}eCommandState;

	
///  这里就成了：我已经完整接收到一帧的判断
typedef enum
{
	STATE_REPORT_DATA_ON                 = 0x01,
	STATE_REPORT_DATA_OFF                = 0x00,	
	STATE_REPORT_DATA_ERR                = 0x0F,  ///  运行错误
	STATE_REPORT_DATA_FRAME_ERR_OFF      = 0xE0,  ///  上报接收帧错误，关掉了
	STATE_REPORT_DATA_FRAME_ERR_ON       = 0xE1,  ///  上报接收帧错误，并仍在开
	STATE_REPORT_DATA_FRAME_ERR_AND_ERR  = 0xEF  ///  上报接收帧错误，且运行错误。。。
}eReportState;


///  还需要：我自己接收错误的判断
typedef enum
{
	STATE_RECEIVE_OK                      = 0x01,
	STATE_RECEIVE_NONE                    = 0x00,
	STATE_RECEIVE_ERR                     = 0x02
}eReceiveState;

///  整个，不管是上报帧错，接收帧错，还是没回，都直接进这里
typedef enum
{
	STATE_UART_COMMU_OK                   =       0x01,
	STATE_UART_COMMU_ERR                  =       0x00
}eUartCommuState;

////////////////////////////////////////////////////////////////////////////////////////

#define COMMAND_POINT_GEAR_NUM      (18)   ///  挡位计算数，因为有0档哦。。。目前0挡=关，所以挡位不变了。。。？



#define COMMAND_POINT_ON  100
#define COMMAND_POINT_OFF 80

#define COMMAND_POINT_GEAR_START 700
#define COMMAND_POINT_GEAR_END   4090

///  注意这里是有0挡位的，0就是关。。。1档对应map[0]，以此类推


#define COMMAND_GEAR_SCALE_FACTOR    100   // 百分比缩放因子  ///  为了整数计算
#define COMMAND_GEAR_OFFSET_PERCENT  48    // 表示%  ///  ///  每确定一个挡位的上下的偏差值的比例，由每个挡位的上偏和下偏组成，所以最高0.5，两档之间为空闲/消抖值？

#define COMMAND_GEAR(n)  (n)

#define COMMAND_GEAR_CAC(n)  (n-1)  ///  怎么说呢，现在0是关，所以当需要代Gear计算时，需要-1哦。。。

#define COMMAND_POINT_GEAR_CAC          (COMMAND_POINT_GEAR_NUM-1)  ///  此参数用于计算挡位基础值及偏移量数据

///  基础值计算
#define COMMAND_POINT_GEAR_VALUE_CAC(n)  ((uint16_t)(((uint32_t)(COMMAND_POINT_GEAR_END - COMMAND_POINT_GEAR_START) * (n)) / COMMAND_POINT_GEAR_CAC) + COMMAND_POINT_GEAR_START)

///  偏移量计算
#define COMMAND_POINT_GEAR_OFFSET_CAC  ((uint16_t)(((uint32_t)(COMMAND_POINT_GEAR_END - COMMAND_POINT_GEAR_START) / COMMAND_POINT_GEAR_CAC * COMMAND_GEAR_OFFSET_PERCENT) / COMMAND_GEAR_SCALE_FACTOR))


///  最大/最小值计算
///  #define COMMAND_POINT_GEAR_VALUE_MAX_CAC(n) (COMMAND_GEAR_VALUE_CAC(n) + COMMAND_GEAR_OFFSET_CAC)
///  #define COMMAND_POINT_GEAR_VALUE_MIN_CAC(n) (COMMAND_GEAR_VALUE_CAC(n) - COMMAND_GEAR_OFFSET_CAC)
///  然后这里还是扔到结构体里计算了。。。




///  当滑阻有变化时，的持续显示计数
#define RES_CHANGE_DIS_TIME_MS    2500
#define RES_TASK_TIME_BASE_MS     4
#define RES_CHANGE_DIS_TIME_CNT  (uint16_t )(RES_CHANGE_DIS_TIME_MS/RES_TASK_TIME_BASE_MS)  ///  最高6.5s

////////////////////////

  #define SEND_GEAR_VAL  ///  是否发送gear的值，否则发送线性ADC值

////////////////////////////////////////////////////////////////////////////////////////////////////


#define DISPLAY_LED_NUM (4)


//////////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum
{
	RUN_AND_STOP = 0,
	CTRL_UP = 1,
	CTRL_DOWN = 2,
	CTRL_SWITCH = 3,
	CTRL_SWITCH2 = 4,
	BUTTON_NUM
}eButtonName;

typedef enum
{
	DIS_RUN_OFF = 0,
	DIS_RUN_SPEED = 1,  ///  默认这个，就是全自动全反馈
	DIS_RUN_ERR = 2,
	DIS_RUN_GEAR = 3,
	DIS_RUN_STATE_NUM
}eDisplayState;

typedef enum
{
	IN_SYS_OFF = 0,
	IN_SYS_ON = 1
}eSysState;

typedef struct
{
    uint16_t Gear_Val_Min;
		uint16_t Gear_Val;
    uint16_t Gear_Val_Max;
}SGearVal;

typedef struct 
{
	uint16_t Res_In_Val;
	uint16_t Key_In_Val;
	uint16_t Other_IN_Val;
	
	uint16_t Input_Command_Val;
	eCommandState Input_Command_State;
	
	eSysState Input_Command_Sys_State;  ///  给开关机开关显示用。。。
	eSysState Input_Command_Sys_Last_State;  ///  给开关机开关显示用。。。
	
	eDisplayState Input_Command_Display_State; ///  用于显示啥。。。
	
	///  当滑阻有变化时，的持续显示计数
	uint16_t Input_Change_Dis_Cnt;
	uint8_t Input_Change_Dis_Flag;
	///  用来看要显示啥？
	uint16_t Input_Compare_Now_Val;
	uint16_t Input_Compare_Last_Val;
	uint8_t Input_Compare_Now_Gear;
	uint8_t Input_Compare_Last_Gear;
	
	///  每个挡位的实际数据
	SGearVal Gear_Map[COMMAND_POINT_GEAR_NUM];
	
}SExternalInput;

/////////////////////////////////////////////////////////////////


typedef struct 
{
	eReportState Report_State;  ///  这里是，完整接收到一帧的下位机的状态
	eCommandState Command_State;  ///  对于这里，我是才Command，我需要处理Report
	
	uint8_t Report_Send_Step;
	
	eReceiveState Receive_State;  ///  这里是，我自身数据接收的状态
	
	eUartCommuState Uart_Commu_State;  ///  这里是整个通信，有问题就进
	
	uint16_t Command_Data_u16;
	uint16_t Report_Data_u16;
	
//	uint8_t Report_Send_Flag;
//	uint8_t Report_Send_Step;
//	
//	uint8_t Send_Data[8];
//	uint8_t Receive_Data[8];
//	
//	uint8_t Send_Data_Crc8;
//	uint8_t Receive_Data_Crc8;
	
	uint16_t Report_Data_Frame_Err_Cnt_u16;  ///  时基100ms，最大6553600ms=
	uint16_t Receive_None_Cnt_u16;  ///  时基100ms，最大6553600ms
	uint16_t Receive_Err_Cnt_u16;  ///  时基100ms，最大6553600ms
	uint16_t Send_Interval_Cnt_u16;  ///  时基100ms，最大6553600ms
	
}SUart485Stru;

/////////////////////////////////////////////////////////////////////////////

typedef struct 
{
	uint8_t Led_Status[DISPLAY_LED_NUM];
	uint8_t Led_Status_All;
}SLedStatus;


///  串口数据结构体
typedef struct 
{
}STData;
typedef struct
{
}SRData;


///  APP
typedef struct
{

	SDigDisplay DigDis;
	SLedStatus LedDis;
	
	SExternalInput ExternalIn;
	SUart485Stru UartSt;
	
	SOneButton Button[BUTTON_NUM];

}SAppSta;

extern SAppSta Sta;

void APP_Init(void);

void App_Reset_ExternalIn_All_Val(SExternalInput *Input);
void App_Reset_Led_All_Val(SLedStatus *Led);
void App_Reset_UartSt_All_Val(SUart485Stru *UartSt);


void Display_Gear_Ticking_Updata(void);
void Input_Res_Gear_Updata(SExternalInput *In);
void Input_Key_Gear_Updata(SExternalInput *In);

void Display_Led_Bit2_Set_State(SLedStatus *Led,uint8_t State);
void System_Set_State(SExternalInput *In);

uint8_t Display_Led_Refresh_Status_All(SLedStatus *Led);

//////////////////////////////////////////////////////////////////

void Input_Gear_Up(SExternalInput *In);
void Input_Gear_Down(SExternalInput *In);
void Input_Button_Sys_On(SExternalInput *In);
void Input_Button_Sys_Off(SExternalInput *In);
void Input_Button_Sys_On_Off(SExternalInput *In);
void Input_Button_Display_Switch(SExternalInput *In);

void Input_Button_Callback_Gear_Up(void);
void Input_Button_Callback_Gear_Down(void);
void Input_Button_Callback_Sys_On_Off(void);
void Input_Button_Callback_Sys_On(void);
void Input_Button_Callback_Sys_Off(void);
void Input_Button_Callback_Display_Switch(void);


//////////////////////////////////////////////////////////////////

void Dig_Display_Refresh_Task(void);

void Dig_Led_HC595_Display_Refresh_Task(void);

void Button_Scan_Analyze_Task(void);

void Dig_Led_Display_Complex_Updata_Task(void);
void Dig_Led_Display_Updata_Task(void);

void Uart_485_Task(void);

//////////////////////////////////////////////////////////////////

#endif

