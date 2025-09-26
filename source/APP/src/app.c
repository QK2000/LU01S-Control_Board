#include "app.h"


SAppSta Sta;


void Callback_Test1(void)
{
	static uint16_t TEST_DATA;
	TEST_DATA++;
	Dig_Display_Num_Set_Bit4_U16(&Sta.DigDis,TEST_DATA);
}

void Callback_Test2(void)
{
	static uint8_t TEST_DATA;
	TEST_DATA+=2;
	Dig_Display_Num_Set_Bit4_U16(&Sta.DigDis,TEST_DATA);
}

void Callback_Test3(void)
{
	static uint8_t TEST_DATA;
	TEST_DATA++;
}

void Callback_Test4(void)
{
	static uint8_t TEST_DATA;
	TEST_DATA++;
}

void Callback_Test5(void)
{
	static uint8_t TEST_DATA;
	TEST_DATA++;
}



void APP_Init(void)
{
	App_Reset_ExternalIn_All_Val(&Sta.ExternalIn);
	App_Reset_Led_All_Val(&Sta.LedDis);
	
	App_Reset_UartSt_All_Val(&Sta.UartSt);
	
	Dig_Set_Seg_Code_Table(&Sta.DigDis);  ///  注意这里const，仅在此运行一次
	Dig_Display_Reset_All_Val(&Sta.DigDis);
	
	///  Dig_Display_Set_HELO_Bit4(&Sta.DigDis);
	
	Button_Reset_All_Val(&Sta.Button[RUN_AND_STOP]);
	Button_Reset_All_Val(&Sta.Button[CTRL_UP]);
	Button_Reset_All_Val(&Sta.Button[CTRL_DOWN]);
	Button_Reset_All_Val(&Sta.Button[CTRL_SWITCH]);
	Button_Reset_All_Val(&Sta.Button[CTRL_SWITCH2]);
	
	Button_Set_Button_GPIO(&Sta.Button[RUN_AND_STOP],  BUTTON_5_PORT,BUTTON_5_PIN);
	Button_Set_Button_GPIO(&Sta.Button[CTRL_UP],       BUTTON_1_PORT,BUTTON_1_PIN);
	Button_Set_Button_GPIO(&Sta.Button[CTRL_DOWN],     BUTTON_4_PORT,BUTTON_4_PIN);
	Button_Set_Button_GPIO(&Sta.Button[CTRL_SWITCH],   BUTTON_2_PORT,BUTTON_2_PIN);
	Button_Set_Button_GPIO(&Sta.Button[CTRL_SWITCH2],  BUTTON_3_PORT,BUTTON_3_PIN);
	
	Button_Register_Short_Click_Callback(&Sta.Button[CTRL_UP], Input_Button_Callback_Gear_Up);
	Button_Register_Short_Click_Callback(&Sta.Button[CTRL_DOWN], Input_Button_Callback_Gear_Down);
	Button_Register_Short_Click_Callback(&Sta.Button[CTRL_SWITCH], Input_Button_Callback_Display_Switch);
	Button_Register_Long_Click_3S_Callback(&Sta.Button[RUN_AND_STOP], Input_Button_Callback_Sys_On_Off);
	
	Button_Register_Long_Click_Continue_Callback(&Sta.Button[CTRL_UP], Input_Button_Callback_Gear_Up);
	Button_Register_Long_Click_Continue_Callback(&Sta.Button[CTRL_DOWN], Input_Button_Callback_Gear_Down);
}


void App_Reset_ExternalIn_All_Val(SExternalInput *Input)
{
	Input->Res_In_Val = 0;
	Input->Key_In_Val = 0;
	Input->Other_IN_Val = 0;
	
	Input->Input_Command_Val = 0;
	Input->Input_Command_State = STATE_COMMAND_DATA_OFF;
	
	Input->Input_Command_Sys_State = FALSE;  ///  给开关机开关显示用。。。
	Input->Input_Command_Sys_Last_State = TRUE;  ///  给开关机开关显示用。。。
	
	Input->Input_Command_Display_State = DIS_RUN_OFF; ///  用于显示啥。。。
	
	Input->Input_Change_Dis_Cnt = 0;
	Input->Input_Change_Dis_Flag = FALSE;
	Input->Input_Compare_Now_Val = 0;
	Input->Input_Compare_Last_Val = 0;
	Input->Input_Compare_Now_Gear = 0;
	Input->Input_Compare_Last_Gear = 0;
	
  for(int n=0; n<COMMAND_POINT_GEAR_NUM; n++)
	{
		Input->Gear_Map[n].Gear_Val     = COMMAND_POINT_GEAR_VALUE_CAC(n);
    Input->Gear_Map[n].Gear_Val_Min = Sta.ExternalIn.Gear_Map[n].Gear_Val - COMMAND_POINT_GEAR_OFFSET_CAC;
    Input->Gear_Map[n].Gear_Val_Max = Sta.ExternalIn.Gear_Map[n].Gear_Val + COMMAND_POINT_GEAR_OFFSET_CAC;
  }
	
}

