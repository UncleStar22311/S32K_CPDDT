
#ifndef LINIF_H
#define LINIF_H

/*******************************************************************************
*   Includes 
*******************************************************************************/
#include "Lin.h"
#include "LinIf_Cfg.h"
#include "LinIf_Cbk.h"

/*******************************************************************************
*   Typedef AutoSar standard LinIf Type
*******************************************************************************/
/*LINIF197: */
typedef uint8   LinIf_SchHandleType;
#if(LINIF_COM_SUPPORTED == STD_OFF)
typedef uint16  Lin_SignalIdType;
#endif

#if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
/*LINIF531:*/
typedef enum
{
    LINIF_TRCV_MODE_NORMAL,
    LINIF_TRCV_MODE_STANDBY,
    LINIF_TRCV_MODE_SLEEP
}LinIf_TrcvModeType;

/*LINIF532:*/
typedef enum
{
    LINIF_TRCV_WU_ERROR,
    LINIF_TRCV_WU_NOT_SUPPORTED,
    LINIF_TRCV_WU_BY_BUS,
    LINIF_TRCV_WU_INTERNALLY,
    LINIF_TRCV_WU_RESET,
    LINIF_TRCV_WU_POWER_ON 
}LinIf_TrcvWakeupReasonType ;

/*LINIF533:*/
typedef enum
{
    LINIF_TRCV_WU_ENABLE,
    LINIF_TRCV_WU_DISABLED,
    LINIF_TRCV_WU_CLEAR
}LinIf_TrcvWakeupModeType ;
#endif

/* config type */
typedef enum
{
    START_FROM_BEGINNING = 0,
    CONTINUE_AT_IT_POINT = 1
}LinIf_ResumePositionType ;

typedef enum
{
    RUN_CONTINUOUS,
    RUN_ONCE  
}LinIf_RunModeType ;

#define LinIf_ChecksumType Lin_FrameCsModelType

typedef enum
{
    ASSIGN,
    ASSIGN_FRAME_ID_RANGE,
    ASSIGN_NAD,
    CONDITIONAL,
    #if(STD_ON == LINIF_EVENT_TRIGGER_FRAME_SUPPORTED)
    EVENT_TRIGGERED,
    #endif
    FREE,
    MRF,
    SAVE_CONFIGURATION ,
    #if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
    SPORADIC,
    #endif
    SRF,
    UNASSIGN,
    UNCONDITIONAL
}LinIf_FrameType;

#if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
/* sub fames config type */
typedef struct
{
    uint8 LinIfFramePriority ;
    PduIdType LinIfSubstitutionFrameRef ;
}LinIf_SubstitutionFramesType;
#endif

/* PDU direction type */
typedef enum
{
    INTERNAL_PDU,
    RX_PDU,
    #if(STD_ON == LINIF_SLAVETOSLAVE_SUPPORTED)
    SLAVETOSLAVE_PDU,
    #endif
    TX_PDU
}LinIf_PduDirectionType;

#if(STD_ON == LINIF_FIXED_SDU_SUPPORTED)
/* fix frame data config type */
typedef struct
{
    uint8 LinIfFixedFrameSduBytePos ;
    uint8 LinIfFixedFrameSduByteVal ;
}LinIf_FixedFrameSduType;
#endif

/* schedule entry type */
typedef struct
{
    uint8 LinIfDelay;
    uint8 LinIfCollisionResolvingRef;     /* use a table index */
    PduIdType LinIfFrameRef;
}LinIf_EntryType;


/* Linif ch sub state */
typedef enum
{
    CHANNEL_UNINIT,
    CHANNEL_OPERATIONAL,
    CHANNEL_SLEEP
}LinIf_ChSubStateType ;

/* Callback function pointer typedef */
typedef P2FUNC(void, TYPEDEF, LinIf_RxIndicationType)
(
    PduIdType id, 
    P2VAR(PduInfoType, AUTOMATIC, LINIF_APPL_DATA) buffer
);

typedef P2FUNC(void, TYPEDEF, LinIf_TxConfirmationType)
(
    PduIdType LinTxPduId
);

