

#ifndef _J1939Rm_TYPES_H_
#define _J1939Rm_TYPES_H_

#include  "ComStack_Types.h"

typedef enum
{
    J1939Rm_STATE_ONLINE = 0,
    J1939Rm_STATE_OFFLINE = 1
} J1939Rm_StateType;

typedef struct
{
    uint8 J1939RmChannelNum;
    J1939Rm_StateType InitState;

} J1939Rm_ConfigType;

typedef uint32 J1939Rm_PgnType;
typedef enum
{
//    J1939TP_CM, /**Connect Manage*/
//    J1939TP_DT,
    J1939RM_REQPGN,
    J1939RM_CMD /**Command*/
} J1939Rm_PGNType;

typedef struct
{
//  uint8                   Channel;
  J1939Rm_PgnType         Pgn;
} J1939Rm_PgnTableType;

typedef struct
{
  uint8                   Channel;
  uint8                   DirectUnderLayID;
//  J1939Rm_PGNType         PgnType;
  uint8         ReqIDType;
  uint8        PgnIndex;
}J1939Rm_RxPgnMapType;

typedef Std_ReturnType (*J1939RmDMReqHandleType)
(
    void
);

typedef struct
{
    J1939Rm_PgnType J1939Rm_Pgn;
    J1939RmDMReqHandleType J1939RmDMReqHandler;
} J1939Rm_DmReqManageType;

typedef struct
{
    uint8 DmTxGlobalPduId;
    uint8 DmTxSpecPduId;
} J1939Rm_DmTxPduIdType;

typedef enum
{
    J1939RM_ACK_POSITIVE = 0,         /*Positive Acknowledgement (0)*/
    J1939RM_ACK_NEGATIVE = 1,         /*Negative Acknowledgement (1)*/
    J1939RM_ACK_ACCESS_DENIED = 2,    /*Access Denied (2)*/
    J1939RM_ACK_CANNOT_RESPOND = 3    /*Cannot Respond (3)*/
}J1939Rm_AckCode;

typedef struct
{
    uint8 extId1;
    uint8 extId2;
    uint8 extId3;
} J1939Rm_ExtIdInfoType;

typedef struct
{
	J1939Rm_PgnType RxPgn;
	J1939Rm_AckCode RxAckState;
}J1939Rm_RmACKType;

/*
typedef Std_ReturnType (*J1939Rm_SendAck)
(
    uint8 userId,
    NetworkHandleType channel,
    uint32 ackPgn,
	J1939Rm_ExtIdInfoType* extIdInfo,
    J1939Rm_AckCode ackCode,
    uint8 ackAddress,
    uint8 priority,
	boolean broadcast
);
*/






#endif



