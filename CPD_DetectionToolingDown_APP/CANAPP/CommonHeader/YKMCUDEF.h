/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: YKMCUDEF.h
************************************************************************************************
*   Project/Product @: Common
*   Title           @: YKMCUDEF.h
*   Author          @: zhongliang.Yang 
************************************************************************************************
*   Description     @: YK Company's Common MCU Driver Define header file 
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
#ifndef YKMCUDEF_H
#define YKMCUDEF_H

#include "interrupt_manager.h"


#define YKEnableInterrupts()\
do{\
INT_SYS_EnableIRQGlobal();\
}while(0u)
#define YKDisableInterrupts()\
do{\
INT_SYS_DisableIRQGlobal();\
}while(0u)


#define YK_FEED_COP()   WDOG_DRV_Trigger(0);

#define YK_DISABLE_COP()\
{\
/* Please fill the mcu disable cop operation*/\
}

#define YK_ENABLE_COP()\
{\
/* Please fill the mcu enable cop operation*/\
}

#define YK_ENABLE_COP_X(ParaCOPTmr)\
{\
/* Please fill the mcu enable cop operation by special timer*/\
}

#define YK_SOFT_RESET()\
{\
/* Please fill the software reset operation*/\
}

#endif
