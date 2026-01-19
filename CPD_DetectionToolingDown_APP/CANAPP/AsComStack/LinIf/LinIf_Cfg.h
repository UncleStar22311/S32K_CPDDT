
#ifndef LINIF_CFG_H
#define LINIF_CFG_H

/*******************************************************************************
*   Includes
*******************************************************************************/
#include "Lin_Cfg.h"
#include "LinApp.h"

/*******************************************************************************
*   Common Macro
*******************************************************************************/
#define  LINIF_CDD              (0)
#define  LINIF_LIN_SM           (1)
#define  LINIF_PDUR             (2)
#define  LINIF_NO_CALLBACK      (3)

#define  LINIF_NORMAL           (0)
#define  LINIF_SLEEP            (1)

/*******************************************************************************
*   LinIfGeneral
*******************************************************************************/
/* LinIfGlobalConfig */
/* This parameter's uint is ms.*/
#define LINIF_TIME_BASE                              (10)/* not supported */

/* LinIfGeneral */
#define LINIF_CANCEL_TRANSMIT_SUPPORTED              STD_OFF
                                      
#define LINIF_DEV_ERROR_DETECT                       STD_OFF

#define LINIF_MULTIPLE_DRIVER_SUPPORT                STD_OFF/* not supported */

#define LINIF_MULTIPLE_TRCV_DRIVER_SUPPORTED         STD_OFF/* not supported */

#define LINIF_OPTIONAL_REQUEST_SUPPORTED             STD_OFF/* not supported */

#define LINIF_TP_SUPPORTED                           STD_OFF/* not supported */

#define LINIF_COM_SUPPORTED                          STD_OFF

#define LINIF_VERSION_INFO_API                       STD_OFF

#define LINIF_SPORADIC_FRAME_SUPPORTED               STD_OFF

#define LINIF_EVENT_TRIGGER_FRAME_SUPPORTED          STD_OFF

#define LINIF_FIXED_SDU_SUPPORTED                    STD_OFF

#define LINIF_SLAVETOSLAVE_SUPPORTED                 LIN_SLAVETOSLAVE_SUPPORTED

#define LINIF_TRCV_DRIVER_SUPPORTED                  STD_OFF/* not supported */



#define LINIF_VENDOR_ID_VALUE                       ((uint16)128)
#define LINIF_MODULE_ID_VALUE                       ((uint16)82)
#define LINIF_INSTANCE_ID_VALUE_0                   ((uint8)0) 
#define LINIF_SW_MAJOR_VERSION_VALUE                (1)
#define LINIF_SW_MINOR_VERSION_VALUE                (2)
#define LINIF_SW_PATCH_VERSION_VALUE                (0)

/* the linif channel number must equal to lin driver */
#define LINIF_CHANNEL_NUM                           0x01

#define LIN_MAX_DATA_DLC                            (8)

/*******************************************************************************
*   LinIfChannel
*******************************************************************************/

#if(LINIF_CHANNEL_NUM == 0)
#error " LINIF_CHANNEL_NUM can not be 0 "
#endif

#if(LINIF_CHANNEL_NUM > 1)

#define LINIF_CHANNEL0_ID                           (0) 

#define LINIF_CHANNEL0_INDEX                        (0)/* not supported */

#define LINIF_CHANNEL0_COMM_NETWORK_HANDLE_REF      (0)/* not supported */

#endif

#if(LINIF_CHANNEL_NUM > 2)

#define LINIF_CHANNEL1_ID                           (1) 

#define LINIF_CHANNEL1_INDEX                        (0)/* not supported */

#define LINIF_CHANNEL1_COMM_NETWORK_HANDLE_REF      (0)/* not supported */

#endif


/*******************************************************************************
*   Schedule & Table handle  
*******************************************************************************/
#define LINIF_NULL_TABLE                            (0)/* can not be removed */

/*******************************************************************************
*   Callback Functions On/Off  
*******************************************************************************/
/* Goto sleep Confimation */
#define LinIfGotoSleepConfirmationUL                 LINIF_CDD

#if(LinIfGotoSleepConfirmationUL == LINIF_NO_CALLBACK)

#elif(LinIfGotoSleepConfirmationUL == LINIF_CDD)
    #define  LinIfGotoSleepConfirmationName          App_GotoSleep_Confirmation