void App_Reset_Led_All_Val(SLedStatus *Led)
{
	for(int n=0; n<DISPLAY_LED_NUM; n++)
	{
		Led->Led_Status[n] = 0;
	}
	Led->Led_Status_All = 0;
	
}

void App_Reset_UartSt_All_Val(SUart485Stru *UartSt)
{
	UartSt->Report_State =STATE_REPORT_DATA_FRAME_ERR_AND_ERR;  ///  这里是，完整接收到一帧的下位机的状态
	UartSt->Command_State =STATE_COMMAND_DATA_OFF;  ///  对于这里，我是才Command，我需要处理Report
	
	UartSt->Report_Send_Step =0;
	
	UartSt->Receive_State =STATE_RECEIVE_NONE;  ///  这里是，我自身数据接收的状态
	
	UartSt->Uart_Commu_State =STATE_UART_COMMU_ERR;  ///  这里是整个通信，有问题就进
	
	UartSt->Command_Data_u16 =0;
	UartSt->Report_Data_u16 =0;
	UartSt->Report_Data_Frame_Err_Cnt_u16 = 0;  ///  时基100ms，最大6553600ms=
	UartSt->Receive_None_Cnt_u16 = 0;  ///  时基100ms，最大6553600ms
	UartSt->Receive_Err_Cnt_u16 = 0;  ///  时基100ms，最大6553600ms
	UartSt->Send_Interval_Cnt_u16 = 0;  ///  时基100ms，最大6553600ms
}

////////////////////////////////////////////////////////////////////////////////////////////


uint8_t Display_Led_Refresh_Status_All(SLedStatus *Led) 
{
	Led->Led_Status_All = 0;
	
	for (int i = 0; i < DISPLAY_LED_NUM; i++)
	{
		if (Led->Led_Status[i])
		{
				Led->Led_Status_All |= (1 << i);
		}
	}
	return Led->Led_Status_All;
}



///////////////////////////////////////////////////////////////////////////////////////
void Display_Gear_Ticking_Updata(void)
{
	///  显示时间的计数，调度器不太准，放定时器里吧。。。
	if(Sta.ExternalIn.Input_Change_Dis_Flag == TRUE)
	{
		Sta.ExternalIn.Input_Change_Dis_Cnt++;
		if(Sta.ExternalIn.Input_Change_Dis_Cnt >= RES_CHANGE_DIS_TIME_CNT)
		{
			Sta.ExternalIn.Input_Change_Dis_Flag = FALSE;
			Sta.ExternalIn.Input_Change_Dis_Cnt = RES_CHANGE_DIS_TIME_CNT;  ///  每次要显示挡位就清零，这里就当顺便限定Flag了。。。
		}
	}
}