typedef P2FUNC(void, TYPEDEF, LinIf_ErrorIndicationType)
(
    PduIdType LinPduId, 
    Lin_StatusType status
);

typedef P2FUNC(void, TYPEDEF, LinIf_GotoSleepConfirmationType)
(
    NetworkHandleType Channel,
    boolean success
);

typedef P2FUNC(void, TYPEDEF, LinIf_ScheduleRequestConfirmationType)
(
    NetworkHandleType Channel
);

typedef P2FUNC(void, TYPEDEF, LinIf_WakeUpConfirmationType)
(
    NetworkHandleType Channel,
    boolean success
);

typedef P2FUNC(void, TYPEDEF, LinIf_TriggerTransmitType)
(
    PduIdType LinTxPduId,
    P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC)  LinSduPtr
);

/*******************************************************************************
*   Macro define 
*******************************************************************************/
#define LINIF_NULL                 ((void *) 0)

#define LINIF_CLASSIC              LIN_CLASSIC_CS
#define LINIF_ENHANCED             LIN_ENHANCED_CS

#define LINIF_UNINIT               (0)
#define LINIF_INIT                 (1)

/* the following 2 macros are used when Sleep frame is send */
/* uint == ms */
#define LINIF_SLEEP_SLOTMAXTIME    ((uint8)(50/LINIF_TIME_BASE)) 
#define LINIF_SLEEP_FRAMEMAXTIME   ((uint8)(40/LINIF_TIME_BASE))

#define LINIF_NO_SLEEP_REQ         (0)
#define LINIF_INIT_SLEEP_REQ       (1)
#define LINIF_WAIT_SLEEP_STATUS    (2)

/*******************************************************************************
*  Global Function Declaration   
*******************************************************************************/
#define LINIF_START_SEC_PUBLIC_CODE
#include "MemMap.h"

extern FUNC(void, LINIF_PUBLIC_CODE) LinIf_Init
(
    P2CONST(void, AUTOMATIC, LINIF_CONFIG_CONST) ConfigPtr
);

#if( LINIF_VERSION_INFO_API == STD_ON )
extern FUNC(void, LINIF_PUBLIC_CODE) LinIf_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, LINIF_APPL_DATA) versioninfo
);
#endif

#if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
extern FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_Transmit
(
    PduIdType LinTxPduId, 
    P2CONST(PduInfoType, AUTOMATIC, LINIF_APPL_DATA) PduInfoPtr
);
#endif

extern FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_ScheduleRequest
(
    NetworkHandleType Channel,
    LinIf_SchHandleType Schedule
);

extern FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_GotoSleep
( 
    NetworkHandleType Channel 
);

extern FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_WakeUp
(
    NetworkHandleType Channel 
);

#if (LINIF_CANCEL_TRANSMIT_SUPPORTED == STD_ON)
extern FUNC(Std_ReturnType, LINIF_PUBLIC_CODE)  LinIf_CancelTransmit
(
    PduIdType LinTxPduId 
);
#endif

extern FUNC(void, LINIF_PUBLIC_CODE)   LinIf_MainFunction(void);

#if(LINIF_COM_SUPPORTED == STD_OFF)
extern FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_SendSignal
(
    Lin_SignalIdType LinTxSignalId,
    const void  *SignalDataPtr
);
extern FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_ReceiveSignal
(
    Lin_SignalIdType LinRxSignalId, 
    void *SignalDataPtr
);
#endif

#define LINIF_STOP_SEC_PUBLIC_CODE
#include "MemMap.h"

/*******************************************************************************
*  Config Data Declaration   
*******************************************************************************/
#define LINIF_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

/*******************************************************************************
* PRQA S 3684   MISRA-C:2004 Rule 8.12
* The following arrays are configurable parameters, they are declared without 
* any size to ensure that users can config these parameters even in lib code. 
* This part of code is verified manually and has no impact.
*******************************************************************************/
extern CONST(uint8, LINIF_CONFIG_CONST) LinIf_Sch_Num;
extern CONST(uint8, LINIF_CONFIG_CONST) LinIf_Frame_Num;
extern CONST(uint8, LINIF_CONFIG_CONST) LinIf_StartupState[]; 

