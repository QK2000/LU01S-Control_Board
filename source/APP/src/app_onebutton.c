#include "app_onebutton.h"

uint8_t Button_Scan(SOneButton *Button)
{
  uint8_t Scan_Value = 0;
	
  if(Gpio_GetInputIO(Button->Button_Use_GPIO_Port, Button->Button_Use_GPIO_Pin) == 0)  ///  如果EC11的按键按下
  {
		Scan_Value = 1;
  }

  return Scan_Value;  ///  返回值的取值：1：按键按下
}




uint8_t Button_Analyze(SOneButton *Button)
{
  uint8_t Analyze_Result = 0;  ///  看上面，没用
  static uint16_t Long_Click_Delay_Value = 0;  //中间计数值，用于连续长按按键的动作延时间隔

  //>>>>>>>>>>>>>>>>编码器按键按下处理程序<<<<<<<<<<<<<<<<//
  if(Button_Scan(Button) == 1)     //====检测到按键按下====//
  {
    if(Button->Button_Action_Count<10000)  ///  打开按键按下时间定时器
    {
      Button->Button_Action_Count++;
    }
    if(Button->Button_Action_Count == BUTTON_COUNT_DESHAKING_CNT)   //按下按键时间到达消抖时间时
    {                                           //置位短按按键标志
      Button->Button_Short_Click_Flag = 1;
    }

    if((Button->Button_Double_Click_Count > 0)&&(Button->Button_Double_Click_Count <= BUTTON_COUNT_DUALCLICK_CNT)&&(Button->Button_Double_Click_Flag == 0))   //松开按键后，又在定时器在双击时间内按下按键
    {                                                                                               //置位双击按键标志
      Button->Button_Double_Click_Flag = 1;
      ///  这里只有一个 = 1是因为检测到2就去执行清零了，所以对于这来说只有0和1两种状态。。。
    }
    // ///  这一条的想法是多击过程中跳出双击。没必要，所有的判断都是在后面实现的，=2就实现了。。。
    // if((Button->Button_Double_Click_Count > 0)&&(Button->Button_Double_Click_Count <= BUTTON_COUNT_DUALCLICK_CNT)&&(Button->Button_Double_Click_Flag > 2))
    // {
    //   Button->Button_Double_Click_Flag = 0;
    // }

    if(Button->Button_Action_Count >= BUTTON_COUNT_LONGCLICK_CNT)    //按下按键时间到达长按时间
    {                                           //置位长按按键标志并复位短按按键标志
      Button->Button_Long_Click_Flag = 1;
      Button->Button_Short_Click_Flag = 0;
    }

  }
  else                    //====检测到按键松开====//
  {
    if(Button->Button_Action_Count < BUTTON_COUNT_DESHAKING_CNT)    //没到消抖时长就松开按键，复位所有定时器和按键标志
    {
      Button->Button_Action_Count = 0;
      Button->Button_Short_Click_Flag = 0;
      Button->Button_Long_Click_Flag = 0;
      Button->Button_Double_Click_Flag = 0;
      Button->Button_Double_Click_Count = 0;

    }
    else
    {

      if(Button->Button_Short_Click_Flag == 1)        //短按按键定时有效期间
      {
        if((Button->Button_Double_Click_Flag == 0)&&(Button->Button_Double_Click_Count >= 0))
        {
          Button->Button_Double_Click_Count++;
        }
        if((Button->Button_Double_Click_Flag == 1)&&(Button->Button_Double_Click_Count <= BUTTON_COUNT_DUALCLICK_CNT))   //如果在规定双击时间内再次按下按键
        {                                                                                               //认为按键是双击动作
          Button->Button_Double_Click_Flag = 2;
        }
        if((Button->Button_Double_Click_Flag == 0)&&(Button->Button_Double_Click_Count > BUTTON_COUNT_DUALCLICK_CNT))    //如果没有在规定双击时间内再次按下按键
        ///  这一句还是有疑问，大于双击时间则为单击，但是，多击6次时间应该是独立的，所以根本问题是，要不要在多击里判断双击单击？
        ///  使用分开的时间和标志位以及在结束单击双击不置多击标志位为0：的意思是如果单击双击执行了，再在一分钟内点击，之前的点击仍然算在六下里的
        ///  后面执行单击时还是把多击清掉了，双击没用到。。。就这样吧。。。
        {
          Button->Button_Short_Click_Flag = 0;                                                                //认为按键是单击动作
        }
      }

      if(Button->Button_Long_Click_Flag == 1)        //检测到长按按键松开
      {
        Button->Button_Long_Click_Flag = 0;
      }
    }
  }


  //>>>>>>>>>>>>>>>>编码器按键分析处理程序(不同按键方式对应功能)<<<<<<<<<<<<<<<<//
  if(Button->Button_Action_Count > BUTTON_COUNT_DESHAKING_CNT)    //短按按键延时到了时间
  {
    //短按按键动作结束代码
    if((Button->Button_Short_Click_Flag == 0)&&(Button->Button_Double_Click_Count > BUTTON_COUNT_DUALCLICK_CNT) && (Button->Button_Action_Count < BUTTON_COUNT_LONGCLICK_CNT))   //短按按键动作结束代码
    {
      //--------短按按键动作结束代码--------//

      // 执行回调函数（如果已注册）
			if(Button->Short_Click_Callback != NULL)
			{
					Button->Short_Click_Callback();
			}
			
      //————————————————————————————————————
      Analyze_Result = 1;
      //--------清除标志位--------//
      Button->Button_Action_Count = 0;
      Button->Button_Double_Click_Count = 0;
      Button->Button_Double_Click_Flag = 0;
      ///  注意短按执行仍然清了双击的标志位和计数器。问题在于是否要清多击？
      ///  意思就是6次多击，是否是超越所有操作的存在？
      ///  那么我在设定模式时，两种长按加选择不是很容易超过6次吗？还是说在设置模式时不生效？
      ///  鉴于整个模式没有双击的应用，所以我决定在单击确认时清掉多击6次。。。毕竟这是正常操作。。。

    }

    //双击按键动作结束代码
    if((Button->Button_Double_Click_Flag == 2)&&(0 < Button->Button_Double_Click_Count)&&(Button->Button_Double_Click_Count <= BUTTON_COUNT_DUALCLICK_CNT)) //双击按键动作结束代码
    {
      ///  从这里(Button->Button_Double_Click_Count <= BUTTON_COUNT_DUALCLICK_CNT)可以看出，双击其实是很简单的，这个count只是两次按键之间的计时。。。吗？
      ///  还是懵逼，这个是拿来限制多击的？
      //--------双击按键动作结束代码--------//
			
			// 执行回调函数（如果已注册）
			if(Button->Double_Click_Callback != NULL)
			{
					Button->Double_Click_Callback();
			}
			
      //——————————————————————————————————————————
      Analyze_Result = 2;
      //--------清除标志位--------//
      Button->Button_Action_Count = 0;
      Button->Button_Double_Click_Count = 0;
      Button->Button_Short_Click_Flag = 0;
      ///  注意这里的置0，意思是第二次按下会被当成单击？
      Button->Button_Double_Click_Flag = 0;

    }


    /////////////////////////////////////////////////////////////////

    //连续长按按键按下代码
    if((Button->Button_Long_Click_Flag == 1)&&(Button->Button_Action_Count >= BUTTON_COUNT_LONGCLICK_CNT))  //连续长按按键按下代码
    {
			///  这个一直在激活
			Long_Click_Delay_Value++;
			if(Long_Click_Delay_Value % BUTTON_COUNT_LONGCLICK_CONTINUE_DELAY_TIME_CNT == 0)
			{
				Long_Click_Delay_Value = 0;
				
				if(Button->Long_Click_Continue_Callback != NULL)
				{
						Button->Long_Click_Continue_Callback();
				}
				
			}
			
			
			if(Button->Button_Action_Count<BUTTON_COUNT_LONGCLICK_STAGE1_CNT)
			{
				if(Button->Button_Long_Click_Begin_Process_Flag != TRUE)
				{
					if(Button->Long_Click_Begin_Callback != NULL)
					{
							Button->Long_Click_Begin_Callback();
					}
					Button->Button_Long_Click_Begin_Process_Flag = TRUE;
				}
			}
			else if(BUTTON_COUNT_LONGCLICK_STAGE1_CNT <= Button->Button_Action_Count && Button->Button_Action_Count < BUTTON_COUNT_LONGCLICK_STAGE2_CNT)  ///  3S
			{
				if(Button->Button_Long_Click_3S_Process_Flag != TRUE)
				{
					if(Button->Long_Click_3S_Callback != NULL)
					{
							Button->Long_Click_3S_Callback();
					}
					Button->Button_Long_Click_3S_Process_Flag = TRUE;
				}
			}
			else if(BUTTON_COUNT_LONGCLICK_STAGE2_CNT <= Button->Button_Action_Count)
			{
				if(Button->Button_Long_Click_5S_Process_Flag != TRUE)
				{
					if(Button->Long_Click_5S_Callback != NULL)
					{
							Button->Long_Click_5S_Callback();
					}
					Button->Button_Long_Click_5S_Process_Flag = TRUE;
				}
			}
			else
			{
			}
    }

    //长按按键动作结束代码
    if((Button->Button_Long_Click_Flag == 0)&&(Button->Button_Action_Count >= BUTTON_COUNT_LONGCLICK_CNT))  //长按按键动作结束代码
    {

      //--------清除标志位--------//
			///  记录一下
			Button->Button_Long_Click_Cnt = Button->Button_Action_Count;
			
			if(Button->Long_Click_End_Callback != NULL)
			{
				Button->Long_Click_End_Callback();
			}
			
			Button->Button_Action_Count = 0;
			Button->Button_Long_Click_Begin_Process_Flag = FALSE;
			Button->Button_Long_Click_3S_Process_Flag = FALSE;
			Button->Button_Long_Click_5S_Process_Flag = FALSE;
			
			
    }

  }
  return Analyze_Result;
}