void Input_Res_Gear_Updata(SExternalInput *In)
{
	///  放ADC里吧，判断当前挡位和是否显示挡位内容
	///  解耦，这东西说白了还是个显示对吧，所以放显示里，然后有问题先不管。。。
	In->Input_Compare_Now_Val = (4095-In->Res_In_Val);
	
	if(In->Input_Compare_Now_Val<=COMMAND_POINT_OFF)
	{
			///  关
			///  为了避免进下面for循环，写的这个else if。。。
			In->Input_Compare_Now_Gear = COMMAND_GEAR(0);
	}
	else if((In->Input_Compare_Now_Val>COMMAND_POINT_OFF)&&(In->Input_Compare_Now_Val<=COMMAND_POINT_ON ))
	{
			///  关到开的阶段
			///  为了避免进下面for循环，写的这个else if。。。
	}
	else if((In->Input_Compare_Now_Val>COMMAND_POINT_ON)&&(In->Input_Compare_Now_Val<=In->Gear_Map[0].Gear_Val ))
	{
			///  开之后直接跳到1档
			In->Input_Compare_Now_Val = In->Gear_Map[0].Gear_Val;
		
			///  然后去显示更新？
			In->Input_Compare_Now_Gear = COMMAND_GEAR(1);
	}
	else
	{
		for(int Gear_Num = 0; Gear_Num<COMMAND_POINT_GEAR_NUM; Gear_Num++)
		{
			if((In->Gear_Map[Gear_Num].Gear_Val_Min<=In->Input_Compare_Now_Val)&&(In->Input_Compare_Now_Val<=In->Gear_Map[Gear_Num].Gear_Val_Max))
			{
				In->Input_Compare_Now_Gear = COMMAND_GEAR(Gear_Num+1);
				
				break;
			}
		}
		
		///  目前没法用二分法，因为每个挡位之间是有间隔的。。。
		///  二分法
		//    int low = 0;
		//		int high = COMMAND_POINT_GEAR_NUM-1;
		//		int mid;
		//		const uint16_t val = In->Res_Dis_Compare_Now_Val;
		//    while(low <= high) 
		//		{
		//        mid = low + ((high-low)>>1);
		//        if(val < In->Gear_Map[mid].Gear_Val_Min)
		//				{
		//            high = mid-1;
		//        }
		//				else if(val > In->Gear_Map[mid].Gear_Val_Max)
		//				{
		//            low = mid+1;
		//        }
		//				else
		//				{
		//            In->Res_Dis_Compare_Now_Gear = COMMAND_GEAR(mid+1);
		//            return;
		//        }
		//    }
	}
	
	
	In->Input_Command_Val = In->Input_Compare_Now_Val;
	
		if((In->Input_Command_Val>COMMAND_POINT_ON)&&(Sta.ExternalIn.Input_Command_Val<=Sta.ExternalIn.Gear_Map[0].Gear_Val ))
		{
			In->Input_Command_State = STATE_COMMAND_DATA_ON;
			In->Input_Compare_Now_Val = (In->Gear_Map[0].Gear_Val);
		}
		else if(In->Input_Command_Val>In->Gear_Map[0].Gear_Val )
		{
			In->Input_Command_State = STATE_COMMAND_DATA_ON;
			
			#ifdef SEND_GEAR_VAL
			In->Input_Command_State = (In->Gear_Map[(COMMAND_GEAR_CAC(In->Input_Compare_Now_Gear))].Gear_Val);
			#endif
		}
		else if(In->Input_Command_Val<=COMMAND_POINT_OFF)
		{
			In->Input_Command_State = STATE_COMMAND_DATA_OFF;
		}
		
	////////////////////////////////
	if(In->Input_Compare_Last_Gear != In->Input_Compare_Now_Gear)
	{
		In->Input_Compare_Last_Val = In->Input_Compare_Now_Val;  ///  这个值目前不知道有啥用？
		In->Input_Compare_Last_Gear = In->Input_Compare_Now_Gear;
		
		In->Input_Change_Dis_Flag = TRUE;
		In->Input_Change_Dis_Cnt = 0;  ///  每次都清零，清零tick
	}
}

void Input_Key_Gear_Updata(SExternalInput *In)
{
	///  这个就简单了，++就好了。。。
	///  这里和电阻输入的先后逻辑是反的，我先得知Input_Compare_Now_Val去判断Input_Compare_Now_Gear，和先得知Input_Compare_Now_Gear再判断Input_Compare_Now_Val的区别。。。
	
	if(In->Input_Compare_Now_Gear == 0)
	{
		In->Input_Command_State = STATE_COMMAND_DATA_OFF;
		In->Input_Compare_Now_Val =0;
	}
	else
	{
		In->Input_Command_State = STATE_COMMAND_DATA_ON;
		In->Input_Compare_Last_Val = In->Input_Compare_Now_Val;
		In->Input_Compare_Now_Val = (In->Gear_Map[(COMMAND_GEAR_CAC(In->Input_Compare_Now_Gear))].Gear_Val);
	}
	
		
	In->Input_Command_Val = In->Input_Compare_Now_Val;
	
	////////////////////////////////
	if(In->Input_Compare_Last_Gear != In->Input_Compare_Now_Gear)
	{
		In->Input_Compare_Last_Val = In->Input_Compare_Now_Val;  ///  这个值目前不知道有啥用？
		In->Input_Compare_Last_Gear = In->Input_Compare_Now_Gear;
		
		In->Input_Change_Dis_Flag = TRUE;
		In->Input_Change_Dis_Cnt = 0;  ///  每次都清零，清零tick
	}
}