#elif(LinIfGotoSleepConfirmationUL == LINIF_LIN_SM)
    #define  LinIfGotoSleepConfirmationName          LINIF_NULL
#endif

/* Schedule Request Confimation */
#define LinIfScheduleRequestConfirmationUL           LINIF_CDD

#if(LinIfScheduleRequestConfirmationUL == LINIF_NO_CALLBACK)

#elif(LinIfScheduleRequestConfirmationUL == LINIF_CDD)
    #define  LinIfScheduleRequestConfirmationName    App_ScheduleRequest_Confirmation
#elif(LinIfScheduleRequestConfirmationUL == LINIF_LIN_SM)
    #define  LinIfScheduleRequestConfirmationName    LINIF_NULL
#endif

/* Wakeup  Confimation */
#define LinIfWakeUpConfirmationUL                    LINIF_CDD

#if(LinIfWakeUpConfirmationUL == LINIF_NO_CALLBACK)

#elif(LinIfWakeUpConfirmationUL == LINIF_CDD)
    #define  LinIfWakeUpConfirmationName             App_Wakeup_Confirmation
#elif(LinIfWakeUpConfirmationUL == LINIF_LIN_SM)
    #define  LinIfWakeUpConfirmationName             LINIF_NULL
#endif

/* TriggerTransmit  Confimation */
#define LinIfTriggerTransmitUL                       LINIF_CDD

#if(LinIfTriggerTransmitUL == LINIF_NO_CALLBACK)

#elif(LinIfTriggerTransmitUL == LINIF_CDD)
    #define  LinIfTriggerTransmitName                App_TriggerTransmit_Confirmation
#elif(LinIfTriggerTransmitUL == LINIF_PDUR)
    #define  LinIfTriggerTransmitName                LINIF_NULL
#endif

/* Tx Confimation */
#define LinIfUserTxUL                                LINIF_CDD

#if(LinIfUserTxUL == LINIF_NO_CALLBACK)

#elif(LinIfUserTxUL == LINIF_CDD)
    #define  LinIfUserTxName                         App_Tx_Confirmation
#endif

/* Rx Indication */
#define LinIfUserRxIndicationUL                      LINIF_CDD
#if(LinIfUserRxIndicationUL == LINIF_NO_CALLBACK)

#elif(LinIfUserRxIndicationUL == LINIF_CDD)
    #define  LinIfUserRxIndicationName               App_Rx_Indication
#endif


/* Error Indication */
#define LinIfErrorIndicationUL                       LINIF_CDD

#if(LinIfErrorIndicationUL == LINIF_NO_CALLBACK)

#elif(LinIfErrorIndicationUL == LINIF_CDD)
    #define  LinIfErrorIndicationName                App_Error_Indication
#endif

#if(LinIfWakeUpConfirmationUL == LINIF_CDD)
extern  void App_Wakeup_Confirmation
(
    NetworkHandleType Channel,
    boolean success
);
#endif

#if(LinIfGotoSleepConfirmationUL == LINIF_CDD)
extern  void App_GotoSleep_Confirmation
(
    NetworkHandleType Channel,
    boolean success
);
#endif

#if(LinIfScheduleRequestConfirmationUL == LINIF_CDD)
extern  void App_ScheduleRequest_Confirmation
(
   NetworkHandleType Channel
);
#endif

#if(LinIfUserTxUL == LINIF_CDD)
extern  void App_Tx_Confirmation
(
    PduIdType LinTxPduId
);
#endif

#if(LinIfUserRxIndicationUL == LINIF_CDD)
extern  void App_Rx_Indication
(
    PduIdType id, 
    P2VAR(PduInfoType, AUTOMATIC, LINIF_APPL_DATA) buffer
);
#endif

#if(LinIfErrorIndicationUL == LINIF_CDD)
extern  void App_Error_Indication
(
    PduIdType LinPduId, 
    Lin_StatusType status
) ;
#endif

#if(LinIfTriggerTransmitUL == LINIF_CDD)
extern void App_TriggerTransmit_Confirmation
(
    PduIdType LinTxPduId,
    P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC)  LinSduPtr
);
#endif
#endif/* LINIF_CFG_H */
