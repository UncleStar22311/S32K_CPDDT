/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: PduR.h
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

#ifndef _PduR_h_
#define _PduR_h_

#include "PduR_Types.h"

/*********************************************************************************************************************/
/* Module Identificatiion                                                                                            */
/*********************************************************************************************************************/
#define UDS_PHYSICAL_ON_CAN_Rx   0
#define UDS_FUNCTIONAL_ON_CAN_Rx 1

#define PduR_NumOfCOMTxObj       COM_TXIPDUNUM
#define PduR_NumOfCanIfRxObj     1
#define PduR_NumOfCanTpRxSDU     CANTP_NUM_RX_SDUS

#define PDUR_NULL   ((void*)0)
typedef uint16  PduR_PathIndex;


extern void PduR_Init(const PduR_PBConfigType* ConfigPtr);


/*COM Tx(CANIf CanTP £¬ LINIf LINTP £¬FrIf FrTP)*/
extern const PduRRoutingTableIndexType  PduRComRoutingTableIndex[];
/*DCM Tx*/
extern const PduRRoutingTableIndexType  PduRDcmRoutingTableIndex[];
/* CanIf RX*/
extern const PduRRoutingTableIndexType  PduRCanIfRoutingTableIndex[];

/*CANTP RX*/
extern const PduRRoutingTableIndexType  PduRCanTpRoutingTableIndex[];


/*SRC DEST*/
extern const PduRSrcPdu_Type   PduRSrcPduHandles[];
extern const PduRDestPdu_Type  PduRDestPduHandles[];


#endif /*_PduR_h_ */