void Input_Key_Gear_Stay(SExternalInput *In)
{
	///  用于在关机状态下停止按键值的更新。。。
	///  想想直接关回调好了。。。
}

void Display_Led_Bit2_Set_State(SLedStatus *Led,uint8_t State)
{
	if(State == TRUE)
	{
		Led->Led_Status[3] = TRUE;
		Led->Led_Status[2] = FALSE;
	}
	else if(State == FALSE)
	{
		Led->Led_Status[3] = FALSE;
		Led->Led_Status[2] = TRUE;
	}
	else
	{
		///  额还有关机状态。。。
		Led->Led_Status[3] = FALSE;
		Led->Led_Status[2] = FALSE;
	}
}

void System_Set_State(SExternalInput *In)
{
	if(In->Input_Command_Sys_Last_State != In->Input_Command_Sys_State)
	{
		if(In->Input_Command_Sys_State == TRUE)
		{
			In->Input_Command_Sys_Last_State = In->Input_Command_Sys_State;
			///  设回调，以及。。。
			Button_Register_Short_Click_Callback(&Sta.Button[CTRL_UP], Input_Button_Callback_Gear_Up);
			Button_Register_Short_Click_Callback(&Sta.Button[CTRL_DOWN], Input_Button_Callback_Gear_Down);
			Button_Register_Short_Click_Callback(&Sta.Button[CTRL_SWITCH], Input_Button_Callback_Display_Switch);
			
			Button_Register_Long_Click_Continue_Callback(&Sta.Button[CTRL_UP], Input_Button_Callback_Gear_Up);
			Button_Register_Long_Click_Continue_Callback(&Sta.Button[CTRL_DOWN], Input_Button_Callback_Gear_Down);
		}
		else if(In->Input_Command_Sys_State == FALSE)
		{			
			In->Input_Command_Sys_Last_State = In->Input_Command_Sys_State;
			///  关回调，以及。。。
			
			Button_Unregister_Short_Click_Callback(&Sta.Button[CTRL_UP]);
			Button_Unregister_Short_Click_Callback(&Sta.Button[CTRL_DOWN]);
			Button_Unregister_Short_Click_Callback(&Sta.Button[CTRL_SWITCH]);
			
			Button_Unregister_Long_Click_Continue_Callback(&Sta.Button[CTRL_UP]);
			Button_Unregister_Long_Click_Continue_Callback(&Sta.Button[CTRL_DOWN]);
			
			///  清零输入
			In->Res_In_Val = 0;
			In->Key_In_Val = 0;
			In->Other_IN_Val = 0;
			
			In->Input_Command_Val = 0;
			In->Input_Command_State = STATE_COMMAND_DATA_OFF;
	
			In->Input_Command_Display_State = DIS_RUN_OFF; ///  用于显示啥。。。
			
			In->Input_Change_Dis_Cnt = 0;
			In->Input_Change_Dis_Flag = FALSE;
			In->Input_Compare_Now_Val = 0;
			In->Input_Compare_Last_Val = 0;
			In->Input_Compare_Now_Gear = 0;
			In->Input_Compare_Last_Gear = 0;
		}
	}
	
}
////////////////////////////////////////////////////////////////////////////////
///***按键动作回调定义***///
/////////////////////////////////////////////////////////////////////////////



