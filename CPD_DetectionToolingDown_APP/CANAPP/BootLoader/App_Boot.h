/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       : App_Boot.h
************************************************************************************************
*   Project/Product : Bootloader
*   Title           : Timer module Header File
*   Author          : zhongliang.Yang 
************************************************************************************************
*   Description     : This file is used to implement the callback function.
*                     
************************************************************************************************
*   Limitations     : None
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

#ifndef __APP_BOOT_H__
#define __APP_BOOT_H__

#include "BaseComm.h"


#define DCM_APPVALIDFLAG_A    0x00008000
#define DCM_APPVALIDFLAG_B	  0x000C4000

#define DCM_REPROGRAMFLAG   0x14000004
#define DCM_RESETFLAG       0x1400000C
#define DCM_SPREPONSFLAG    0x14000000


extern uint8 gsPendingFlag ;
extern uint32 spresponseflag ;

void   Boot_CheckToBoot(void);


#endif /* __APP_BOOT_H__ */
