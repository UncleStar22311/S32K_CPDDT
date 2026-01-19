/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: BusoffProc.c
************************************************************************************************
*   Project/Product @: 
*   Title           @: 
*   Author          @: 
************************************************************************************************
*   Description     @: 
*
************************************************************************************************
*   Limitations     @: 
*
************************************************************************************************
*
************************************************************************************************
*   Revision History:
* 
*    Version    Date          Initials       CR#             Descriptions
*   ---------   ----------    -------------  ----------    ---------------
*   1.0         2012/04/03    ziliang.zhang   N/A            Original 
*   1.1         xxxx/xx/xx      xxxxx         N/A            xxxxxxxx 
*     
************************************************************************************************
* END_FILE_HDR*/

#ifndef _BUSOFFPROC_C_
#define _BUSOFFPROC_C_
#endif

#include "BusoffProc.h"
#include "CanIf.h"

#if(STD_ON == USE_INDBUSOFF_MODULE)
uint8 gNmBusoffFlag;
uint8 gNmBusOffConfirmFlag;
uint8 gBoff_CanTxAppFlag ;
uint8 gBoff_CanRxAppFlag ;
uint16 gNmBusoffCnt = 0;

static uint8 NmBusoffFlag;
static uint8 TbusoffRecoveryMode = BOFF_NO_RECOVERY;
static uint8 CANBusOffRecoverySuccFlag = CAN_ACTIVE;

static void CANBusOffRecovery(const uint8 channel);
static void CANBusOffRecoveryHandle (const uint8 channel); 
static void AppMessageStart_Immediate(void);



/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void BusOffInit(void)
* Description   : The function is used to init CAN.
*
* Inputs        : void
*
* Outputs       : void
*
* Limitations   : nothing
*********************************************************************************************************
END_FUNCTION_HDR */
void BusOffInit(void) 
{

    gNmBusoffFlag = CAN_INACTIVE;
    gNmBusOffConfirmFlag = CAN_INACTIVE;
    gBoff_CanTxAppFlag = CAN_START;
    gBoff_CanRxAppFlag = CAN_START;
}


/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void BusOffRel_TxConfirm(PduIdType CanUserTxPduId)
* Description   :BusOff Release Confirm 
*
* Inputs        : 
*
* Outputs       : 
*
* Limitations   : can if
*********************************************************************************************************
END_FUNCTION_HDR */
void BusOffRel_TxConfirm(PduIdType CanUserTxPduId)
{
    (void)CanUserTxPduId;
    CANBusOffRecoverySuccFlag = CAN_ACTIVE;
    gNmBusoffFlag = CAN_INACTIVE;
    TbusoffRecoveryMode = BOFF_NO_RECOVERY;
    gNmBusOffConfirmFlag = CAN_INACTIVE;
}

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: Can_BusOffISR
* Description:   
*                
* Inputs:        
*                 
* Outputs:       None
* 
* Limitations:   None
******************************************************************************** 
END_FUNCTION_HDR*/
void Can_BusOffISR(uint8 ChannelHandle)
{
    (void)ChannelHandle;
    
    NmBusoffFlag = CAN_ACTIVE;
}