void Input_Gear_Up(SExternalInput *In)
{
	In->Input_Compare_Last_Gear = In->Input_Compare_Now_Gear;
	In->Input_Compare_Now_Gear++;
	if(In->Input_Compare_Now_Gear>=COMMAND_POINT_GEAR_NUM)
	{
		In->Input_Compare_Now_Gear = COMMAND_POINT_GEAR_NUM;
		In->Input_Compare_Last_Gear = In->Input_Compare_Now_Gear-1;  ///  这里每次更新LastGear，给后面判断显示用。。。
	}
	
}
void Input_Button_Gear_Down(SExternalInput *In)
{
	In->Input_Compare_Last_Gear = In->Input_Compare_Now_Gear;
	if(In->Input_Compare_Now_Gear==0)
	{
		In->Input_Compare_Now_Gear = 0;
		In->Input_Compare_Last_Gear = In->Input_Compare_Now_Gear+1;  ///  这里每次更新LastGear，给后面判断显示用。。。
	}
	else
	{
		In->Input_Compare_Now_Gear--;
	}
}
void Input_Button_Sys_On(SExternalInput *In)
{
	///  其实就是亮屏
	In->Input_Command_Sys_Last_State = In->Input_Command_Sys_State;
	In->Input_Command_Sys_State = IN_SYS_ON;
	In->Input_Command_Display_State = (eDisplayState)(DIS_RUN_SPEED);
}

void Input_Button_Sys_Off(SExternalInput *In)
{
	///  其实就是息屏
	In->Input_Command_Sys_Last_State = In->Input_Command_Sys_State;
	In->Input_Command_Sys_State = IN_SYS_OFF;
	In->Input_Command_Display_State = (eDisplayState)(DIS_RUN_OFF);
}

void Input_Button_Sys_On_Off(SExternalInput *In)
{
	if(In->Input_Command_Sys_State == IN_SYS_OFF)
	{
		In->Input_Command_Sys_Last_State = In->Input_Command_Sys_State;
		In->Input_Command_Sys_State = IN_SYS_ON;
		In->Input_Command_Display_State = (eDisplayState)(DIS_RUN_SPEED);
	}
	else if(In->Input_Command_Sys_State == IN_SYS_ON)
	{
		In->Input_Command_Sys_Last_State = In->Input_Command_Sys_State;
		In->Input_Command_Sys_State = IN_SYS_OFF;
		In->Input_Command_Display_State = (eDisplayState)(DIS_RUN_OFF);
	}
	else
	{
		In->Input_Command_Sys_Last_State = In->Input_Command_Sys_State;
		In->Input_Command_Sys_State = IN_SYS_OFF;
		In->Input_Command_Display_State = (eDisplayState)(DIS_RUN_OFF);
	}
}

