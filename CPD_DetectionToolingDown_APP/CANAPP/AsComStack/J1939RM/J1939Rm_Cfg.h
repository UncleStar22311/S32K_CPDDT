

#ifndef _J1939Rm_CFG_H_
#define _J1939Rm_CFG_H_
/* Includes */
#include "J1939Tp.h"
#include "J1939Rm_Types.h"
#include "J1939DCM_Cbk.h"


/*Macro define    */
#define J1939Rm_CHANNEL_NUM                                                ((uint8)1u)

/*Pre-processor switch for enabling version info API support.*/
#define J1939Rm_VERSIONAPI                                                 STD_OFF
/*Pre-processor switch for enabling development error detection support*/
#define J1939RmDevErrorDetect                                              STD_OFF

/*Contains the J1939RmChannel parameters.*/
#define J1939RmChannel   
/*Contains the parameters for the support of a logical J1939node (identified by an ECU address)*/
/*Ecu address*/
#define J1939RM_REQNODESA                                                  (0xF9u)

#define J1939RM_NODEADDRESS                                                (0x7Au)

/*request supprot PGN number*/
#define J1939RM_RXPGNNUM                                                   (1u)

#define J1939RM_RXOBJTNUM                                                  (2u)

/*ACK PDU id in CANif layer tx*/
#define J1939Rm_ACKCPDUID                             ((uint8)2u)

#define J1939Rm_CopyRxData(rxSduIdx,pduInfo,bufferSizePtr)                 J1939Dcm_CopyRxData(rxSduIdx,pduInfo,bufferSizePtr)
#define J1939Rm_RequestIndication(node,channel,ReqPgn,SA,DA,Priority)      J1939Dcm_RequestIndication(node,channel,ReqPgn,SA,DA,Priority)

#define J1939Rm_Transmit(PduId,PduIfo)                                     J1939Tp_Transmit(PduId,PduIfo)
#define J1939Rm_CopyTxData(id,info,size)                                   J1939Dcm_CopyRmTxData(id,info,size)
#define J1939Rm_FrameIndication(rxSduIdx,SduLength,bufferSizePtr)          PduR_J1939TpStartOfReception (rxSduIdx,SduLength,bufferSizePtr)


extern CONST(J1939Rm_PgnTableType, J1939TP_CONST) J1939Rm_RxPgnTable[J1939RM_RXPGNNUM];
extern CONST(J1939Rm_RxPgnMapType, J1939TP_CONST) J1939Rm_RxPgnMap[J1939RM_RXOBJTNUM];

#endif



