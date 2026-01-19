 /*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: Timer.h
************************************************************************************************
*   Project/Product @:
*   Title           @:
*   Author          @: zhongliang.Yang
************************************************************************************************
*   Description     @:
*
************************************************************************************************
*   Limitations     @: None
*
************************************************************************************************
*
************************************************************************************************
*   Revision History:
* 
*   Version     Date          Initials           CR#         Descriptions
*   --------    -----------   ----------------   --------    -----------------------
*   1.0         2018/05/29    zhongliang.yang    N/A         Original
*   1.1         xxxx/xx/xx    xxxxx              N/A         xxxxxxxx
*
************************************************************************************************
* END_FILE_HDR*/

#ifndef TIMER_H
#define TIMER_H


#include "BaseComm.h"

#include "lpTmr1.h"


typedef void (*	TIM_PollingCallBack)(void);
extern uint8 Tmr10msFlag;


/*function declaration */
extern void TIM_Init(void);  
extern void TIM_Polling(TIM_PollingCallBack pCallBack);
extern uint32 TIM_TimerCountGet(void);
extern void TIM_DeInit(void);
extern void TIM_SleepInit(void);

#endif/* TIMER_H */




