
/*******************************************************************************
*   Includes 
*******************************************************************************/
#include "LinIf.h"

/*******************************************************************************
*   Local Data Define 
*******************************************************************************/
#define LINIF_START_SEC_VAR_UNSPECIFIED
#include "MemMap.h"
STATIC VAR(uint8, LIN_PRIVATE_DATA) LinIf_Status = LINIF_UNINIT;

#if(LINIF_CHANNEL_NUM > 1)
    /* ScheduleTable handle , also the entry table handle */ 
    STATIC VAR(LinIf_SchHandleType, LIN_PRIVATE_DATA)    
                                            kLinIf_SchHandle[LINIF_CHANNEL_NUM];
    /* ScheduleTable queue,used when request a new table */
    STATIC VAR(LinIf_SchHandleType, LIN_PRIVATE_DATA)   
                                             kLinIf_SchQueue[LINIF_CHANNEL_NUM]; 
    /* ScheduleTable resume,used when return from runonce table */ 
    STATIC VAR(LinIf_SchHandleType, LIN_PRIVATE_DATA)    
                                           kLinIf_SchResumed[LINIF_CHANNEL_NUM];     
    /* Frame handle */
    STATIC VAR(PduIdType, LIN_PRIVATE_DATA) 
                                          kLinIf_FrameHandle[LINIF_CHANNEL_NUM];   
    /* channel timer */
    STATIC VAR(uint8, LIN_PRIVATE_DATA)  kLinIf_TimerCounter[LINIF_CHANNEL_NUM];
    /* slot time register */
    STATIC VAR(uint8, LIN_PRIVATE_DATA)   kLinIf_SlotMaxTime[LINIF_CHANNEL_NUM];    
    /* frame overtime register */
    STATIC VAR(uint8, LIN_PRIVATE_DATA)  kLinIf_FrameMaxTime[LINIF_CHANNEL_NUM]; 
    /* table entry register */
    STATIC P2CONST(LinIf_EntryType, LIN_PRIVATE_DATA, LINIF_CONFIG_CONST)      
                                             kLinIf_TemEntry[LINIF_CHANNEL_NUM];    
    /* sub channel state */
    STATIC VAR(LinIf_ChSubStateType, LIN_PRIVATE_DATA)   
                                           kLinIf_ChSubState[LINIF_CHANNEL_NUM];   
    /* channel sleep request*/
    STATIC VAR(uint8, LIN_PRIVATE_DATA) 
                                   kLinIf_ChSleepRequestFlag[LINIF_CHANNEL_NUM]; 
    /* channel schdele  request*/
    STATIC VAR(uint8, LIN_PRIVATE_DATA) 
                                     kLinIf_ChSchRequestFlag[LINIF_CHANNEL_NUM]; 

    #if(STD_ON == LINIF_EVENT_TRIGGER_FRAME_SUPPORTED) 
    /* event trigger table resolve table */
    STATIC VAR(LinIf_SchHandleType, LIN_PRIVATE_DATA)    
                             kLinIf_TemCollisionResolvingRef[LINIF_CHANNEL_NUM];  
    #endif

    #define  LinIf_SchHandle              kLinIf_SchHandle[Channel]
    #define  LinIf_SchQueue               kLinIf_SchQueue[Channel]
    #define  LinIf_SchResumed             kLinIf_SchResumed[Channel]
    #define  LinIf_FrameHandle            kLinIf_FrameHandle[Channel]
    #define  LinIf_TimerCounter           kLinIf_TimerCounter[Channel]
    #define  LinIf_SlotMaxTime            kLinIf_SlotMaxTime[Channel]
    #define  LinIf_FrameMaxTime           kLinIf_FrameMaxTime[Channel]
    #define  LinIf_TemEntry               kLinIf_TemEntry[Channel]
    #define  LinIf_ChSubState             kLinIf_ChSubState[Channel]
    #define  LinIf_ChSleepRequestFlag     kLinIf_ChSleepRequestFlag[Channel] 
    #define  LinIf_ChSchRequestFlag       kLinIf_ChSchRequestFlag[Channel]
    #if(STD_ON == LINIF_EVENT_TRIGGER_FRAME_SUPPORTED) 
    #define  LinIf_TemCollisionResolvingRef    \
                                        kLinIf_TemCollisionResolvingRef[Channel]
    #endif                                    
       
