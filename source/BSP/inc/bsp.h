#ifndef BSP_H
#define BSP_H


#include "base_types.h"


#include "ddl.h"
#include "sysctrl.h"
#include "wdt.h"

#include "crc.h"

#include "gpio.h"
#include "flash.h"
#include "uart.h"
#include "bt.h"
#include "adt.h"

#include "adc.h"
#include "bgr.h"  ///  不知道为什么，这个声明要放在wdt下才能正确引用？？？和CRC有冲突？谁在前谁就能调用。。。库写错了，bgr定义为crc了。。。

//////////////////////////////
#include "bsp_adc.h"
////////////////////////////////////////////////////////

///  就用这个吧。。。
/*
#define DE			(M0P_GPIO->PAOUT_f.PA02)
#define	RELAY		(M0P_GPIO->PBOUT_f.PB01)  ///  RELAY=SW1
///  #define KEY12 (M0P_GPIO->PAOUT_f.PA06)  ///  KEY12=KEY2  ///  这个是输出版
#define KEY12		(M0P_GPIO->PAIN_f.PA06)  ///  KEY12=KEY2
#define D0			(M0P_GPIO->PBIN_f.PB06)
#define D1			(M0P_GPIO->PBIN_f.PB05)
#define D2			(M0P_GPIO->PBIN_f.PB04)
#define D3			(M0P_GPIO->PBIN_f.PB03)
*/

//#define DE			(M0P_GPIO->PCOUT_f.PC15)
//#define LED1		(M0P_GPIO->PAOUT_f.PA09)
//#define LED2		(M0P_GPIO->PAOUT_f.PA10)
//#define LED3		(M0P_GPIO->PAOUT_f.PA11)
//#define LED4		(M0P_GPIO->PAOUT_f.PA12)
//#define BUZZ		(M0P_GPIO->PAOUT_f.PA07)

//#define LEDBALANCE		(M0P_GPIO->PBOUT_f.PB00)

//#define R1		(M0P_GPIO->PAIN_f.PA00)
//#define R2		(M0P_GPIO->PAIN_f.PA01)
//#define R3		(M0P_GPIO->PAIN_f.PA02)

//#define LINE1		(M0P_GPIO->PAOUT_f.PA03)
//#define LINE2		(M0P_GPIO->PAOUT_f.PA04)
//#define LINE3		(M0P_GPIO->PAOUT_f.PA05)
//#define LINE4		(M0P_GPIO->PAOUT_f.PA06)


#define DE			(M0P_GPIO->P3OUT_f.P34)

#define DIG_A_SET(x)      (x)? (M0P_GPIO->P2OUT_f.P26 = 1):(M0P_GPIO->P2OUT_f.P26 =0)
#define DIG_B_SET(x)      (x)? (M0P_GPIO->P3OUT_f.P33 = 1):(M0P_GPIO->P3OUT_f.P33 =0)
#define DIG_C_SET(x)      (x)? (M0P_GPIO->P1OUT_f.P14 = 1):(M0P_GPIO->P1OUT_f.P14 =0)
#define DIG_D_SET(x)      (x)? (M0P_GPIO->P2OUT_f.P24 = 1):(M0P_GPIO->P2OUT_f.P24 =0)
#define DIG_E_SET(x)      (x)? (M0P_GPIO->P2OUT_f.P25 = 1):(M0P_GPIO->P2OUT_f.P25 =0)
#define DIG_F_SET(x)      (x)? (M0P_GPIO->P3OUT_f.P32 = 1):(M0P_GPIO->P3OUT_f.P32 =0)
#define DIG_G_SET(x)      (x)? (M0P_GPIO->P2OUT_f.P23 = 1):(M0P_GPIO->P2OUT_f.P23 =0)
#define DIG_DP_SET(x)    0  ///  (x)? (M0P_GPIO->PBOUT_f.PB01 = 1):(M0P_GPIO->PBOUT_f.PB01 =0)  ///  GPIO不够，扔着吧。。。

#define DIG_BIT1_SET(x)   (x)? (M0P_GPIO->P1OUT_f.P15 = 1):(M0P_GPIO->P1OUT_f.P15 =0)
#define DIG_BIT2_SET(x)   (x)? (M0P_GPIO->P0OUT_f.P03 = 1):(M0P_GPIO->P0OUT_f.P03 =0)
#define DIG_BIT3_SET(x)   (x)? (M0P_GPIO->P0OUT_f.P02 = 1):(M0P_GPIO->P0OUT_f.P02 =0)


