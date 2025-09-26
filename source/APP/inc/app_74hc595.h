#ifndef APP_74HC595_H
#define APP_74HC595_H

#include "app.h"
#include "bsp.h"





 

#define HC595_SHCP_Low()      (M0P_GPIO->P2OUT_f.P23 = 0)
#define HC595_SHCP_High()     (M0P_GPIO->P2OUT_f.P23 = 1)
#define HC595_STCP_Low()      (M0P_GPIO->P2OUT_f.P26 = 0)
#define HC595_STCP_High()     (M0P_GPIO->P2OUT_f.P26 = 1)
#define HC595_Data_Low()      (M0P_GPIO->P2OUT_f.P25 = 0)
#define HC595_Data_High()     (M0P_GPIO->P2OUT_f.P25 = 1)

#define HC595_SRCLR_Low()      (M0P_GPIO->P2OUT_f.P24 = 0)
#define HC595_SRCLR_High()     (M0P_GPIO->P2OUT_f.P24 = 1)
 
///  这这样写的问题在于每次都在执行判断，影响速度。。。
#define HC595_SET(x)      (x)? (M0P_GPIO->P2OUT_f.P26 = 1):(M0P_GPIO->P2OUT_f.P26 =0)
 
void HC595_GPIO_Config(void);
void HC595_Send_Byte(uint8_t byte);
void HC595_CS(void);
void HC595_Send_Multi_Byte(uint8_t *data, uint16_t len);
void HC595_Delay(uint16_t t);

#endif