void Input_Button_Display_Switch(SExternalInput *In)
{
	///  显示啥
	if(In->Input_Command_Sys_State == IN_SYS_ON)
	{
		In->Input_Command_Display_State = (eDisplayState)((In->Input_Command_Display_State + 1) % DIS_RUN_STATE_NUM);
		///  跳过off。。。
		if(In->Input_Command_Display_State == DIS_RUN_OFF)
		{
			In->Input_Command_Display_State = DIS_RUN_SPEED;
		}
	}
	else
	{
		In->Input_Command_Display_State = (eDisplayState)(DIS_RUN_OFF);
	}
}
/////////
void Input_Button_Callback_Gear_Up(void)
{
	Input_Gear_Up(&Sta.ExternalIn);
}
void Input_Button_Callback_Gear_Down(void)
{
	Input_Button_Gear_Down(&Sta.ExternalIn);
}
void Input_Button_Callback_Sys_On_Off(void)
{
	Input_Button_Sys_On_Off(&Sta.ExternalIn);
}
void Input_Button_Callback_Sys_On(void)
{
	Input_Button_Sys_On(&Sta.ExternalIn);
}
void Input_Button_Callback_Sys_Off(void)
{
	Input_Button_Sys_Off(&Sta.ExternalIn);
}
void Input_Button_Callback_Display_Switch(void)
{
	Input_Button_Display_Switch(&Sta.ExternalIn);
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////
///***TASK***///
//////////////////////////////////////////////////
void Dig_Led_Display_Complex_Updata_Task(void)
{
	Input_Key_Gear_Updata(&Sta.ExternalIn);
	
	System_Set_State(&Sta.ExternalIn);
	
	///  周期处理，周期传值
	///  要解耦，我只要确保我的输入是正确的，后面数据让各个模块自己去判断好了。。。
	if(Sta.ExternalIn.Input_Command_Sys_State == IN_SYS_ON)
	{
		///  开状态
		switch(Sta.ExternalIn.Input_Command_Display_State)
		{
			case DIS_RUN_OFF:
				///  理论上不会进这里
				Dig_Display_Set_Off_None_Bit4(&Sta.DigDis);
				Display_Led_Bit2_Set_State(&Sta.LedDis,0xFF);  ///  除了TRUE和FLASE都是全关
			break;
			case DIS_RUN_SPEED:
				if(Sta.ExternalIn.Input_Change_Dis_Flag == TRUE)
				{
					Dig_Display_Gear_Code_Set_Bit4_U16(&Sta.DigDis,Sta.ExternalIn.Input_Compare_Now_Gear);
				}
				else
				{
					if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_ERR)
					{
						Dig_Display_Err_Code_Set_Bit4_U16(&Sta.DigDis, DIG_0, DIG_E);
					}
					else if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_OK)
					{
						if(Sta.UartSt.Report_State == STATE_REPORT_DATA_ON)
						{
							///  显示转速啥的
							Dig_Display_Num_Set_Bit4_U16(&Sta.DigDis, Sta.UartSt.Report_Data_u16);
						}
						else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_OFF)
						{
							///  显示OFF？
							Dig_Display_Code_Set_Bit4_U16(&Sta.DigDis, DIG_MINUS, DIG_O, DIG_F, DIG_F);
						}
						else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_ERR)
						{
							///  显示故障码
							Dig_Display_Err_Num_Set_Bit4_U16(&Sta.DigDis, Sta.UartSt.Report_Data_u16);
						}
						///  这里，即使Report了帧错误，但是Receive校验通过后，数据也是正确的
						///  在超时进Uart_Commu_State= ERR前，帧错误的数据仍然可信，仍然可以更新
						else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_ON)
						{
							///  显示转速啥的
							Dig_Display_Num_Set_Bit4_U16(&Sta.DigDis, Sta.UartSt.Report_Data_u16);
						}
						else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_OFF)
						{
							///  显示OFF？
							Dig_Display_Code_Set_Bit4_U16(&Sta.DigDis, DIG_MINUS, DIG_O, DIG_F, DIG_F);
						}
						else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_AND_ERR)
						{
							///  显示故障码
							Dig_Display_Err_Num_Set_Bit4_U16(&Sta.DigDis, Sta.UartSt.Report_Data_u16);
						}
					}
				}
				
				if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_ERR)
				{
					Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
				}
				else if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_OK)
				{
					if((Sta.UartSt.Report_State == STATE_REPORT_DATA_ON) || 
						 (Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_ON))
					{
						///  在运行，亮灯
						Display_Led_Bit2_Set_State(&Sta.LedDis,TRUE);
					}
					else
					{
						Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
					}
				}
				
			break;
				
			case DIS_RUN_ERR:
				
				if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_ERR)
				{
					Dig_Display_Err_Code_Set_Bit4_U16(&Sta.DigDis, DIG_0, DIG_E);
				}
				else
				{
					if((Sta.UartSt.Report_State == STATE_REPORT_DATA_ON) || 
									(Sta.UartSt.Report_State == STATE_REPORT_DATA_OFF))
					{
						///  没故障
						Dig_Display_Err_Code_Set_Bit4_U16(&Sta.DigDis, DIG_0, DIG_0);
					}
					else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_ERR)
					{
						///  显示运行故障码
						Dig_Display_Err_Num_Set_Bit4_U16(&Sta.DigDis, Sta.UartSt.Report_Data_u16);
					}
					else if((Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_ON) || 
									(Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_OFF) || 
									(Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_AND_ERR)  )
					{
						///  有任何帧错误
						Dig_Display_Err_Code_Set_Bit4_U16(&Sta.DigDis, DIG_0, DIG_E);
					}
				}
				
				if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_ERR)
				{
					Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
				}
				else if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_OK)
				{
					if((Sta.UartSt.Report_State == STATE_REPORT_DATA_ON) || 
						 (Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_ON))
					{
						///  在运行，亮灯
						Display_Led_Bit2_Set_State(&Sta.LedDis,TRUE);
					}
					else
					{
						Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
					}
				}
			break;
				
			case DIS_RUN_GEAR:
				Dig_Display_Gear_Code_Set_Bit4_U16(&Sta.DigDis,Sta.ExternalIn.Input_Compare_Now_Gear);
			
				if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_ERR)
				{
					Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
				}
				else if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_OK)
				{
					if((Sta.UartSt.Report_State == STATE_REPORT_DATA_ON) || 
						 (Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_ON))
					{
						///  在运行，亮灯
						Display_Led_Bit2_Set_State(&Sta.LedDis,TRUE);
					}
					else
					{
						Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
					}
				}
			break;
			default:
				///  直接关显示
				Dig_Display_Set_Off_None_Bit4(&Sta.DigDis);
				Display_Led_Bit2_Set_State(&Sta.LedDis,0xFF);  ///  除了TRUE和FLASE都是全关
			break;
			
		}
	}
	else
	{
		///  关状态
		///  直接关显示
		Dig_Display_Set_Off_None_Bit4(&Sta.DigDis);
		Display_Led_Bit2_Set_State(&Sta.LedDis,0xFF);
	}
}

