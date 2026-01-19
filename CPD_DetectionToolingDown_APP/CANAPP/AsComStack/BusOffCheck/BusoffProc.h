/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: BusoffProc.h
************************************************************************************************
*   Project/Product @: 
*   Title           @: 
*   Author          @: 
************************************************************************************************
*   Description     @: 
*
************************************************************************************************
*   Limitations     @: 
*
************************************************************************************************
*
************************************************************************************************
*   Revision History:
* 
*    Version    Date          Initials       CR#             Descriptions
*   ---------   ----------    -------------  ----------    ---------------
*   1.0         2012/04/03    ziliang.zhang   N/A            Original 
*   1.1         xxxx/xx/xx      xxxxx         N/A            xxxxxxxx 
*     
************************************************************************************************
* END_FILE_HDR*/

#ifndef _BUSOFFPROC_H_
#define _BUSOFFPROC_H_

/*declaration range definition*/
#ifdef _BUSOFFPROC_C_  
#define BUSOFFPROC_EXT 
#else 
#define BUSOFFPROC_EXT extern 
#endif


#include "BaseComm.h"

#define    BOFF_NO_RECOVERY                     (0U)
#define    BOFF_FAST_RECOVERY                   (1U)
#define    BOFF_SLOW_RECOVERY                   (2U)

#define    BOFF_MODE_AFTER_SLOWRE_COVERY        BOFF_SLOW_RECOVERY

#define    BOFF_RECOVERY_PERIOD                 (10U)
#define    BOFF_FAST_RECOVERY_TIMER             (100U)  /**Unit : ms****/
#define    BOFF_SLOW_RECOVERY_TIMER             (1000U) /**Unit : ms****/
#define    BOFF_FAST_RECOVERY_NUM_CNT           (5U)
#define    BOFF_SLOW_RECOVERY_NUM_CNT           (10U)


extern uint8 gNmBusoffFlag;
extern uint8 gNmBusOffConfirmFlag;
extern uint8 gBoff_CanTxAppFlag ;
extern uint8 gBoff_CanRxAppFlag ;


BUSOFFPROC_EXT void  BusOffInit(void);
BUSOFFPROC_EXT void  BusOffRel_TxConfirm(PduIdType CanUserTxPduId);
BUSOFFPROC_EXT void  Can_BusOffISR(uint8 ChannelHandle);
BUSOFFPROC_EXT void  BusOffProcFun(const uint8 channel) ;

#endif