/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: CANBusOffRecovery
* Description:   
*                
* Inputs:        
*                 
* Outputs:       None
* 
* Limitations:   None
******************************************************************************** 
END_FUNCTION_HDR*/
static void CANBusOffRecovery(const uint8 channel) 
{

    static uint16   TbusoffRecoverySet=0x00;
    static uint16   CANTimerCntTbusoff=0x00;
    
    if(CANBusOffRecoverySuccFlag == CAN_ACTIVE)
    {
        CANBusOffRecoverySuccFlag = CAN_INACTIVE;
        TbusoffRecoverySet = 0x00;
        TbusoffRecoveryMode = BOFF_FAST_RECOVERY;
        CANTimerCntTbusoff = 0x00;
    }
    switch(TbusoffRecoveryMode) 
    {
        case BOFF_FAST_RECOVERY:
             CANTimerCntTbusoff++;
             if(CANTimerCntTbusoff >= (BOFF_FAST_RECOVERY_TIMER/ BOFF_RECOVERY_PERIOD))
             {
                 CANBusOffRecoveryHandle(channel);
                 TbusoffRecoverySet++;
                 CANTimerCntTbusoff=0x00;
                 
             } 
             else 
             {
                 //do nothing
             }
             if(TbusoffRecoverySet>= BOFF_FAST_RECOVERY_NUM_CNT)
             {
                 
                 TbusoffRecoveryMode = BOFF_SLOW_RECOVERY;
                 TbusoffRecoverySet = 0x00;

             }
             else 
             {
                 //do nothing
             }
          break;
        case BOFF_SLOW_RECOVERY:

        	 gNmBusOffConfirmFlag = CAN_ACTIVE;
             CANTimerCntTbusoff++;
             if(CANTimerCntTbusoff >= (BOFF_SLOW_RECOVERY_TIMER / BOFF_RECOVERY_PERIOD))
             {
                 CANBusOffRecoveryHandle(channel);
                 CANTimerCntTbusoff=0x00;
                 TbusoffRecoverySet++;
             }
             else
             {
                 //do nothing
             }
             if(TbusoffRecoverySet>= BOFF_SLOW_RECOVERY_NUM_CNT)
             {

            	 CANTimerCntTbusoff=0x00;
                 TbusoffRecoveryMode = BOFF_MODE_AFTER_SLOWRE_COVERY; /**if recovery forever TbusoffRecoveryMode = BOFF_SLOW_RECOVERY;*/
                 TbusoffRecoverySet = 0x00;

             }
             else 
             {
                 //do nothing
             }
          break;
        default:
          break;
    }
}

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: CANBusOffRecoveryHandle
* Description:   
*                
* Inputs:        
*                 
* Outputs:       None
* 
* Limitations:   None
******************************************************************************** 
END_FUNCTION_HDR*/
static void CANBusOffRecoveryHandle (const uint8 channel)
{ 
	#if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)
	CanIf_ClearTransmitBuffer(channel);
	#endif
	Can_InitController(channel,0);
	(void)CanIf_SetControllerMode(channel,CANIF_CS_STARTED);
	(void)CanIf_SetPduMode(channel,CANIF_SET_TX_ONLINE);
	AppMessageStart_Immediate();
                      
}
/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void BusOffProcFun(void)
* Description   : The function is used to main function CAN.
*
* Inputs        : void
*
* Outputs       : void
*
* Limitations   : cycle call
*********************************************************************************************************
END_FUNCTION_HDR */
void BusOffProcFun(const uint8 channel)
{

    if(NmBusoffFlag == CAN_ACTIVE)
    {
        (void)CanIf_SetPduMode(channel,CANIF_SET_TX_OFFLINE);
        gBoff_CanTxAppFlag = CAN_STOP;
        gBoff_CanRxAppFlag = CAN_STOP;
        NmBusoffFlag = CAN_INACTIVE ;
		#if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)
        CanIf_ClearTransmitBuffer(channel);
		#endif
        Can_InitController(channel,0);
  	    (void)CanIf_SetControllerMode(channel,CANIF_CS_STARTED);
  	    gNmBusoffFlag = CAN_ACTIVE ;
  	    gNmBusoffCnt++;
    }

    if(gNmBusoffFlag == CAN_ACTIVE)
    {
        CANBusOffRecovery(channel) ;
    }

}

/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void AppMessageStart_Immediate(void)
* Description   : The function is used to  transmit the mesage of app immediately.
*
* Inputs        : void
*
* Outputs       : void
*
* Limitations   : cycle call
*********************************************************************************************************
END_FUNCTION_HDR */
//extern uint8 TxCycleCnt1 ;
void AppMessageStart_Immediate(void)
{
    gBoff_CanTxAppFlag = CAN_START;
    gBoff_CanRxAppFlag = CAN_START;
    /***Add user code to transmit the message immediately ***/
    /***Mesage Send Period_Timeout***/
    //TxCycleCnt1 = 0;
}

#endif



