#else
    STATIC VAR(LinIf_SchHandleType, LIN_PRIVATE_DATA)    LinIf_SchHandle;                                           
    STATIC VAR(LinIf_SchHandleType, LIN_PRIVATE_DATA)    LinIf_SchQueue;                                            
    STATIC VAR(LinIf_SchHandleType, LIN_PRIVATE_DATA)    LinIf_SchResumed;                                                                        
    STATIC VAR(PduIdType, LIN_PRIVATE_DATA)              LinIf_FrameHandle;                                         
    STATIC VAR(uint8, LIN_PRIVATE_DATA)                  LinIf_TimerCounter;                                        
    STATIC VAR(uint8, LIN_PRIVATE_DATA)                  LinIf_SlotMaxTime;                                         
    STATIC VAR(uint8, LIN_PRIVATE_DATA)                  LinIf_FrameMaxTime;                                        
    STATIC P2CONST(LinIf_EntryType, LIN_PRIVATE_DATA, LINIF_CONFIG_CONST)    
                                                                 LinIf_TemEntry;                          
    STATIC VAR(LinIf_ChSubStateType, LIN_PRIVATE_DATA)   LinIf_ChSubState ;                                         
    STATIC VAR(uint8, LIN_PRIVATE_DATA)                LinIf_ChSleepRequestFlag;                                  
    STATIC VAR(uint8, LIN_PRIVATE_DATA)                  LinIf_ChSchRequestFlag;
    #if(STD_ON == LINIF_EVENT_TRIGGER_FRAME_SUPPORTED) 
    STATIC VAR(LinIf_SchHandleType, LIN_PRIVATE_DATA)    
                                                 LinIf_TemCollisionResolvingRef; 
    #endif
#endif

#define LINIF_STOP_SEC_VAR_UNSPECIFIED
#include "MemMap.h"


/*******************************************************************************
*   Local Functions declare
*******************************************************************************/
#define LINIF_START_SEC_PRIVATE_CODE
#include "MemMap.h"

STATIC FUNC(void, LINIF_PRIVATE_CODE) LinIf_ScheduleTableManager
(
    const uint8 Channel
);

STATIC FUNC(void, LINIF_PRIVATE_CODE) LinIf_FrameStatusCheck
(
    const uint8 Channel,
    const Lin_StatusType status
);

#define LINIF_STOP_SEC_PRIVATE_CODE
#include "MemMap.h"

/*******************************************************************************
*   Local Functions define
*******************************************************************************/
#define LINIF_START_SEC_PRIVATE_CODE
#include "MemMap.h"

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_ScheduleTableManager
*
* Description   : The ScheduleTableManager, Internal function ,to handle 
*                 Schedule Table
*
* Inputs        : Channel
*
* Outputs       : None
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
STATIC FUNC(void, LINIF_PRIVATE_CODE) LinIf_ScheduleTableManager
(
    const uint8 Channel
)