void Dig_Led_Display_Updata_Task(void)
{
	///  用于更新显示内容，500ms刷新一下就好了，放在串口处理任务之后，嗯
	
	Input_Res_Gear_Updata(&Sta.ExternalIn);
	
	if(Sta.ExternalIn.Input_Change_Dis_Flag == TRUE)
	{
		Dig_Display_Gear_Code_Set_Bit3_U16(&Sta.DigDis,Sta.ExternalIn.Input_Compare_Now_Gear);
	}
	else
	{
		
		if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_ERR)
		{
			Dig_Display_Err_Code_Set_Bit3_U16(&Sta.DigDis, DIG_0, DIG_E);
			Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
		}
		else if(Sta.UartSt.Uart_Commu_State == STATE_UART_COMMU_OK)
		{
			if(Sta.UartSt.Report_State == STATE_REPORT_DATA_ON)
			{
				///  显示转速啥的
				Dig_Display_Num_Set_Bit3_U16(&Sta.DigDis, Sta.UartSt.Report_Data_u16);
				Display_Led_Bit2_Set_State(&Sta.LedDis,TRUE);
			}
			else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_OFF)
			{
				///  显示OFF？
				Dig_Display_Code_Set_Bit3_U16(&Sta.DigDis, DIG_O, DIG_F, DIG_F);
				Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
			}
			else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_ERR)
			{
				///  显示故障码
				Dig_Display_Err_Num_Set_Bit3_U16(&Sta.DigDis, Sta.UartSt.Report_Data_u16);
				Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
			}
			///  这里，即使Report了帧错误，但是Receive校验通过后，数据也是正确的
			///  在超时进Uart_Commu_State= ERR前，帧错误的数据仍然可信，仍然可以更新
			else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_ON)
			{
				///  显示转速啥的
				Dig_Display_Num_Set_Bit3_U16(&Sta.DigDis, Sta.UartSt.Report_Data_u16);
				Display_Led_Bit2_Set_State(&Sta.LedDis,TRUE);
			}
			else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_OFF)
			{
				///  显示OFF？
				Dig_Display_Code_Set_Bit3_U16(&Sta.DigDis, DIG_O, DIG_F, DIG_F);
				Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
			}
			else if(Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_AND_ERR)
			{
				///  显示故障码
				Dig_Display_Err_Num_Set_Bit3_U16(&Sta.DigDis, Sta.UartSt.Report_Data_u16);
				Display_Led_Bit2_Set_State(&Sta.LedDis,FALSE);
			}
		}
	}
	
}


void Dig_Display_Refresh_Task(void)
{
	///  用于刷帧
	Dig_Display_Refresh(&Sta.DigDis);
}

void Dig_Led_HC595_Display_Refresh_Task(void)
{

	Dig_Display_HC595_Set_Other_4highbit(&Sta.DigDis , Display_Led_Refresh_Status_All(&Sta.LedDis) );
	
	Dig_Display_HC595_Refresh(&Sta.DigDis);
	
	HC595_Send_Multi_Byte(Sta.DigDis.Display_Buff_HC595 , 2);
	
	Display_Gear_Ticking_Updata();  ///  放这差个500ms？
	
	////////////////////////////////////////
}

void Button_Scan_Analyze_Task(void)
{
	Button_Analyze(&Sta.Button[RUN_AND_STOP]);
	Button_Analyze(&Sta.Button[CTRL_UP]);
	Button_Analyze(&Sta.Button[CTRL_DOWN]);
	Button_Analyze(&Sta.Button[CTRL_SWITCH]);
	Button_Analyze(&Sta.Button[CTRL_SWITCH2]);
}



