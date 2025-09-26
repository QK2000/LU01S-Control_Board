#ifndef APP_ONEBUTTON_H
#define APP_ONEBUTTON_H

///  #include "app.h"
#include "bsp.h"



//----------------编码器参数微调宏定义----------------//
#define BUTTON_SCAN_PERIOD_MS          (2)                            	 //扫描周期  ///  这里可以理解为1ms计时基准

///  注意要除以时基，设可除尽数
#define BUTTON_COUNT_DESHAKING_TIME_MS          (30)       //按键消抖时间

#define BUTTON_COUNT_DUALCLICK_TIME_MS          (150)       //双击按键判断时间
#define BUTTON_COUNT_LONGCLICK_TIME_MS        	 (1500)       //长按按键判断时间
#define BUTTON_COUNT_LONGCLICK_STAGE1_TIME_MS   (1950)
#define BUTTON_COUNT_LONGCLICK_STAGE2_TIME_MS   (3950)
#define BUTTON_COUNT_LONGCLICK_CONTINUE_DELAY_TIME_MS  (100)  ///  在长按激活后，每间隔此时间，连续运行某函数

#define BUTTON_COUNT_DESHAKING_CNT           (BUTTON_COUNT_DESHAKING_TIME_MS/BUTTON_SCAN_PERIOD_MS)       //按键消抖

#define BUTTON_COUNT_DUALCLICK_CNT           (BUTTON_COUNT_DUALCLICK_TIME_MS/BUTTON_SCAN_PERIOD_MS)       //双击按键判断
#define BUTTON_COUNT_LONGCLICK_CNT         	 (BUTTON_COUNT_LONGCLICK_TIME_MS/BUTTON_SCAN_PERIOD_MS)       //长按按键判断
#define BUTTON_COUNT_LONGCLICK_STAGE1_CNT    (BUTTON_COUNT_LONGCLICK_STAGE1_TIME_MS/BUTTON_SCAN_PERIOD_MS)
#define BUTTON_COUNT_LONGCLICK_STAGE2_CNT    (BUTTON_COUNT_LONGCLICK_STAGE2_TIME_MS/BUTTON_SCAN_PERIOD_MS)
#define BUTTON_COUNT_LONGCLICK_CONTINUE_DELAY_TIME_CNT    (BUTTON_COUNT_LONGCLICK_CONTINUE_DELAY_TIME_MS/BUTTON_SCAN_PERIOD_MS)


//----------------局部文件内变量列表----------------//

typedef void (*ButtonEventCallback)(void);  ///  按键事件回调


typedef struct 
{

	uint16_t Button_Action_Count;  ///  按键动作计数器
	
	uint16_t Button_Double_Click_Count;  ///  按键双击动作计数器
	
	uint8_t Button_Short_Click_Flag;  ///  按键短按动作标志
	uint8_t Button_Long_Click_Flag;  ///  按键长按动作标志
	uint8_t Button_Double_Click_Flag;  ///  按键双击动作标志
	
	
	uint8_t Button_Long_Click_Begin_Process_Flag;  ///  长按开始处理了的标志位
	uint8_t Button_Long_Click_3S_Process_Flag;  ///  长按开始处理了的标志位
	uint8_t Button_Long_Click_5S_Process_Flag;  ///  长按开始处理了的标志位
	
	uint16_t Button_Long_Click_Cnt;  ///  记录一下长按时长
	
	uint8_t Button_ID;
	
	
	en_gpio_port_t Button_Use_GPIO_Port;
	en_gpio_pin_t Button_Use_GPIO_Pin;
	
	
	ButtonEventCallback Short_Click_Callback;
  ButtonEventCallback Double_Click_Callback;
	
	ButtonEventCallback Long_Click_Begin_Callback;
	ButtonEventCallback Long_Click_Continue_Callback;
  ButtonEventCallback Long_Click_3S_Callback;
	ButtonEventCallback Long_Click_5S_Callback;
	ButtonEventCallback Long_Click_End_Callback;
	
	
	
	
}SOneButton;







uint8_t Button_Scan(SOneButton *Button);
uint8_t Button_Analyze(SOneButton *Button);

///  注册/注销单击回调函数
void Button_Register_Short_Click_Callback(SOneButton *Button, ButtonEventCallback callback);
void Button_Unregister_Short_Click_Callback(SOneButton *Button);

///  注册/注销双击回调函数
void Button_Register_Double_Click_Callback(SOneButton *Button, ButtonEventCallback callback);
void Button_Unregister_Double_Click_Callback(SOneButton *Button);

///  注册/注销长按回调函数
void Button_Register_Long_Click_Begin_Callback(SOneButton *Button, ButtonEventCallback callback);
void Button_Unregister_Long_Click_Begin_Callback(SOneButton *Button);

///  注册/注销长按回调函数
void Button_Register_Long_Click_Continue_Callback(SOneButton *Button, ButtonEventCallback callback);
void Button_Unregister_Long_Click_Continue_Callback(SOneButton *Button);

///  注册/注销长按回调函数
void Button_Register_Long_Click_3S_Callback(SOneButton *Button, ButtonEventCallback callback);
void Button_Unregister_Long_Click_3S_Callback(SOneButton *Button);

///  注册/注销长按回调函数
void Button_Register_Long_Click_5S_Callback(SOneButton *Button, ButtonEventCallback callback);
void Button_Unregister_Long_Click_5S_Callback(SOneButton *Button);

///  注册/注销长按回调函数
void Button_Register_Long_Click_End_Callback(SOneButton *Button, ButtonEventCallback callback);
void Button_Unregister_Long_Click_End_Callback(SOneButton *Button);

void Button_Set_Button_GPIO(SOneButton *Button , en_gpio_port_t Port,en_gpio_pin_t Pin);

void Button_Reset_All_Val(SOneButton *Button);

//----------------函数快速调用（复制粘贴）列表----------------//
//



#endif