{

    
    Lin_PduType    tempdu;
    PduInfoType    temppduinfo;

    /****** SEG4 New Table Switch ******/
    if(STD_ON == LinIf_ChSchRequestFlag)
    {
        LinIf_ChSchRequestFlag = STD_OFF;
        if(LinIf_SchQueue != LinIf_SchHandle)
        {
            LinIf_SchResumed = LinIf_SchHandle;
            /* save last table's entry */
            if(LinIf_ResumePosition[LinIf_SchHandle] == START_FROM_BEGINNING)
            {
                LinIf_EntryIndex[LinIf_SchHandle] = 0;
            }
            else
            {
                if(LinIf_EntryIndex[LinIf_SchHandle] >= 
                                         (Linif_TableEntryNum[LinIf_SchHandle]))
                {
                    LinIf_EntryIndex[LinIf_SchHandle] = 0;
                    if(LinIf_RunMode[LinIf_SchHandle] == RUN_ONCE)
                    {
                        LinIf_SchResumed = 0;
                    }
                }
            }
            /* switch to a new schedule table */
            LinIf_SchHandle = LinIf_SchQueue;
            LinIf_SlotMaxTime  = 0;
            LinIf_FrameMaxTime = 0;
            LinIf_FrameHandle  = 0;
            LinIf_TemEntry     = LINIF_NULL;
            
            #if(LinIfScheduleRequestConfirmationUL != LINIF_NO_CALLBACK)
            /*LinIfScheduleRequestConfirmation*/
            if(LINIF_NULL != LinIfScheduleRequestConfirmation)
            {
                LinIfScheduleRequestConfirmation(Channel);
            }
            #endif
        }
    }
    
    /****** SEG4 END ******/
    
    /****** SEG7 shedule table end, reset or Return to resumed Table ******/
    if(0 != LinIf_SchHandle)
    {
        if(LinIf_EntryIndex[LinIf_SchHandle] >= 
                                         (Linif_TableEntryNum[LinIf_SchHandle]))
        {   
            LinIf_EntryIndex[LinIf_SchHandle] = 0;
            if(LinIf_RunMode[LinIf_SchHandle] == RUN_ONCE)
            {
                /* run once table end,return back to the saved table */
                LinIf_SchHandle = LinIf_SchResumed;
                LinIf_SchQueue  = LinIf_SchResumed;
                LinIf_SchResumed = 0;
            }
        }
    }
    /****** SEG7 END ******/ 
    
    /****** SEG8 handle the current slot ******/  
    if(0 != LinIf_SchHandle)
    {
        /* switch to a new entry table */
        LinIf_TemEntry = LinIf_Entry[LinIf_SchHandle];
        /* get frame information of current slot */
        LinIf_SlotMaxTime = 
                   LinIf_TemEntry[LinIf_EntryIndex[LinIf_SchHandle]].LinIfDelay;
        LinIf_FrameHandle = 
                LinIf_TemEntry[LinIf_EntryIndex[LinIf_SchHandle]].LinIfFrameRef;
        LinIf_FrameMaxTime =  LinIf_MaxFrameTime[LinIf_FrameHandle];

            #if(LinIfTriggerTransmitUL != LINIF_NO_CALLBACK)
            if(LINIF_NULL != LinIfTriggerTransmit)
            {
                temppduinfo.SduLength = LinIf_Pdu[LinIf_FrameHandle].Dl;
                temppduinfo.SduDataPtr = LinIf_Pdu[LinIf_FrameHandle].SduPtr;
                LinIfTriggerTransmit(LinIf_FrameHandle, &temppduinfo);
            }
            #endif
            tempdu.Pid = LinIf_Pdu[LinIf_FrameHandle].Pid;
            tempdu.Cs = LinIf_Pdu[LinIf_FrameHandle].Cs;
            tempdu.Drc = LinIf_Pdu[LinIf_FrameHandle].Drc;
            tempdu.Dl = LinIf_Pdu[LinIf_FrameHandle].Dl;
            tempdu.SduPtr = LinIf_Pdu[LinIf_FrameHandle].SduPtr;
            (void)Lin_SendFrame(Channel, &tempdu);
        /* next entry */
        LinIf_EntryIndex[LinIf_SchHandle]++;
    }
    /****** SEG8 end ******/  
}


