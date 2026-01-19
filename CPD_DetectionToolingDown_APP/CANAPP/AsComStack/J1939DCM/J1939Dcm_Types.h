

#ifndef _J1939DCM_TYPES_H_
#define _J1939DCM_TYPES_H_

#include  "ComStack_Types.h"

#define J1939DCM_VENDOR_ID             (uint16)(0xFFFFu)  /* Supplier ID */
#define J1939DCM_MODULE_ID             (uint16)(0x0025u)  /* J1939Tp Moudle ID */
/* J1939tTp Component release Version */
#define J1939DCM_SW_MAJOR_VERSION      (uint8)(0x01u)
#define J1939DCM_SW_MINOR_VERSION      (uint8)(0x00u)
#define J1939DCM_SW_PATCH_VERSION      (uint8)(0x00u)

typedef enum
{
    J1939DCM_DMNOTREQ = 0,
    J1939DCM_DMREQGLOBAL = 1,
    J1939DCM_DMREQSPEC = 2
}J1939Dcm_DmReqType;

typedef enum
{
    J1939DM_TXIDLE = 0,
    J1939DM_TXGLOBAL = 1,
    J1939DM_TXSPEC = 2
}J1939Dcm_DmTxCmdType;

typedef enum
{
    J1939DCM_STATE_ONLINE = 0,
    J1939DCM_STATE_OFFLINE = 1
} J1939Dcm_StateType;

typedef struct
{
    uint8 J1939DcmChannelNum;
    J1939Dcm_StateType InitState;

} J1939Dcm_ConfigType;

typedef uint16 J1939DcmLampStatusType;
 
typedef struct
{
    J1939DcmLampStatusType  LightStatus;
    uint32 DTC[20];
} J1939Dcm_DM01msgType;


typedef uint8 (*J1939DcmSetDTCFilterType)
(
    uint8 DTCStatusFilter,
    uint8 DTCKind,
    uint8 NodeAddress,
    uint16* LampStatus
);

//typedef enum
//{
//    J1939RM_ACK_POSITIVE = 0,         /*Positive Acknowledgement (0)*/
//    J1939RM_ACK_NEGATIVE = 1,         /*Negative Acknowledgement (1)*/
//    J1939RM_ACK_ACCESS_DENIED = 2,    /*Access Denied (2)*/
//    J1939RM_ACK_CANNOT_RESPOND = 3    /*Cannot Respond (3)*/
//}J1939Rm_AckCode;
//
//typedef Std_ReturnType (*J1939Rm_SendAck)
//(
//    uint8 userId,
//    NetworkHandleType channel,
//    uint32 ackPgn,
//    J1939Rm_AckCode ackCode,
//    uint8 ackAddress,
//    uint8 priority
//);
//
//typedef enum
//{
//    J1939Dcm_ACK_POSITIVE = 0,         /*Positive Acknowledgement (0)*/
//    J1939Dcm_ACK_NEGATIVE = 1,         /*Negative Acknowledgement (1)*/
//    J1939Dcm_ACK_ACCESS_DENIED = 2,    /*Access Denied (2)*/
//    J1939Dcm_ACK_CANNOT_RESPOND = 3    /*Cannot Respond (3)*/
//}J1939Dcm_AckCode;
//
//typedef Std_ReturnType (*J1939Dcm_SendAck)
//(
//    uint8 userId,
//    NetworkHandleType channel,
//    uint32 ackPgn,
//    J1939Dcm_AckCode ackCode,
//    uint8 ackAddress,
//    uint8 priority
//);


typedef uint8 (*J1939DcmGetNextFilteredDTCType)
(
    uint32* J1939DTC,
    uint8* OccurenceCounter
);

typedef Std_ReturnType (*J1939DcmDMReqHandleType)
(
    void
);

typedef uint32 J1939Dcm_PgnType;


typedef struct
{
    J1939Dcm_PgnType J1939Dcm_Pgn;
    J1939DcmDMReqHandleType J1939DcmDMReqHandle;
    uint32 J1939DcmBordCastPeriod;
    J1939DcmDMReqHandleType J1939DcmDMTrigerHandle;
} J1939Dcm_DmReqManageType;

typedef struct
{
    uint8 DmTxGlobalPduId;
    uint8 DmTxSpecPduId;
} J1939Dcm_DmTxPduIdType;

#endif



