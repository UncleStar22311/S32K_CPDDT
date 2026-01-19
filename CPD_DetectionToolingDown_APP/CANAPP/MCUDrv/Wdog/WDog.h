 /*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: watchdog.h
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

#ifndef WDOG_H
#define WDOG_H

#include "BaseComm.h"
#include "WDog.h"

#define EXTERN_WDOG_DISABLE     0
/*Function declaration */
extern void WDog_Init(void);
extern void WDog_ResetMCU(void);
extern void WDog_Feed(void);
extern void WDog_DeInit(void);
extern void WDog_Disable (void);
#endif




