

#ifndef _J1939TP_CFG_H_
#define _J1939TP_CFG_H_
/*******************************************************************************
*  Includes
*******************************************************************************/
#include "J1939Tp_Types.h"
#include "CanIf.h"

/*******************************************************************************
 
*  Macros
*******************************************************************************/
#define J1939TP_MAIN_FUNCTION_PERIOD           10u 
/******** J1939TP Timer ********/
#define J1939TP_TXINTERVAL                     (uint32)90 /****Timer < TR-TXinternal: TxNext BAMDT***/
#define J1939TP_TR_TIMER                       (uint32)100 //50~200ms
#define J1939TP_Th_TIMER                       (uint32)500
#define J1939TP_T1_TIMER                       (uint32)750
#define J1939TP_T2_TIMER                       (uint32)1250
#define J1939TP_T3_TIMER                       (uint32)1250
#define J1939TP_T4_TIMER                       (uint32)1050
/* Used in CMDT during transmission */
#define J1939TP_MAX_PACKETS_PER_BLOCK          255u
/* Used in CMDT during reception */
#define J1939TP_PACKETS_PER_BLOCK              255u
#define J1939TP_UNUSEDBYTE                     0xFF
#define J1939TP_FORMAT_LIB
#define J1939TP_RXCOMPGN_MAXDATALENGTH         255u
/*Start*/                

#define J1939TP_CHANNELS                       1u
/*End*/
 
#define J1939TP_TXPGNNUM                       1u
#define J1939TP_RXPGNNUM                       0u
#define J1939TP_TXOBJTNUM                      3u
#define J1939TP_RXOBJTNUM                      0u/**/

#define J1939TP_VERSION_INFO_API               STD_ON
#define J1939TP_ENABLE_FILLEDUNUSED

#define J1939TP_BAM_ENABLE
#define J1939TP_CMDT_ENABLE

#define J1939TP_RX_ENABLE
#define J1939TP_BAM_RXENABLE //for broadcast
#define J1939TP_CMDT_RXENABLE //for connect manage

#define J1939TP_TX_ENABLE
#define J1939TP_BAM_TXENABLE //for broadcast
#define J1939TP_CMDT_TXENABLE //for connect manage


extern CONST(J1939Tp_ConfigType, J1939TP_CONST) J1939Tp_Configure;


#ifndef J1939TP_FORMAT_SOURCE
/*Start*/
/*******************************************************************************
*  Global Variables (Scope: Local)
*******************************************************************************/  
extern VAR(J1939TpState , J1939TP_VAR) gJ1939TpState[J1939TP_CHANNELS];
extern VAR(uint8 , J1939TP_VAR) J1939TpBuffer[J1939TP_CHANNELS][8];
extern VAR(uint8 , J1939TP_VAR) J1939TpTotalNumOfPackege[J1939TP_CHANNELS];

extern VAR(PduLengthType , J1939TP_VAR) J1939TpLengthRemained[J1939TP_CHANNELS];
extern VAR(PduLengthType , J1939TP_VAR) J1939TpTotalLength[J1939TP_CHANNELS];

extern VAR(uint8 , J1939TP_VAR) J1939TpSN[J1939TP_CHANNELS];
 
#ifdef J1939TP_CMDT_RXENABLE
extern VAR(uint16 , J1939TP_VAR) gTotalLength[J1939TP_CHANNELS];
#endif

extern VAR(PduIdType , J1939TP_VAR) gCurrentPgnId[J1939TP_CHANNELS];
extern VAR(PduIdType , J1939TP_VAR)    gCurrentChannelId;


extern VAR(uint8 , J1939TP_VAR) J1939TpMaxNumOfPackRx[J1939TP_CHANNELS];
extern VAR(uint8 , J1939TP_VAR) J1939TpNextNumOfPackRx[J1939TP_CHANNELS];
extern VAR(uint8 , J1939TP_VAR) J1939TpBlockPackRemained[J1939TP_CHANNELS];
extern VAR(uint8 , J1939TP_VAR) J1939TpMaxPackPerBlock[J1939TP_CHANNELS];
extern VAR(uint8 , J1939TP_VAR) J1939TpNextNumOfPackTx[J1939TP_CHANNELS];
extern VAR(uint16 , J1939TP_VAR) J1939TpAbortReason[J1939TP_CHANNELS];

extern VAR(uint16 , J1939TP_VAR)   J1939Tp_TxTimeOutTime[J1939TP_CHANNELS];
extern VAR(uint8 , J1939TP_VAR)    J1939Tp_ChannelSendingFlag[J1939TP_CHANNELS];
#endif
/*End*/


extern CONST(J1939Tp_RxPgnMapType, J1939TP_CONST) J1939Tp_RxPgnMap[J1939TP_RXOBJTNUM];

extern  CONST(J1939Tp_RxPgnType, J1939TP_CONST) J1939Tp_RxPgnTable[J1939TP_RXPGNNUM];
#define J1939Tp_FrameIndication(rxSduIdx,length,bufferSizePtr)     J1939Tp_Configure.RxStartFunction(rxSduIdx,length,bufferSizePtr)   
#define J1939Tp_CopyRxData(rxSduIdx,pduInfo,bufferSizePtr)         J1939Tp_Configure.CopyRxDataFunction(rxSduIdx,pduInfo,bufferSizePtr)
#define J1939Tp_NUSDataIndication(rxSduIdx,canTpErrorCode)         J1939Tp_Configure.RxIndicationFunction(rxSduIdx,canTpErrorCode) 

#define J1939Tp_CanTransmit(txSduIdx,pduInfo)                      J1939Tp_Configure.TransmitFunction(txSduIdx,pduInfo)

extern  CONST(J1939Tp_TxPgnType, J1939TP_CONST) J1939Tp_TxPgnTable[J1939TP_TXPGNNUM];
#define J1939Tp_CopyTxData(txSduIdx,pduInfo,retry,bufferSizePtr)   J1939Tp_Configure.CopyTxDataFunction(txSduIdx,pduInfo,retry,bufferSizePtr)
#define J1939Tp_NUSDataConfirm(txSduIdx,canTpErrorCode)            J1939Tp_Configure.TxConfirmationFunction(txSduIdx,canTpErrorCode) 

extern  CONST(J1939Tp_ChannelConfigType, J1939TP_CONST) J1939Tp_ChannelConfig[J1939TP_CHANNELS];

FUNC(BufReq_ReturnType, J1939TP_CODE) PduR_J1939TpStartOfReception
(
    PduIdType Id,
    PduLengthType TpSduLength,
    P2VAR(PduLengthType, AUTOMATIC, AUTOMATIC) bufferSizePtr
);
#endif
