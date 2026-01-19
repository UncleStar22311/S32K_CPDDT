/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: PduR_Cfg.h
************************************************************************************************
*   Project/Product @: PduR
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

#ifndef _PduR_Cfg_h_
#define _PduR_Cfg_h_

#include "BaseComm.h"
#include "PduR_Types.h"

#define PDUR_CANIF_SUPPORT          STD_ON
#define PDUR_COM_SUPPORT            STD_ON
#define PDUR_CANTP_SUPPORT          STD_ON
#define PDUR_DCM_SUPPORT            STD_ON
#define PDUR_CANTP_CHANNELS			2


//#define PduRCanTpDcmRxPhy           (1u)
//#define PduRCanTpDcmRxPhy1			(0u)
//#define PduRCanTpDcmRxFun           (3u)
//#define PduRCanTpDcmRxFun1			(2u)
//#define PduRCanTpDcmTxID            (1u)
//#define PduRCanTpDcmTxID1			(0u)
extern uint16 PduRCanTpDcmRxPhy;
extern uint16 PduRCanTpDcmRxFun;
extern uint16 PduRCanTpDcmTxID;

extern const PduR_CanTp_CfgType PduR_CanTp_Cfg[PDUR_CANTP_CHANNELS];

#endif