/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_FrameStatusCheck
*
* Description   : Internal function,after frame transmit ,check the frame status 
*
* Inputs        : Channel
*
* Outputs       : None
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
/*******************************************************************************
* PRQA S 3206  
* This function will not used the input parameter "Channel" in single channel 
* mode. The parameter "Channel" is only used when the LinIf is configed 
* to use more than 1 channel. 
* Warning: Channel may not used in single channel mode
* This part of code is verified manually and has no impact.
*******************************************************************************/
STATIC FUNC(void, LINIF_PRIVATE_CODE) LinIf_FrameStatusCheck
(
    const uint8 Channel,
    const Lin_StatusType status
)
{
    PduInfoType testPduInfo;
    uint8 errflag = 0;
    uint8 i;
    #if(STD_ON == LINIF_EVENT_TRIGGER_FRAME_SUPPORTED)
    Std_ReturnType tempRet;
    #endif
     
    /****** SEG6 State Read&Process ******/ 
    switch(status)
    {
        case LIN_NOT_OK:
        /* report error */
        break;
        
        case LIN_TX_OK:
        
        #if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
        if(LinIf_FrameTypeConfig[LinIf_FrameHandle] == SPORADIC)
        {
            LinIf_SporadicFrameFlag[LinIf_FrameHandle] = 0;
        }
        #endif
        
        /* Call Tx-Confirmation */
        if(LinIfTxConfirmationUL != LINIF_NULL)
        {
            LinIfTxConfirmationUL(LinIf_FrameHandle);
        }

        break;
    
        case LIN_TX_BUSY:
        /* timeout,report error,*/
        errflag = 1;
        break;
        
        case LIN_TX_HEADER_ERROR:
        /* report error */
        errflag = 1;
        break;
        
        case LIN_TX_ERROR:
        /* report error */
        errflag = 1;
        break;
    
        case LIN_RX_OK:

        /* call rx-confirmation */
        testPduInfo.SduDataPtr = LinIf_Pdu[LinIf_FrameHandle].SduPtr;
        testPduInfo.SduLength = LinIf_Pdu[LinIf_FrameHandle].Dl;
        
        if(LinIfRxIndicationUL != LINIF_NULL)
        {      
            LinIfRxIndicationUL(LinIf_FrameHandle, &testPduInfo);
        }

        break;
    
        case LIN_OPERATIONAL:
        break;
    
        case LIN_RX_BUSY:
        /* timeout,report error, here we should set back lindriver to idle */
        errflag = 1;
        break;

        case LIN_RX_NO_RESPONSE:

        errflag = 1;/* time out */

        /* Event Trigger Frame & slaveToslave do not report this error */
        #if(STD_ON == LINIF_EVENT_TRIGGER_FRAME_SUPPORTED)
        if(LinIf_FrameTypeConfig[LinIf_FrameHandle] == EVENT_TRIGGERED)
        {
            errflag = 0;
            if(LinIfTxConfirmationUL != LINIF_NULL)
            {
                LinIfTxConfirmationUL(LinIf_FrameHandle);
            }
        }
        #endif

        #if(STD_ON == LINIF_SLAVETOSLAVE_SUPPORTED)
        if(LinIf_PduDirection[LinIf_FrameHandle] == SLAVETOSLAVE_PDU)
        {
            errflag = 0;
            if(LinIfTxConfirmationUL != LINIF_NULL)
            {
                LinIfTxConfirmationUL(LinIf_FrameHandle);
            }

        }
        #endif
        
        break;
        
        case LIN_RX_ERROR:

        #if(STD_ON == LINIF_EVENT_TRIGGER_FRAME_SUPPORTED)
        if(LinIf_FrameTypeConfig[LinIf_FrameHandle] == EVENT_TRIGGERED)
        {
            /* switch to error handle table of event trigger frame */
            tempRet = LinIf_ScheduleRequest(Channel, 
                                                LinIf_TemCollisionResolvingRef);
            if(E_NOT_OK == tempRet)
            {
                /* report error */
                errflag = 1;
            }
        } 
        else
        #endif
        {
            /* report error */
            errflag = 1;
        }
        
        break;
    
        case LIN_CH_SLEEP:
        break;
        
        default:
        break;
    }
    
    if(1 == errflag)
    {
        if(LINIF_NULL != LinIf_ErrorIndicatioCallback)
        {
            LinIf_ErrorIndicatioCallback(LinIf_FrameHandle, status);
            
        }
    }
    else
    {
    	for(i=0;i<LinIf_FrameHandle_Num;i++)
        {
            if((status==LIN_RX_OK)&&(LinIf_FrameHandle==i)) 
            {
                LIN_err[i]=0;
                LoseConnectCnt[i]=0;
            } 
            else 
            {
            }
        }
    }
    /****** SEG6 END ******/
}

#define LINIF_STOP_SEC_PRIVATE_CODE
#include "MemMap.h"

