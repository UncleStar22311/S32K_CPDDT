/*! 
*  \file hmi_driver.h
*  \brief 定时器中断
*  \version 1.0
*  \date 2012-2018
*  \copyright 广州大彩光电科技有限公司
*/
#ifndef _ULITITY_H
#define _ULITITY_H


typedef signed char int8;
//typedef unsigned signed char uchar;
typedef short int   int16;
typedef long int    int32;

//类型重定义
typedef unsigned char	uint8;
typedef unsigned short int      uint16;
typedef unsigned long int       uint32;
//#include "hmi_user_uart.h"

//void systicket_init(void);

void delay_ms(uint32 delay);

#endif