void Uart_485_Task(void)
{
	///  定时任务，处理发送/接收错误处理
	///  这里时基定位100ms，然后500ms发送。。。
	Sta.UartSt.Send_Interval_Cnt_u16++;
	///  先发送
	if(Sta.UartSt.Send_Interval_Cnt_u16 >= SEND_INTERVAL_TIME_CNT)
	{
		Sta.UartSt.Send_Interval_Cnt_u16 = 0;
		
			Sta.UartSt.Command_State = Sta.ExternalIn.Input_Command_State;
			Sta.UartSt.Command_Data_u16 = Sta.ExternalIn.Input_Command_Val;
		
		SendData_PC();
	}
	
	//////////////////////////////////////////////////////////////////////////
	Sta.UartSt.Receive_None_Cnt_u16++;
	///  注意在接收清零
	if(Sta.UartSt.Receive_None_Cnt_u16 >= RECEIVE_NONE_STOP_TIME_CNT)
	{
		Sta.UartSt.Receive_None_Cnt_u16 = RECEIVE_NONE_STOP_TIME_CNT;
		///  停掉，报帧错误
		Sta.UartSt.Receive_State = STATE_RECEIVE_NONE;
		Sta.UartSt.Uart_Commu_State = STATE_UART_COMMU_ERR;
	}
	//////////////////////////////////////////////////////////////////////////
	if(Sta.UartSt.Receive_State == STATE_RECEIVE_ERR)
	{
		Sta.UartSt.Receive_Err_Cnt_u16++;
	}
	else
	{
		///  这里需要清零
		Sta.UartSt.Receive_Err_Cnt_u16= 0;
	}
	if(Sta.UartSt.Receive_Err_Cnt_u16>= RECEIVE_ERR_STOP_TIME_CNT)
	{
		Sta.UartSt.Receive_Err_Cnt_u16= RECEIVE_ERR_STOP_TIME_CNT;
		///  停掉，报帧错误
		///  能进这里Receive_State已经是ERR了，不用置了
		Sta.UartSt.Uart_Commu_State = STATE_UART_COMMU_ERR;
	}
	//////////////////////////////////////////////////////////////////////////
	if(Sta.UartSt.Receive_State == STATE_RECEIVE_OK)
	{
		if((Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_OFF)    ||
			 (Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_ON)     ||
			 (Sta.UartSt.Report_State == STATE_REPORT_DATA_FRAME_ERR_AND_ERR)   )
		{
			Sta.UartSt.Report_Data_Frame_Err_Cnt_u16++;
		}
		else
		{
			///  这里需要清零
			Sta.UartSt.Report_Data_Frame_Err_Cnt_u16 = 0;
		}
		if(Sta.UartSt.Report_Data_Frame_Err_Cnt_u16 >= REPORT_DATA_FRAME_ERR_STATE_REMAN_TIME_CNT)
		{
			Sta.UartSt.Report_Data_Frame_Err_Cnt_u16 = REPORT_DATA_FRAME_ERR_STATE_REMAN_TIME_CNT;
			///  停掉，报帧错误
			///  因为Report_State本身就在错误里了，所以不置了
			Sta.UartSt.Uart_Commu_State = STATE_UART_COMMU_ERR;
		}
	}
	/////////////////////////////////////////////////////////////////////////////////
	if(Sta.UartSt.Receive_State == STATE_RECEIVE_OK)
	{
		if((Sta.UartSt.Report_State == STATE_REPORT_DATA_OFF)    ||
			 (Sta.UartSt.Report_State == STATE_REPORT_DATA_ON)     ||
			 (Sta.UartSt.Report_State == STATE_REPORT_DATA_ERR)   )
		{
			///  接收通信正常，且没有上报帧错误，才是通信正常
			Sta.UartSt.Uart_Commu_State = STATE_UART_COMMU_OK;
		}
	}
	//////////////////////////////////////////////////////////////////////////
	///  不管是没Receive到，还是Report帧错误，都是Uart_Commu错误
	///  分离Receive和Report
	///  在完整接收到正常帧后，清掉ERR状态
	///  注意互斥状态。。。要分层，分层就好了
	///////////////////////////////////////////////////////////////////////////
	
	
}