/*******************************************************************************
*   Global Function Declaration
*******************************************************************************/
#define LINIF_START_SEC_PUBLIC_CODE
#include "MemMap.h"

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_Init
*
* Description   : Init Lin Interface Module
*
* Inputs        : Config:init parameters
*
* Outputs       : None
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
FUNC(void, LINIF_PUBLIC_CODE) LinIf_Init
(
    P2CONST(void, AUTOMATIC, LINIF_CONFIG_CONST) ConfigPtr
)   
{
    uint8 i;
    #if(LINIF_CHANNEL_NUM > 1)
    uint8 Channel;
    #else
    const uint8 Channel = 0;
    #endif
    
    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    if(LinIf_Status == LINIF_INIT)
    {
    /* report error */
    } 
    else
    {
    #endif
    
        /*******************************************************************
        * PRQA S 3112   MISRA-C:2004 Rule 14.2
        * ConfigPtr will be used in further version code. In this version,  
        * it's just reversed to fulfill the AUTOSAR API. 
        * The "(void)" is to avoid generate warning information. 
        * This part of code is verified manually and has no impact.
        *******************************************************************/
        (void)ConfigPtr;
        #if(LINIF_CHANNEL_NUM > 1)
        for(Channel = 0; Channel < LINIF_CHANNEL_NUM; Channel++)
        {
        #endif
            /* init all internal variables */
            LinIf_ChSubState   = CHANNEL_UNINIT;
            LinIf_SchHandle    = 0;
            LinIf_SchResumed   = 0;
            LinIf_SchQueue     = 0;
            LinIf_FrameHandle  = 0;
            #if(STD_ON == LINIF_EVENT_TRIGGER_FRAME_SUPPORTED) 
            LinIf_TemCollisionResolvingRef = 0;
            #endif
            LinIf_TimerCounter = 0;
            LinIf_SlotMaxTime  = 0;
            LinIf_FrameMaxTime = 0;
            LinIf_TemEntry     = LINIF_NULL;
            if(LINIF_SLEEP == LinIf_StartupState[Channel])
            {
                LinIf_ChSubState = CHANNEL_SLEEP;
                (void)Lin_GoToSleepInternal(Channel);
            }
            else
            {
                LinIf_ChSubState = CHANNEL_OPERATIONAL;
            }
            LinIf_ChSleepRequestFlag = LINIF_NO_SLEEP_REQ;
            LinIf_ChSchRequestFlag = STD_OFF;
        #if(LINIF_CHANNEL_NUM > 1)
        }
        #endif
    
        for(i = 0; i < LinIf_Sch_Num; i++)
        {
            LinIf_EntryIndex[i] = 0;
        }

        #if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
        for(i = 0; i < LinIf_Frame_Num; i++)
        {
            LinIf_SporadicFrameFlag[i] = 0;
        }
        #endif

        LinIf_Status  = LINIF_INIT;
    
    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    }
    #endif   
}
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_GetVersionInfo
*
* Description   : get version Info
*
* Inputs        : versioninfo
*
* Outputs       : None
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
#if( LINIF_VERSION_INFO_API == STD_ON )
FUNC(void, LINIF_PUBLIC_CODE) LinIf_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, LINIF_APPL_DATA) versioninfo
)
{
}
#endif


/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_Transmit
*
* Description   : init a lin frame
*
* Inputs        : LinTxPduId:pdu id 
*                 PduInfoPtr:sdu pointer
*
* Outputs       : the request accept or not
* 
* Limitations   : only init a Spardic frame                 
********************************************************************************
END_FUNCTION_HDR */