/////////////////////////////////////////////////////////////////////

///  注册/注销单击回调函数
void Button_Register_Short_Click_Callback(SOneButton *Button, ButtonEventCallback callback) 
{
    Button->Short_Click_Callback = callback;
}
void Button_Unregister_Short_Click_Callback(SOneButton *Button) 
{
    Button->Short_Click_Callback = NULL;
}

///  注册/注销双击回调函数
void Button_Register_Double_Click_Callback(SOneButton *Button, ButtonEventCallback callback) 
{
    Button->Double_Click_Callback = callback;
}
void Button_Unregister_Double_Click_Callback(SOneButton *Button) 
{
    Button->Double_Click_Callback = NULL;
}

///  注册/注销长按回调函数
void Button_Register_Long_Click_Begin_Callback(SOneButton *Button, ButtonEventCallback callback) 
{
    Button->Long_Click_Begin_Callback = callback;
}
void Button_Unregister_Long_Click_Begin_Callback(SOneButton *Button) 
{
    Button->Long_Click_Begin_Callback = NULL;
}

///  注册/注销长按回调函数
void Button_Register_Long_Click_Continue_Callback(SOneButton *Button, ButtonEventCallback callback) 
{
    Button->Long_Click_Continue_Callback = callback;
}
void Button_Unregister_Long_Click_Continue_Callback(SOneButton *Button) 
{
    Button->Long_Click_Continue_Callback = NULL;
}

