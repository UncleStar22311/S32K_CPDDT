

#ifndef _J1939DCM_H_
#define _J1939DCM_H_

/* Includes */
/******************************************************************************/
#include "J1939Dcm_Types.h"
#include "J1939Dcm_Cfg.h"
/******************************************************************************
data type definitions
******************************************************************************/
typedef uint16 J1939DcmTimerCntType;
typedef uint16 J1939Dcm_TxStatusType;

typedef enum
{
    BUFF_UNLOCK = 0,
    BUFF_LOCKED = 1
} J1939Dcm_DmBuffLockType;
typedef struct
{
    J1939Dcm_DmBuffLockType DMBuffLock;
    uint8* DMBuff;
} J1939Dcm_DmBuffType;

/******************************************************************************
gloable variables definitions
******************************************************************************/
extern uint8 J1939DcmBAMCtrl ;
extern PduInfoType J1939Dcm_DmInfo;
extern J1939Dcm_DmBuffType J1939Dcm_DmBuff ;
extern J1939Dcm_DmReqType J1939DCM_DMReq[J1939DCM_REQPGNSUPPORTNUM];
extern J1939Dcm_DmReqType J1939DCM_DMCmdReq[J1939DCM_REQCMDSUPPORTNUM];

/*******************************************************************************
function definitions
*******************************************************************************/


extern void J1939Dcm_Init
( 
    const J1939Dcm_ConfigType* configPtr 
);
extern void J1939Dcm_DeInit( void );

#if (STD_ON == J1939DCM_VERSIONAPI)
extern void J1939Dcm_GetVersionInfo
( 
    Std_VersionInfoType * versioninfo 
);
#endif

extern Std_ReturnType J1939Dcm_SetState
( 
    NetworkHandleType channel, 
    uint8 node, 
    J1939Dcm_StateType newState 
);

extern void J1939Dcm_StartBAMHandle( void );
extern void J1939Dcm_StopBAMHandle( void );
extern void J1939Dcm_HoldBAMState(void);

extern void J1939Dcm_MainFunction( void );
#endif