#if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_Transmit
(
    PduIdType LinTxPduId, 
    P2CONST(PduInfoType, AUTOMATIC, LINIF_APPL_DATA) PduInfoPtr
)
{
    Std_ReturnType tem = E_OK;

    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    if(LinIf_Status == LINIF_UNINIT)
    {
        tem = E_NOT_OK;
    }
    /*   The Ptr parameter is unused ,so do not consider it
    else if(PduInfoPtr == LINIF_NULL)
    {
        tem = E_NOT_OK;
    } 
    */
    else if(LinTxPduId >= LinIf_Frame_Num)
    {
        tem = E_NOT_OK;
    } 
    else
    {
    #endif
        if(LinIf_FrameTypeConfig[LinTxPduId] != SPORADIC)
        {

            tem = E_NOT_OK;
        } 
        else
        {
            LinIf_SporadicFrameFlag[LinTxPduId] = 1;
            /*******************************************************************
            * PRQA S 3112   MISRA-C:2004 Rule 14.2
            * PduInfoPtr will be used in further version code. In this version,  
            * it's just reversed to fulfill the AUTOSAR API. 
            * The "(void)" is to avoid generate warning information. 
            * This part of code is verified manually and has no impact.
            *******************************************************************/
            (void)PduInfoPtr; 
            /* here we updata the data with PduInfoPtr??
            in pdf file ,this is This parameter"PduInfoPtr" is not used by this */
        }
    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    }
    #endif
    return tem;
}
#endif

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_ScheduleRequest
*
* Description   : start a request according to the schedule
*
* Inputs        : Channel:
*                 Schedule:
*                 
* Outputs       : the request accept or not
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_ScheduleRequest
(
    NetworkHandleType Channel,
    LinIf_SchHandleType Schedule
)
{
    Std_ReturnType tem = E_OK;

    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    if(LinIf_Status == LINIF_UNINIT)
    {
        tem = E_NOT_OK;
    }
    else if(Channel >= LINIF_CHANNEL_NUM)
    {
        tem = E_NOT_OK;
    } 
    else if((Schedule >= LinIf_Sch_Num))
    {
        tem = E_NOT_OK;
    } 
    else if(LinIf_ChSubState == CHANNEL_SLEEP) 
    {
        tem = E_NOT_OK;
    }
    else
    {
    #endif  
        /* insert the requst into the queue,and excute it 
           when the next entry arrive */
        if(LinIf_SchHandle != Schedule)
        {
            LinIf_ChSchRequestFlag = STD_ON;
            LinIf_SchQueue = Schedule;
        }
    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    }
    #endif
    return tem;
}

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_GotoSleep
*
* Description   : lin goto sleep
*
* Inputs        : Channel:lin channel
*                 
*
* Outputs       : sleep ok or not
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_GotoSleep
( 
    NetworkHandleType Channel 
)
{
    Std_ReturnType tem = E_OK;

    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    if(LinIf_Status == LINIF_UNINIT)
    {
        tem = E_NOT_OK;
    }
    else if(Channel >= LINIF_CHANNEL_NUM)
    {
        tem = E_NOT_OK;
    } 
    else
    {
    #endif
        /* Init a Sleep request ,
           The request will be excute in the mainfunction */
        LinIf_ChSleepRequestFlag = LINIF_INIT_SLEEP_REQ;
    
    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    }
    #endif
    
    return tem;
}

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_WakeUp
*
* Description   : wakeup lin 
*
* Inputs        : Channel:lin channel
*                 
*
* Outputs       : wakeup ok or not
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_WakeUp
(
    NetworkHandleType Channel 
)
{
    Std_ReturnType tem = E_OK;
    boolean wakeup_result = FALSE;

    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    if(LinIf_Status == LINIF_UNINIT)
    {
        tem = E_NOT_OK;
    }
    else if(Channel >= LINIF_CHANNEL_NUM)
    {
        tem = E_NOT_OK;
    } 
    else
    {
    #endif
    
        if(LinIf_ChSubState == CHANNEL_OPERATIONAL)
        { 
            wakeup_result = TRUE;
        }
        else if(LinIf_ChSubState == CHANNEL_SLEEP)
        {
            tem = Lin_Wakeup(Channel);
            if(E_OK == tem)
            {
                wakeup_result = TRUE;
                LinIf_ChSubState = CHANNEL_OPERATIONAL;
            }
        }
        else
        {
            /* channel uninit , report error */
            tem = E_NOT_OK;
        }
        
        #if(LinIfWakeUpConfirmationUL != LINIF_NO_CALLBACK)
        if(LINIF_NULL != LinIfWakeUpConfirmation)
        {
            LinIfWakeUpConfirmation(Channel,wakeup_result);
        }
        #endif
    
    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    }
    #endif

    return tem;
}

#if(STD_ON == LINIF_TRCV_DRIVER_SUPPORTED)
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_SetTrcvMode
*
* Description   : set Transceiver mode
*
* Inputs        : Transceiver:Transceiver id
*                 TransceiverMode :mode
*
* Outputs       : mode set or not?
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_SetTrcvMode
(
    NetworkHandleType Transceiver,
    LinIf_TrcvModeType TransceiverMode
)
{
    return E_OK;
}

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_GetTrcvMode
*
* Description   : get Transceiver mode
*
* Inputs        : Transceiver:Transceiver id
*                 TransceiverMode :mode pointer
*
* Outputs       : mode set or not?
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_GetTrcvMode
(
    NetworkHandleType Transceiver,
    P2VAR(LinIf_TrcvModeType, AUTOMATIVE, LINIF_APPL_DATA) TransceiverMode
)
{
    return E_OK;
}