#define BUTTON_1_PORT       GpioPort0
#define BUTTON_1_PIN        GpioPin3
#define BUTTON_2_PORT       GpioPort0
#define BUTTON_2_PIN        GpioPin2
#define BUTTON_3_PORT       GpioPort3
#define BUTTON_3_PIN        GpioPin2
#define BUTTON_4_PORT       GpioPort3
#define BUTTON_4_PIN        GpioPin3
#define BUTTON_5_PORT       GpioPort0
#define BUTTON_5_PIN        GpioPin1


////////////////////////////////////////////////////////

#define PWMPERIOD (48000-1)  ///  PWM频率48M/48000=1K

#define USERDATASECTOR 0xFF00  ///  用户数据页地址

#define KEY_BOARD
#define CONTROL_BOARD

void BSP_Init(void);

void BSP_SYS_Clk_Init(void);  ///  系统时钟
void BSP_CRC_Init(void);  ///  硬件CRC
static void BSP_WDT_Init(void);  ///  看门狗
void BSP_Feed_WDT(void);  ///  喂狗
void BSP_SYS_Soft_Reset(void);
void BSP_SYS_TIM_Init(void);  ///  系统定时器  ///  不使用
void BSP_TIM0_Init(uint16_t u16Period);  ///  定时器0  系统定时器
///  修改，上下统一timer0。。。

#ifdef KEY_BOARD
void BSP_UART1_GPIO_Init(void);
void BSP_UART1_Init(void);
void BSP_GPIO_Init(void);
void BSP_GPIO_Init_1(void);
#endif


#ifdef CONTROL_BOARD  ///  给下面
void BSP_LPUART1_GPIO_Init(void);
void BSP_LPUART1_Init(void);
void BSP_TIM2_GPIO_Init(void);  ///  定时器2
void BSP_TIM2_Init(uint16_t u16Period, uint16_t u16CHxACompare, uint16_t u16CHxBCompare);  ///  定时器2
void BSP_TIM3_GPIO_Init(void);  ///  定时器3  ///  这里有四个通道
void BSP_TIM3_Init(uint16_t u16Period, uint16_t u16CHxACompare, uint16_t u16CHxBCompare);  ///  定时器3
void BSP_TIM5_GPIO_Init(void);  ///  定时器5
void BSP_TIM5_Init(uint16_t u16Period, uint16_t u16CHA_PWMDuty, uint16_t u16CHB_PWMDuty);  ///  定时器5


///  注意这里没有限制占空比范围。。。算了加上吧。。。
void BSP_Set_TIM2_CHA_Duty(uint16_t Duty);  ///  设占空比值，0-100
void BSP_Set_TIM2_CHB_Duty(uint16_t Duty);  ///  设占空比值，0-100
void BSP_Set_TIM3_CH0A_Duty(uint16_t Duty);  ///  设占空比值，0-100
void BSP_Set_TIM3_CH0B_Duty(uint16_t Duty);  ///  设占空比值，0-100
void BSP_Set_TIM3_CH1A_Duty(uint16_t Duty);  ///  设占空比值，0-100
void BSP_Set_TIM3_CH1B_Duty(uint16_t Duty);  ///  设占空比值，0-100
void BSP_Set_TIM5_CHA_Duty(uint16_t Duty);  ///  设占空比值，0-100
void BSP_Set_TIM5_CHB_Duty(uint16_t Duty);  ///  设占空比值，0-100

void BSP_ADC_GPIO_Init(void);
///  void BSP_ADC_Init(void);  ///  由于没看懂其采样过程所以这里移植充电器的采样流程

void BSP_GPIO_Init(void);

void BSP_Flash_Init(void);
void BSP_Flash_Erase_Sector_User(void);
void BSP_Flash_Write_HalfWord(uint8_t Num, uint16_t Data);
uint16_t BSP_Flash_Read_HalfWord(uint8_t Num);
#endif


///  先init，后gpio。。。呃好像没差，就这样吧
/////////////////////////////////////////
void BSP_SYS_Test(void);



#endif