#if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
extern P2CONST(PduIdType, LINIF_CONFIG_CONST, LINIF_CONFIG_CONST) 
                                                     LinIf_SubstitutionFrames[];
extern CONST(uint8, LINIF_CONFIG_CONST) LinIf_SubstitutionFramesNum[];
#endif

#if(STD_ON == LINIF_FIXED_SDU_SUPPORTED)
extern P2CONST(LinIf_FixedFrameSduType, LINIF_CONFIG_CONST, LINIF_CONFIG_CONST) 
                                                          LinIf_FixedFrameSdu[];
#endif

extern CONST(LinIf_FrameType, LINIF_CONFIG_CONST) LinIf_FrameTypeConfig[];
extern CONST(LinIf_PduDirectionType, LINIF_CONFIG_CONST) LinIf_PduDirection[];
extern CONST(Lin_PduType, LINIF_CONFIG_CONST) LinIf_Pdu[];
extern CONST(uint8, LINIF_CONFIG_CONST) LinIf_MaxFrameTime[];

extern CONST(LinIf_ResumePositionType, LINIF_CONFIG_CONST) 
                                                         LinIf_ResumePosition[];
extern CONST(LinIf_RunModeType, LINIF_CONFIG_CONST) LinIf_RunMode[];
extern P2CONST(LinIf_EntryType, LINIF_CONFIG_CONST, LINIF_CONFIG_CONST) 
                                                                  LinIf_Entry[];
extern CONST(uint8, LINIF_CONFIG_CONST) Linif_TableEntryNum[];

#if(LinIfGotoSleepConfirmationUL != LINIF_NO_CALLBACK)
extern CONST(LinIf_GotoSleepConfirmationType, LINIF_CONFIG_CONST) 
                                                     LinIfGotoSleepConfirmation;
#endif

#if(LinIfScheduleRequestConfirmationUL != LINIF_NO_CALLBACK)
extern CONST(LinIf_ScheduleRequestConfirmationType, LINIF_CONFIG_CONST) 
                                               LinIfScheduleRequestConfirmation; 
#endif

#if(LinIfWakeUpConfirmationUL != LINIF_NO_CALLBACK)
extern CONST(LinIf_WakeUpConfirmationType, LINIF_CONFIG_CONST) 
                                                        LinIfWakeUpConfirmation;
#endif

#if(LinIfTriggerTransmitUL != LINIF_NO_CALLBACK)
extern CONST(LinIf_TriggerTransmitType, LINIF_CONFIG_CONST) 
                                                           LinIfTriggerTransmit;  
#endif

#if(LinIfUserTxUL != LINIF_NO_CALLBACK)
extern CONST(LinIf_TxConfirmationType, LINIF_CONFIG_CONST) 
                                                          LinIfTxConfirmationUL;
#endif

#if(LinIfUserRxIndicationUL != LINIF_NO_CALLBACK)
extern CONST(LinIf_RxIndicationType, LINIF_CONFIG_CONST)    LinIfRxIndicationUL;
#endif

#if(LinIfErrorIndicationUL != LINIF_NO_CALLBACK)
extern CONST(LinIf_ErrorIndicationType, LINIF_CONFIG_CONST) 
                                                   LinIf_ErrorIndicatioCallback;
#endif
                                                   
                                                  

#define LINIF_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

/*******************************************************************************
*  varaibles used in LinIf.c   
*******************************************************************************/
#define LINIF_START_SEC_VAR_UNSPECIFIED
#include "MemMap.h"

extern VAR(uint8, LIN_PRIVATE_DATA)  LinIf_EntryIndex[];
 
#if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
extern VAR(uint8, LIN_PRIVATE_DATA)  LinIf_SporadicFrameFlag[];
#endif

#define LINIF_STOP_SEC_VAR_UNSPECIFIED
#include "MemMap.h"

#endif/* LINIF_H */