/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_GetTrcvWakeUpReason
*
* Description   : get Transceiver wakeup reason
*
* Inputs        : Transceiver:Transceiver id
*                 TrcvWuReasonPtr :reason save pointer
*
* Outputs       : reason get ok or not?
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_GetTrcvWakeUpReason
(
    NetworkHandleType Transceiver,
    P2VAR(LinIf_TrcvWakeupReasonType, AUTOMATIVE, LINIF_APPL_DATA) TrcvWuReasonPtr
)
{
    return E_OK;
}

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_SetTrcvWakeUpMode
*
* Description   : set Transceiver wakeup mode
*
* Inputs        : Transceiver:Transceiver id
*                 LinTrcvWakeupMode :wakeup mode 
*
* Outputs       : mode set or not?
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
FUNC(Std_ReturnType, LINIF_PUBLIC_CODE) LinIf_SetTrcvWakeUpMode
(
    NetworkHandleType Transceiver,
    LinIf_TrcvWakeupModeType LinTrcvWakeupMode
)
{
    return E_OK;
}
#endif

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_CancelTransmit
*
* Description   : Indicates a Cancel Transmit request.
*
* Inputs        : LinTxPduId:pdu id
*
* Outputs       : cancel accept or not
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
#if (LINIF_CANCEL_TRANSMIT_SUPPORTED == STD_ON)
FUNC(Std_ReturnType, LINIF_PUBLIC_CODE)  LinIf_CancelTransmit
(
    PduIdType LinTxPduId 
)
{
    /*This is a dummy method introduced for interface compatibility*/
    return E_OK;
}
#endif

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_CheckWakeup
*
* Description   : Will be called when the EcuM has been notified about a wakeup 
*                 on a specific LIN channel
*
* Inputs        : Channel :Identification of the LIN channel
*
* Outputs       : None
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
FUNC(void, LINIF_PUBLIC_CODE)   LinIf_CheckWakeup
( 
    NetworkHandleType Channel
) 
{

    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    if(LinIf_Status == LINIF_UNINIT)
    {
          /* report error */
    }
    else if(Channel >= LINIF_CHANNEL_NUM)
    {
          /* report error */
    } 
    else
    {
    #endif
    
        LinIf_ChSubState = CHANNEL_OPERATIONAL;
        #if(LinIfWakeUpConfirmationUL != LINIF_NO_CALLBACK)
        if(LINIF_NULL != LinIfWakeUpConfirmation)
        {
            LinIfWakeUpConfirmation(Channel,TRUE);
        }
        #endif

    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    }
    #endif
    
}

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name : LinIf_MainFunction
*
* Description   : The main processing function of the LIN Interface.
*
* Inputs        : None
*
* Outputs       : None
* 
* Limitations   : None                 
********************************************************************************
END_FUNCTION_HDR */
FUNC(void, LINIF_PUBLIC_CODE)   LinIf_MainFunction(void)
{
    #if(LINIF_CHANNEL_NUM > 1)
    uint8 Channel;
    #else
    const uint8 Channel = 0;
    #endif
    uint8 i = 0;
    uint8 temNullPtr[LIN_MAX_DATA_DLC];
    uint8 * ptemp_Sdu = temNullPtr;
    uint8 entryArriveFlag = 0;
    uint8 frameMaxArriveFlag = 0;
    Lin_StatusType status;
    boolean Sleep_result = FALSE;
    Std_ReturnType tempRet;
    Lin_StatusType tempStatus;
  
    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    if(LinIf_Status == LINIF_UNINIT)
    {
        /*report error */
    }
    else 
    {
    #endif

        #if(LINIF_CHANNEL_NUM > 1)
        for(Channel = 0; Channel < LINIF_CHANNEL_NUM; Channel++)
        {
        #endif
            if(LinIf_ChSubState == CHANNEL_UNINIT)
            {
                /*report error */
            }
            else if(LinIf_ChSubState == CHANNEL_SLEEP)
            {
                if(LINIF_NO_SLEEP_REQ != LinIf_ChSleepRequestFlag )
                {
                    LinIf_ChSleepRequestFlag = LINIF_NO_SLEEP_REQ;
                    tempRet = Lin_GoToSleepInternal(Channel);
                    if(E_OK == tempRet)
                    {
                        tempStatus = Lin_GetStatus(Channel, &ptemp_Sdu);
                        if(LIN_CH_SLEEP == tempStatus)
                        {
                            /* LinIfGotoSleepConfirmation - true */
                            Sleep_result = TRUE;
                        }
                    }
                    
                    #if(LinIfGotoSleepConfirmationUL != LINIF_NO_CALLBACK)
                    if(LINIF_NULL != LinIfGotoSleepConfirmation)
                    {
                        LinIfGotoSleepConfirmation(Channel, Sleep_result);
                    }
                    #endif
                }  
            }
            else /*CHANNEL_OPERATIONAL*/
            {
                /* Null Table */
                if(LINIF_NULL_TABLE == LinIf_SchHandle)
                {
                    if(LINIF_INIT_SLEEP_REQ == LinIf_ChSleepRequestFlag)
                    {
                        entryArriveFlag = 1;
                    }
                    else if(LINIF_WAIT_SLEEP_STATUS == LinIf_ChSleepRequestFlag)
                    {
                        if(LinIf_TimerCounter >= LinIf_FrameMaxTime)
                        {
                            frameMaxArriveFlag = 1;
                            LinIf_TimerCounter = 0;
                        }
                    }
                    else
                    {
                        entryArriveFlag = 1;
                    }
                }
                /* User Table */
                else
                {
                    if(LinIf_TimerCounter == LinIf_FrameMaxTime)
                    {
                        frameMaxArriveFlag = 1;
                    }
                    if(LinIf_TimerCounter >= LinIf_SlotMaxTime)
                    {
                        entryArriveFlag = 1;
                        LinIf_TimerCounter = 0;
                    }
                }
                /* frame max time arrive,check frame status */
                if(1 == frameMaxArriveFlag)
                {
                    /* PRQA S 3199 */
                    frameMaxArriveFlag = 0;
                    status =  Lin_GetStatus(Channel,&ptemp_Sdu);
                    if(status == LIN_RX_OK)
                    {
						for(i = 0; i<(LinIf_Pdu[LinIf_FrameHandle].Dl);i++)
						{
							LinIf_Pdu[LinIf_FrameHandle].SduPtr[i] = *(ptemp_Sdu+i);
						}
                    }
                
                    if(LINIF_WAIT_SLEEP_STATUS == LinIf_ChSleepRequestFlag)
                    {
                        LinIf_ChSubState = CHANNEL_SLEEP;
                        LinIf_ChSleepRequestFlag = LINIF_NO_SLEEP_REQ;
                        /* switch to NULL table */
                        LinIf_SchHandle = 0;
                        LinIf_SchQueue  = 0;
                        if(LIN_CH_SLEEP == status)
                        {
                            /* LinIfGotoSleepConfirmation - true */
                            Sleep_result = TRUE;
                        }
                        
                        #if(LinIfGotoSleepConfirmationUL != LINIF_NO_CALLBACK)
                        if(LINIF_NULL != LinIfGotoSleepConfirmation)
                        {
                            LinIfGotoSleepConfirmation(Channel, Sleep_result);
                        }
                        #endif
                        
                    }
                    else
                    {
                        LinIf_FrameStatusCheck(Channel, status);
                    }
                }
                /* Slot end,new entry arrive  */
                if(1 == entryArriveFlag)
                {
                    /* PRQA S 3199 */
                    entryArriveFlag = 0;
                    if(LINIF_INIT_SLEEP_REQ == LinIf_ChSleepRequestFlag)
                    {
                        LinIf_FrameMaxTime = LINIF_SLEEP_FRAMEMAXTIME;
                        tempRet = Lin_GoToSleep(Channel);
                        if(E_OK == tempRet)
                        {
                            LinIf_ChSleepRequestFlag = LINIF_WAIT_SLEEP_STATUS;
                        }
                        #if(LinIfGotoSleepConfirmationUL != LINIF_NO_CALLBACK)
                        else
                        {
                            if(LINIF_NULL != LinIfGotoSleepConfirmation)
                            {
                                LinIfGotoSleepConfirmation(Channel, FALSE);
                            }
                        }
                        #endif
                    }
                    else
                    {
					              LinIf_TimerCounter = 0;
                        LinIf_ScheduleTableManager(Channel);
                    }
                }
                /* ticks add */
                LinIf_TimerCounter++;
            }  
        #if(LINIF_CHANNEL_NUM > 1)
        }
        #endif
    #if(LINIF_DEV_ERROR_DETECT == STD_ON)
    }
    #endif

}
#define LINIF_STOP_SEC_PUBLIC_CODE
#include "MemMap.h"


