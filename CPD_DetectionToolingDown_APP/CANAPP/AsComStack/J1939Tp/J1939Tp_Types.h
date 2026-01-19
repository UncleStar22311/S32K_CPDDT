
#ifndef _J1939TP_TYPES_H_
#define _J1939TP_TYPES_H_

/*******************************************************************************
*  Includes
*******************************************************************************/
#include "ComStack_Types.h"
/*******************************************************************************
*  Macros
*******************************************************************************/
#define J1939TP_BAM                0u
#define J1939TP_CMDT               1u
#define J1939TP_FIXEDLENGHT        0u
#define J1939TP_DYNAMICLENGHT      1u

#define J1939TP_VENDOR_ID             (uint16)(0xFFFFu)  /* Supplier ID */
#define J1939TP_MODULE_ID             (uint16)(0x0025u)  /* J1939Tp Moudle ID */
/* J1939tTp Component release Version */
#define J1939TP_SW_MAJOR_VERSION      (uint8)(0x01u)
#define J1939TP_SW_MINOR_VERSION      (uint8)(0x00u)
#define J1939TP_SW_PATCH_VERSION      (uint8)(0x00u)
/* Autosar release version */
#define J1939TP_AR_MAJOR_VERSION      (uint8)(0x00u)
#define J1939TP_AR_MINOR_VERSION      (uint8)(0x00u)
#define J1939TP_AR_PATCH_VERSION      (uint8)(0x00u)

/*******************************************************************************
*  Typedef
*******************************************************************************/  
#define J1939TP_PGNID_TYPE           uint8
#define J1939TP_PGN_TYPE             uint32
#define J1939TP_BOOLEAN              boolean
#define J1939TP_UINT16               uint16
#define J1939TP_NULL                 ((void *) 0)

typedef P2FUNC(BufReq_ReturnType, TYPEDEF, J1939Tp_RxStartFunctionType)
(
    PduIdType Id,
    PduLengthType TpSduLength,
    P2VAR(PduLengthType, AUTOMATIC, AUTOMATIC) bufferSizePtr
);
typedef P2FUNC(BufReq_ReturnType, TYPEDEF, J1939Tp_CopyRxDataFunctionType)
(
    PduIdType Id,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) info,
    P2VAR(PduLengthType, AUTOMATIC, AUTOMATIC) bufferSizePtr
);
typedef P2FUNC(void, TYPEDEF, J1939Tp_RxIndFunctionType)
(
    PduIdType Id,
    NotifResultType Result
);

typedef P2FUNC(Std_ReturnType, TYPEDEF, J1939Tp_TxFunctionType)
( 
    PduIdType CanTxPduId, 
    P2CONST(PduInfoType, AUTOMATIC, CANIF_APPL_DATA) PduInfoPtr
);

typedef P2FUNC(BufReq_ReturnType, TYPEDEF, J1939Tp_CopyTxDataFunctionType)
(
    PduIdType Id,
    P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) info,
    P2VAR(RetryInfoType, AUTOMATIC, AUTOMATIC) retry,
    P2VAR(PduLengthType, AUTOMATIC, AUTOMATIC) availableDataPtr
);
typedef P2FUNC(void, TYPEDEF, J1939Tp_TxConfFunctionType)
(
    PduIdType PduId, 
    NotifResultType Result
);

typedef struct
{
  J1939TP_BOOLEAN         TpType;
  J1939TP_PGNID_TYPE      DirectUnderLayID;
  J1939TP_PGNID_TYPE      Tp_CMUnderLayID;
  J1939TP_PGNID_TYPE      Tp_DTUnderLayID;
  J1939TP_BOOLEAN         LengthType; 
  uint16                  MaxLength;  
  J1939TP_PGN_TYPE        Pgn;
  uint8    Channel;  
  uint8    RxChannel;
}J1939Tp_TxPgnType;

typedef struct
{
  J1939TP_BOOLEAN         TpType;  
  J1939TP_BOOLEAN         LengthType; 
  uint16                  MaxLength;  
  J1939TP_PGN_TYPE        Pgn;
  PduIdType               CmId;
  uint8    Channel;  
  uint8    TxChannel;
}J1939Tp_RxPgnType;

typedef enum         
{
    J1939TP_CM, /**Connect Manage*/
    J1939TP_DT, 
    J1939TP_REQPGN,
    J1939TP_CMD /**Command*/
} J1939Tp_PGNType;

typedef enum
{
  J1939Tp_SPECIFIC = 0,
  J1939Tp_GLOABLE
} J1939TpReqIDType;

typedef struct
{
  uint8                   Channel; 
  J1939TP_PGNID_TYPE      DirectUnderLayID;
}J1939Tp_TxChannelMapType;

typedef struct
{
  uint8                   Channel;
  J1939TP_PGNID_TYPE      DirectUnderLayID;
  J1939Tp_PGNType         PgnType;   
  J1939TpReqIDType        ReqIDType;
  J1939TP_PGN_TYPE        Pgn;
}J1939Tp_RxPgnMapType;

typedef enum 
{
  J1939TP_TX,
  J1939TP_RX
} J1949Tp_DirectType;

typedef struct
{
  J1949Tp_DirectType      Direct; 
  uint16                  Ttimeout;   
}J1939Tp_ChannelConfigType;



typedef struct
{
    uint16 SchedulePeriod;
    uint8  ChannelUsed;
    uint8  MaxPackagePerBlock;
    uint8  PackageNumPerBlock;
    uint8  UnusedByteFilled;
    PduIdType TxPgnNum;
    PduIdType TxObjNum;    
    PduIdType RxPgnNum;
    PduIdType RxObjNum;
    J1939Tp_RxStartFunctionType RxStartFunction;
    J1939Tp_CopyRxDataFunctionType CopyRxDataFunction;
    J1939Tp_RxIndFunctionType RxIndicationFunction;
    J1939Tp_TxFunctionType    TransmitFunction;
    J1939Tp_CopyTxDataFunctionType CopyTxDataFunction;
    J1939Tp_TxConfFunctionType TxConfirmationFunction;
    const J1939Tp_TxPgnType* TxPgnTable;
    const J1939Tp_TxChannelMapType* TxPduIdChannelMap;
    const J1939Tp_RxPgnType* RxPgnTable;
    const J1939Tp_RxPgnMapType* J1939Tp_RxPgnMapTable;
} J1939Tp_ConfigType;
/*******************************************************************************
*  Typedef
*******************************************************************************/                                
typedef struct
{
    boolean Active;
    uint16  StateMachine;
    uint16  Timer;
    boolean TxActive;
    uint8   AbortReason;
} J1939TpState;




#endif