///  注册/注销长按回调函数
void Button_Register_Long_Click_3S_Callback(SOneButton *Button, ButtonEventCallback callback) 
{
    Button->Long_Click_3S_Callback = callback;
}
void Button_Unregister_Long_Click_3S_Callback(SOneButton *Button) 
{
    Button->Long_Click_3S_Callback = NULL;
}

///  注册/注销长按回调函数
void Button_Register_Long_Click_5S_Callback(SOneButton *Button, ButtonEventCallback callback) 
{
    Button->Long_Click_5S_Callback = callback;
}
void Button_Unregister_Long_Click_5S_Callback(SOneButton *Button) 
{
    Button->Long_Click_5S_Callback = NULL;
}

///  注册/注销长按回调函数
void Button_Register_Long_Click_End_Callback(SOneButton *Button, ButtonEventCallback callback) 
{
    Button->Long_Click_End_Callback = callback;
}
void Button_Unregister_Long_Click_End_Callback(SOneButton *Button) 
{
    Button->Long_Click_End_Callback = NULL;
}

////////////////////////////////////////////////////////////////////////////////////////////////////


void Button_Set_Button_GPIO(SOneButton *Button , en_gpio_port_t Port,en_gpio_pin_t Pin)
{
	Button-> Button_Use_GPIO_Port = Port;
	Button-> Button_Use_GPIO_Pin = Pin;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  初始化结构体
void Button_Reset_All_Val(SOneButton *Button)
{
	Button-> Button_Action_Count = 0;  ///  按键动作计数器
	
	Button-> Button_Double_Click_Count = 0;  ///  按键双击动作计数器
	
	Button-> Button_Short_Click_Flag  = 0;  ///  按键短按动作标志
	Button-> Button_Long_Click_Flag = 0;  ///  按键长按动作标志
	Button-> Button_Double_Click_Flag = 0;  ///  按键双击动作标志
	
	
	Button-> Button_Long_Click_Begin_Process_Flag = FALSE;  ///  长按开始处理了的标志位
	Button-> Button_Long_Click_3S_Process_Flag = FALSE;  ///  长按开始处理了的标志位
	Button-> Button_Long_Click_5S_Process_Flag = FALSE;  ///  长按开始处理了的标志位
	
	Button-> Button_Long_Click_Cnt = 0;  ///  记录一下长按时长
	
	Button-> Button_ID = 0;
	
	
	Button-> Button_Use_GPIO_Port = 0;
	Button-> Button_Use_GPIO_Pin = 0;
	
	
	Button-> Short_Click_Callback = NULL;
  Button-> Double_Click_Callback = NULL;
	
	Button-> Long_Click_Begin_Callback = NULL;
	Button-> Long_Click_Continue_Callback = NULL;
  Button-> Long_Click_3S_Callback = NULL;
	Button-> Long_Click_5S_Callback = NULL;
	Button-> Long_Click_End_Callback = NULL;

}

///  设置流程，先reset，再setGPIO，再Register


