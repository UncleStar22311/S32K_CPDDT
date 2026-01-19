/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: CanTp_Cbk.h
************************************************************************************************
*   Project/Product @: CANTP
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


#ifndef _CANTP_CBK_H_
#define _CANTP_CBK_H_

#include "BaseComm.h"
/*******************************************************************************
* Prototypes of export functions
*******************************************************************************/
#define CANTP_START_SEC_PUBLIC_CODE
#include "MemMap.h"

extern FUNC(void,CANTP_PUBLIC_CODE) CanTp_RxIndication
(
    PduIdType CanTpRxPduId, 
    P2CONST(PduInfoType,AUTOMATIC,CANTP_CONST)pCanTpRxPduPtr
);

extern FUNC(void,CANTP_PUBLIC_CODE) CanTp_TxConfirmation
(
    PduIdType CanTpTxPduId
);
#define CANTP_STOP_SEC_PUBLIC_CODE
#include "MemMap.h"


#endif
/* ifndef _CANTP_CBK_H_ */

/*******************************************************************************
 *  END OF FILE: CanTp_Cbk.
 ******************************************************************************/ 

