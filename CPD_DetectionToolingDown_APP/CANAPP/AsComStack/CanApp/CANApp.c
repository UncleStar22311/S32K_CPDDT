/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: CANApp.c
************************************************************************************************
*   Project/Product @: AsComStack
*   Title           @: CANApp.c 
*   Author          @: zhongliang.Yang 
************************************************************************************************
*   Description     @: 
*                     
************************************************************************************************
*   Limitations     @: None
*
************************************************************************************************
*
************************************************************************************************
*   Revision History:
* 
*   Version     Date          Initials           CR#         Descriptions
*   --------    -----------   ----------------   --------    -----------------------
*   1.0         2018/05/29    zhongliang.yang    N/A         Original 
*   1.1         xxxx/xx/xx    xxxxx              N/A         xxxxxxxx 
*     
************************************************************************************************
* END_FILE_HDR*/

#ifndef _CANAPP_C_
#define _CANAPP_C_
#endif

#include "CANApp.h"
#include "J1939Tp.h"
#include "J1939Dcm.h"
#include "J1939Rm.h"
#include "J1939Dcm_App.h"

/**2021.01.24**/
#include "IoHwAb_Dio.h"


uint8 gCanRxAppFlag;
uint8 gCanTxAppFlag;
uint8 gCanRxUdsAppFlag ;

PduInfoType  PduTxDebug =
{
    p_TxMsgDebug.DataFld,
    8
};

PduInfoType  PduTxDebug11 =
{
    p_TxMsgDebug11.DataFld,
    8
};



const IRQn_Type g_flexcanRxWarningIrqId[] = CAN_Rx_Warning_IRQS;
const IRQn_Type g_flexcanTxWarningIrqId[] = CAN_Tx_Warning_IRQS;
const IRQn_Type g_flexcanWakeUpIrqId[] = CAN_Wake_Up_IRQS;
const IRQn_Type g_flexcanErrorIrqId[] = CAN_Error_IRQS;
const IRQn_Type g_flexcanBusOffIrqId[] = CAN_Bus_Off_IRQS;
const IRQn_Type g_flexcanOredMessageBufferIrqId[2][CAN_INSTANCE_COUNT]
    = {
    		CAN_ORed_0_15_MB_IRQS,
			CAN_ORed_16_31_MB_IRQS,
};

#if(STD_ON == USE_COM_MODULE)
static uint8 CanappL_TurnLgtCmdToIC = 0xff;
uint8 CanApp_HornCtl = 0xff;
uint8 CanApp_RFogLgtCtl_USED2;
static uint8 CanappTriggerCommandTxID13	=0xff;
uint8 CanappRxDataCallBck22[8];	
uint8 CanappTxTO01	=0xA1;
/**********************************/
uint16 CanApp_EngineSpeed;
uint8 CanApp_RnSensty;
uint8 CanApp_Accelerator_Pedal_Position_1;
uint8 CanApp_ChargerChargingStatus;
uint8 CanApp_CheckAllLightsCmd;
uint8 CanApp_ElecParkingBrakeState;
uint32 CanApp_TotalVehicleDistance;
uint8 CanApp_TyresLostWarningSig;
uint8 CanApp_PowerSwitchCtl;
uint8 VND_ON=0;
uint8 Test_12V;
/**********************************/
#endif

const J1939Dcm_ConfigType J1939DemoInit = {0,J1939DCM_STATE_ONLINE};

//static uint8 Test_Trigger = 0;
uint8 Test_Trigger = 0;
uint8 LostComWithLightSW_AutoCnt = 0;

/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void CanAppInit(void)
* Description   : The function is used to init CAN.
*
* Inputs        : void
*
* Outputs       : void
*
* Limitations   : nothing
*********************************************************************************************************
END_FUNCTION_HDR */
void CanAppInit(void) 
{
    uint8 i;
    
    gCanRxAppFlag = CAN_START;
    gCanTxAppFlag = CAN_START;
	gCanRxUdsAppFlag = CAN_START;
    /*candriver & canif*/
    Can_Init();
    /*CanTransceiver*/
	PCC->PCCn[PCC_PORTE_INDEX] |= PCC_PCCn_CGC_MASK; /* Enable clock for PORTE */
	PORTE->PCR[4] |= PORT_PCR_MUX(5); /* Port E4: MUX = ALT5, CAN0_RX */
	PORTE->PCR[5] |= PORT_PCR_MUX(5); /* Port E5: MUX = ALT5, CAN0_TX */
	PORTE->PCR[2]|= PORT_PCR_MUX(1);
    PTE->PDDR |= 1<<2;
    PTE->PDOR |= 1<<2;
	PCC->PCCn[PCC_PORTA_INDEX] |= PCC_PCCn_CGC_MASK; /* Enable clock for PORTA */
	PORTA->PCR[0]|= PORT_PCR_MUX(1);
    PTA->PDDR |= 1<<0;
    PTA->PDOR |= 1<<0;
////  PCC->PCCn[PCC_PORTB_INDEX] |= PCC_PCCn_CGC_MASK; /* Enable clock for PORTA */
////  PORTB->PCR[3]|= PORT_PCR_MUX(1);
////  PTB->PDDR |= 1<<3;
////  PTB->PDOR |= 1<<3;
///********************************************/
#if (STD_ON == CAN_PHY0_ACTIVATION)
	/****CAN0****/
		INT_SYS_InstallHandler(g_flexcanOredMessageBufferIrqId[0][0], &CAN_PHY0_MB_ISR, (isr_t*) 0);
		INT_SYS_InstallHandler(g_flexcanOredMessageBufferIrqId[1][0], &CAN_PHY0_MB_ISR, (isr_t*) 0);
		INT_SYS_InstallHandler(g_flexcanBusOffIrqId[0], &CAN_PHY0_Busoff_ISR, (isr_t*) 0);
		INT_SYS_EnableIRQ(g_flexcanOredMessageBufferIrqId[0][0]);
		INT_SYS_EnableIRQ(g_flexcanOredMessageBufferIrqId[1][0]);
		INT_SYS_EnableIRQ(g_flexcanBusOffIrqId[0]);
#endif
#if (STD_ON == CAN_PHY1_ACTIVATION)
	/****CAN1****/
		INT_SYS_InstallHandler(g_flexcanOredMessageBufferIrqId[0][1], &CAN_PHY1_MB_ISR, (isr_t*) 0);
		INT_SYS_InstallHandler(g_flexcanOredMessageBufferIrqId[1][1], &CAN_PHY1_MB_ISR, (isr_t*) 0);
		INT_SYS_InstallHandler(g_flexcanBusOffIrqId[1], &CAN_PHY1_Busoff_ISR, (isr_t*) 0);
		INT_SYS_EnableIRQ(g_flexcanOredMessageBufferIrqId[0][1]);
		INT_SYS_EnableIRQ(g_flexcanOredMessageBufferIrqId[1][1]);
		INT_SYS_EnableIRQ(g_flexcanBusOffIrqId[1]);
#endif
#if (STD_ON == CAN_PHY2_ACTIVATION)
	/****CAN2****/
		INT_SYS_InstallHandler(g_flexcanOredMessageBufferIrqId[0][2], &CAN_PHY2_MB_ISR, (isr_t*) 0);
		INT_SYS_InstallHandler(g_flexcanOredMessageBufferIrqId[1][2], &CAN_PHY2_MB_ISR, (isr_t*) 0);
		INT_SYS_InstallHandler(g_flexcanBusOffIrqId[2], &CAN_PHY2_Busoff_ISR, (isr_t*) 0);
		INT_SYS_EnableIRQ(g_flexcanOredMessageBufferIrqId[0][2]);
		INT_SYS_EnableIRQ(g_flexcanOredMessageBufferIrqId[1][2]);
		INT_SYS_EnableIRQ(g_flexcanBusOffIrqId[2]);
#endif
    CanIf_Init();
    (void)CanIf_SetControllerMode(0,CANIF_CS_STARTED);
    for(i = 0;i < 8U;i++)
    {
        p_RxMsgDebug.InputMsg.DataFld[i] = 0;

        p_TxMsgDebug.DataFld[i] = 0;

    }

    /*can com*/
    #if(USE_COM_MODULE == STD_ON)
    Com_Init();
    Com_RxStart();
    Com_TxStart();
    Com_IpduGroupControl( COM_IPDUGROUP1 | COM_IPDUGROUP2, COM_YES);
    #endif

	#if(STD_ON == USE_INDBUSOFF_MODULE)
    BusOffInit();
	#endif

    /*UDS*/
    #if(USE_UDS_MODULE == STD_ON)
    /*Dcm*/
    Dcm_Init(NULL_PTR);
    /*can tp*/
    CanTp_Init(NULL_PTR);
#if (USE_AUTOSARDEM_MODULE == STD_OFF)
    /*DTC*/
    DTC_Collect_Init();
#endif
    #endif

    J1939Tp_Init(&J1939Tp_Configure);
	J1939Rm_Init(&J1939DemoInit);
    J1939Dcm_Init(&J1939DemoInit);
}

#if(STD_OFF == USE_COM_MODULE) 
/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void App_TxMsgDebug(PduIdType CanUserTxPduId)
* Description   : 
*
* Inputs        : 
*
* Outputs       : 
*
* Limitations   : can if
*********************************************************************************************************
END_FUNCTION_HDR */
void Com_TxConfirmation(PduIdType CanUserTxPduId)
{
    
    (void)CanUserTxPduId;
	#if(STD_ON == USE_INDBUSOFF_MODULE) 
    BusOffRel_TxConfirm(CanUserTxPduId);
	#endif
}

/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void App_RxMsgIndication(PduIdType CanUserRxPduId, const PduInfoType* PduInfoPtr )
* Description   : 
*
* Inputs        : 
*
* Outputs       : 
*
* Limitations   : can if
*********************************************************************************************************
END_FUNCTION_HDR */
void Com_RxIndication(PduIdType CanUserRxPduId, const PduInfoType* PduInfoPtr )
{
   /******* for RX forever*********/
	if( CanUserRxPduId == CAN_HANDLE_RX_DBUG)
	{
		RxAutosarSleepSig  = PduInfoPtr->SduDataPtr[0];
		RxAutosarRepeatSig = PduInfoPtr->SduDataPtr[1];
		RxIGNVal3 = PduInfoPtr->SduDataPtr[2];
		RxIGNVal4 = PduInfoPtr->SduDataPtr[3];
		RxIGNVal5 = PduInfoPtr->SduDataPtr[4];
		RxIGNVal6 = PduInfoPtr->SduDataPtr[5];
		RxIGNVal7 = PduInfoPtr->SduDataPtr[6];
		RxIGNVal8 = PduInfoPtr->SduDataPtr[7];


	}
	else
	{

	}
	/******* for RX forever *********/
	if(gCanRxAppFlag == CAN_START)
	{
		if( CanUserRxPduId == 2)
		{        
			RxOsekSleepSig      	= PduInfoPtr->SduDataPtr[0];
			RxOsekSilentSig			= PduInfoPtr->SduDataPtr[1];
			Rx28ServiceRxSig 		= PduInfoPtr->SduDataPtr[2];
			RxDtcRecordCtrl 		= PduInfoPtr->SduDataPtr[3];
			RxDtcMocycleActiveFlag 	= PduInfoPtr->SduDataPtr[4];
			RxDebugVal1 		    = PduInfoPtr->SduDataPtr[5];
			RxDebugVal2 	        = PduInfoPtr->SduDataPtr[6];
			RxDebugVal3 			= PduInfoPtr->SduDataPtr[7];
			
			RxDebugDlc = PduInfoPtr->SduLength;

			 
		}
		else
		{
		
		}
		if( CanUserRxPduId == 3)
		{

		}
		else
		{

		}

	}
	else
	{
	
	}
}

#endif
#if(USE_UDS_MODULE == STD_ON)
/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void CanTimeOutCnt(void)
* Description   : for test node lost
*
* Inputs        : 
*
* Outputs       : 
*
* Limitations   : can if
*********************************************************************************************************
END_FUNCTION_HDR */

void CanTimeOutCnt(void) /***for test***/
{
#if (USE_AUTOSARDEM_MODULE == STD_OFF)
	if(gCanRxAppFlag == CAN_START)
    {
    	if(LostComWithLightSW_AutoCnt < 100)    //@zp for test
        {
        	if(CanappL_TurnLgtCmdToIC != 0)
        	{
        		LostComWithLightSW_AutoCnt = 0;
        	}
        	else
        	{
        		LostComWithLightSW_AutoCnt++;
        	}
        	gLocDtcRecCondFlag[0] = CAN_INACTIVE;//gLostComWithBCMFlag = 1;
        }
        else
        {
        	gLocDtcRecCondFlag[0] = CAN_ACTIVE;//gLostComWithBCMFlag = 1;
        }
    }
	#if((STD_ON == USE_OSEKNM_MODULE)||(STD_ON == USE_INDBUSOFF_MODULE))
    if(gNmBusoffFlag == CAN_ACTIVE)
	{
		gLocDtcRecCondFlag[1] = CAN_ACTIVE;
	}
	else
	{
		gLocDtcRecCondFlag[1] = CAN_INACTIVE;//gLostComWithEMSFlag = 1;
	}
	#endif
//    if(RxDtcRecordCtrl == CAN_ACTIVE)
//    {
//    	gLocDtcRecCondFlag[0] = CAN_ACTIVE;
//    }
//    else
//    {
//    	gLocDtcRecCondFlag[0] = CAN_INACTIVE;//gLostComWithEMSFlag = 1;
//    }
#endif
}
#endif
/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void CanWriteProc(void)
* Description   : 
*
* Inputs        : 
*
* Outputs       : 
*
* Limitations   : nothing
*********************************************************************************************************
END_FUNCTION_HDR */
void CanWriteProc(void) 
{
	uint8 RetVal;
	static uint8 TxCycleCnt = 0; 
	if(gCanTxAppFlag == CAN_START)
	{
		if(TxCycleCnt == 0)
		{
			#if(STD_OFF == USE_COM_MODULE)
//		    RetVal = CanIf_Transmit(17,&PduTxDebug);/*hth = 15*/
//		    RetVal = CanIf_Transmit(18,&PduTxDebug11); /*hth = 13*/
//		    RetVal = CanIf_Transmit(19,&PduTxDebug11);/*hth = 14*/
//		    RetVal = CanIf_Transmit(20,&PduTxDebug);
		    #endif
			#if(STD_ON == USE_CCP_MODULE)
		    Ccp_Event_DAQ_Transmit(0);
		    #endif

			TxCycleCnt = 1;
		}
		/***yzl 20190807***
		else if(TxCycleCnt < (CAN_TX_CYCLE - 1))
		******************/
		if(TxCycleCnt < (CAN_TX_CYCLE - 1))
		{
			TxCycleCnt++;
		} 
		else
		{
			TxCycleCnt = 0;
		}
	}
	else
	{

	}
	
	#if(STD_ON == USE_COM_MODULE)
	if(CanappL_TurnLgtCmdToIC == 1)
	{
		//COM_SendSigL_TurnLgtCmdToIC(&CanappL_TurnLgtCmdToIC);
	}

	#endif

	/**2021.01填写检测工装外发报文0x18FD0700**/
	 /*第一字节*/
     //TxIpduTest_Request_Order.IpduTest_Request_Order.Can_Lin_State_Test_Order=1;
	 COM_SendSigCan_Lin_State_Test_Order(&CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]);
	 COM_SendSigSwitch_And_Others_Test_Order(&CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]);
	 COM_SendSigVND_ON_Order(&CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]);
	 COM_SendSigVND_Test_Order(&CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]);
	 /*第二字节*/
	 COM_SendSigNVC_7708_ON_Order(&CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]);
	 COM_SendSigNVC_7708_Test_Order(&CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]);
	 COM_SendSigHC_4067_Test_Order(&CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]);
	 /*第三字节*/
	 COM_SendSigFuelSenser_1_Test_Oreder(&CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]);
	 COM_SendSigFuelSenser_2_Test_Oreder(&CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]);
	 COM_SendSigPowerON_12V_Output_Oreder(&CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]);

}
/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void CanReadProc(void)
* Description   : 
*
* Inputs        : 
*
* Outputs       : 
*
* Limitations   : can com
*********************************************************************************************************
END_FUNCTION_HDR */

void CanReadProc(void) 
{
/********CAN_TX Flag Check START*********************************************************/
    if( (1)
		#if (STD_ON == USE_UDS_MODULE)
		&&(gUds_CanTxAppFlag == CAN_START)
		#endif
		#if((STD_ON == USE_OSEKNM_MODULE) ||(STD_ON == USE_AUTOSARNM_MODULE))
		&&(gCanNm_CanTxAppFlag == CAN_START)
		#endif
		#if((STD_OFF == USE_OSEKNM_MODULE)&&(STD_ON == USE_INDBUSOFF_MODULE))
		&&(gBoff_CanTxAppFlag == CAN_START)
		#endif    
     )
    {
    	#if (STD_ON == USE_COM_MODULE)
    	Com_TxStart();
		#endif
    	gCanTxAppFlag = CAN_START ;

		TxRunningCnt++;
    }
    else
    {
        #if (STD_ON == USE_COM_MODULE)
    	Com_TxStop();
		#endif
		gCanTxAppFlag = CAN_STOP ;
    }

/********CAN_TX Flag Check END***********************************************************/

/********CAN_RX Flag Check START*********************************************************/
//            VND_ON=1;
//    		COM_SendSigVND_Test_Order(&VND_ON);
//    		COM_ReceiveSigIoHwAb_Di_Channel_PTC10_C4_CTR(&Test_12V);
//    		COM_SendSigNVC_7708_ON_Order(&Test_12V);

    if( (1)
		#if (STD_ON == USE_UDS_MODULE)
		&&(gUds_CanRxAppFlag == CAN_START)
		#endif
		#if((STD_ON == USE_OSEKNM_MODULE) ||(STD_ON == USE_AUTOSARNM_MODULE))
		&&(gCanNm_CanRxAppFlag == CAN_START)
		#endif
		#if((STD_OFF == USE_OSEKNM_MODULE)&&(STD_ON == USE_INDBUSOFF_MODULE))
		&&(gBoff_CanRxAppFlag == CAN_START)
		#endif    
    )
    {
		#if (STD_ON == USE_COM_MODULE)
        Com_RxStart();
		#endif
		gCanRxAppFlag = CAN_START ;
		#if(STD_ON == USE_COM_MODULE)

//		Com_ReceiveSignal(COM_RXSIGHORNCTL,&CanApp_HornCtl);
//		Com_SendSignal(COM_TXSIGTX_SIGNAL_01,&VND_ON);
//
//		Com_ReceiveSignal(COM_RXSIGHORNCTL,&CanApp_HornCtl);
//		Com_ReceiveSignal(COM_RXSIGRFOGLGTCTL_USED2,&CanApp_RFogLgtCtl_USED2);

//		/********************************/
//		Com_ReceiveSignal(COM_RXSIGENGINESPEED,&CanApp_EngineSpeed);
//		Com_ReceiveSignal(COM_RXSIGRNSENSTY,&CanApp_RnSensty);
//		Com_ReceiveSignal(COM_RXSIGACCELERATOR_PEDAL_POSITION_1,&CanApp_Accelerator_Pedal_Position_1);
//		Com_ReceiveSignal(COM_RXSIGCHARGERCHARGINGSTATUS,&CanApp_ChargerChargingStatus);
//		Com_ReceiveSignal(COM_RXSIGCHECKALLLIGHTSCMD,&CanApp_CheckAllLightsCmd);
//		Com_ReceiveSignal(COM_RXSIGELECPARKINGBRAKESTATE,&CanApp_ElecParkingBrakeState);
//		Com_ReceiveSignal(COM_RXSIGTOTALVEHICLEDISTANCE,&CanApp_TotalVehicleDistance);
//		Com_ReceiveSignal(COM_RXSIGTYRESLOSTWARNINGSIG,&CanApp_TyresLostWarningSig);
//		Com_ReceiveSignal(COM_RXSIGPOWERSWITCHCTL,&CanApp_PowerSwitchCtl);
//		/***********************************/
		/*DM01 Trigger test*/
//		if(TxRunningCnt == 100)
//		{
			Test_Trigger = 1;
//			J1939DcmDtcTable[0].J1939DcmDtcStats = 0x01;
//			J1939DcmDtcTable[1].J1939DcmDtcStats = 0x01;
//			J1939DcmDtcTable[2].J1939DcmDtcStats = 0x01;
//			J1939DcmDtcTable[3].J1939DcmDtcStats = 0x01;
//			TxRunningCnt = 0;
//		}

		//COM_ReceiveSigDataIndicate_Req(&CanappL_TurnLgtCmdToIC);
//    	if(E_OK == Com_ReceiveSignal(COM_RXSIGRXTRIGGERCOMMANDID04,&CanappTriggerCommandTxID09))//9
//    	{
//        	//CanIf_Transmit(4,&PduTxDebug);
//    	}

//    	Com_ReceiveSignal(COM_RXSIGRXTRIGGERCOMMANDID13,&CanappTriggerCommandTxID13);	 //13
		#endif
    }
    else
    {
		#if (STD_ON == USE_COM_MODULE)
    	Com_RxStop();
		#endif//000000000000000/.0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000/.0
    	gCanRxAppFlag = CAN_STOP ;
    }

//    /**2021.01.25接收装置板检测程序发送的报文0x18F00117**/
    /*第一字节*/
      COM_ReceiveSigIoHwAb_Di_Channel_PTC10_C4_CTR(&CPPDT_RxcomSignedHighLowTestSignal[RxComLowValid_PTC10_C4_CTR]);
      COM_ReceiveSigIoHwAb_Di_Channel_PTC27_F3_CTR(&CPPDT_RxcomSignedHighLowTestSignal[RxComLowValid_PTC27_F3_CTR]);
      COM_ReceiveSigIoHwAb_Di_Channel_PTB1_F6_CTR(&CPPDT_RxcomSignedHighLowTestSignal[RxComLowValid_PTB1_F6_CTR]);
      COM_ReceiveSigIoHwAb_Di_Channel_PTB0_F5_CTR(&CPPDT_RxcomSignedHighLowTestSignal[RxComLowValid_PTB0_F5_CTR]);
      COM_ReceiveSigIoHwAb_Di_Channel_PTC28_G7_CTR(&CPPDT_RxcomSignedHighLowTestSignal[RxComLowValid_PTC28_G7_CTR]);
      COM_ReceiveSigIoHwAb_Di_Channel_PTC9_G9_CTR(&CPPDT_RxcomSignedHighLowTestSignal[RxComLowValid_PTC9_G9_CTR]);
      COM_ReceiveSigIoHwAbl_PTA8_BrakeSwitch_PinF7(&CPPDT_RxcomSignedHighLowTestSignal[RxComHighValid_PTA8_BrakeSwitch_KEY]);    /*缺失PTA8-F7*/
      COM_ReceiveSigIoHwAb_Di_Channel_PTC8_F4_CTR(&CPPDT_RxcomSignedHighLowTestSignal[RxComLowValid_PTC8_F4_CTR]);
      /*第二字节*/
      COM_ReceiveSigIoHwAb_Di_Channel_PTC29_G8_CTR(&CPPDT_RxcomSignedHighLowTestSignal[RxComLowValid_PTC29_G8_CTR]);
      COM_ReceiveSigIoHwAb_PTA9_KEY_IN_PinB1(&CPPDT_RxcomSignedHighLowTestSignal[RxComHighValid_PTA9_KEY_IN]);
      COM_ReceiveSigIoHwAb_PTA11_KEY_R_PinB2(&CPPDT_RxcomSignedHighLowTestSignal[RxComHighValid_PTA11_KEY_R]);
      COM_ReceiveSigIoHwAbl_PTA12_KEY_ON_PinB4(&CPPDT_RxcomSignedHighLowTestSignal[RxComHighValid_PTA12_KEY_ON]);
      COM_ReceiveSigIoHwAb_PTE25_KEY_Add15_PinB5(&CPPDT_RxcomSignedHighLowTestSignal[RxComHighValid_PTE25_KEY_Add15]);
      COM_ReceiveSigIoHwAb_PTE24_F8_CTR_PinF8(&CPPDT_RxcomSignedHighLowTestSignal[RxComHighValid_PTE24_F8_CTR]);
      COM_ReceiveSigIoHwAb_PTE23_F9_CTR_PinF9(&CPPDT_RxcomSignedHighLowTestSignal[RxComHighValid_PTE23_F9_CTR]);
      COM_ReceiveSigIoHwAbl_PTA13_HORN_CTR_PinF15(&CPPDT_RxcomSignedHighLowTestSignal[RxComLowValid_PTA13_HORN_CTR]);
//     /*第三字节*/
      COM_ReceiveSigCAN_Lin_Detect_State(&CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]);
      COM_ReceiveSigSwitch_Detect_Flg(&CPPDT_TestOrderTestSignal[CPDDT_RX_Switch_Detect_Flg]);
      COM_ReceiveSigVND_Detect_Flg(&CPPDT_TestOrderTestSignal[CPDDT_RX_VND_Detect_Flg]);
      COM_ReceiveSigHC4067_Detect_Flg(&CPPDT_TestOrderTestSignal[CPDDT_RX_HC4067_Detect_Flg]);
      /*第四字节*/
      COM_ReceiveSigFuelSenser_1_Test_Flg(&CPPDT_TestOrderTestSignal[CPDDT_RX_FuelSenser_1_Test_Flg]);
      COM_ReceiveSigFuelSenser_2_Test_flg(&CPPDT_TestOrderTestSignal[CPDDT_RX_FuelSenser_2_Test_flg]);

//      /**2021.01.25接收装置板检测程序发送的报文0x18F00121**/
      COM_ReceiveSigRL2_ADC_Channel_U13_J9(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL8_U13_J9]);  /**缺失第一字节**/
      COM_ReceiveSigRL2_ADC_Channel_U13_NA(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL8_U13_NA]);
      COM_ReceiveSigRL2_ADC_Channel_U12_C6(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDShortCircuit_RL9_U12_C6]);
      COM_ReceiveSigRL2_ADC_Channel_U12_D6D7(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDShortCircuit_RL9_U12_D6D7]);

      /*第二字节*/
      COM_ReceiveSigRL2_ADC_Channel_U14_A20(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL2_U14_A20]);
      COM_ReceiveSigRL2_ADC_Channel_U14_A18(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL2_U14_A18]);
      COM_ReceiveSigRL2_ADC_Channel_U15_C9(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL2_U15_C9]);
      COM_ReceiveSigRL2_ADC_Channel_U15_C8(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL2_U15_C8]);
      /*第三字节*/
      COM_ReceiveSigRL3_ADC_Channel_U16_D12(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL3_U16_D12]);
      COM_ReceiveSigRL2_ADC_Channel_U16_D2(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL2_U16_D2]);
      COM_ReceiveSigRL3_ADC_Channel_U17_B8(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL3_U17_B8]);
      COM_ReceiveSigRL3_ADC_Channel_U17_B7(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL3_U17_B7]);
      /*第四字节*/
      COM_ReceiveSigRL3_ADC_Channel_U18_D8(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL3_U18_D8]);
      COM_ReceiveSigRL3_ADC_Channel_U18_C10(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL3_U18_C10]);
      COM_ReceiveSigRL4_ADC_Channel_U19_C17(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL4_U19_C17]);
      COM_ReceiveSigRL4_ADC_Channel_U19_C15(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL4_U19_C15]);
      /*第五字节*/
      COM_ReceiveSigRL4_ADC_Channel_U20_C7(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL4_U20_C7]);
      COM_ReceiveSigRL4_ADC_Channel_U20_B9(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL4_U20_B9]);
      COM_ReceiveSigRL5_ADC_Channel_U21_A19(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL5_U21_A19]);
      COM_ReceiveSigRL4_ADC_Channel_U21_A14(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL4_U21_A14]);
      /*第六字节*/
      COM_ReceiveSigRL5_ADC_Channel_U22_B15(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL5_U22_B15]);
      COM_ReceiveSigRL5_ADC_Channel_U22_B14(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL5_U22_B14]);
      COM_ReceiveSigRL5_ADC_Channel_U23_J2(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL5_U23_J2]);
      COM_ReceiveSigRL5_ADC_Channel_U23_J3(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL5_U23_J3]);
      /*第七字节*/
      COM_ReceiveSigRL6_ADC_Channel_U24_J1(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL6_U24_J1]);
      COM_ReceiveSigRL6_ADC_Channel_U24_J10(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL6_U24_J10]);
      COM_ReceiveSigRL6_ADC_Channel_U25_J18(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL6_U25_J18]);
      COM_ReceiveSigRL6_ADC_Channel_U25_J13(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL6_U25_J13]);
//      /*第八字节*/
      COM_ReceiveSigRL7_ADC_Channel_U26_J6(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL7_U26_J6]);
      COM_ReceiveSigRL6_ADC_Channel_U26_J7(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL6_U26_J7]);
      COM_ReceiveSigRL7_ADC_Channel_U27_B6(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL7_U27_B6]);
      COM_ReceiveSigRL7_ADC_Channel_U27_B16(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL7_U27_B16]);

 //     static uint8 test;
//      COM_ReceiveSigRL7_ADC_Channel_U27_B6((void*)&test);
//      COM_ReceiveSigRL7_ADC_Channel_U27_B16((void*)&test);

//      /**0x18FE4F0B**/
      COM_ReceiveSigRL7_ADC_Channel_U28_J8(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL7_U28_J8]);  /**缺失第一字节**/
      COM_ReceiveSigRL7_ADC_Channel_U28_J11(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL7_U28_J11]);
      COM_ReceiveSigRL8_ADC_Channel_U29_J4(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL8_U29_J4]);
      COM_ReceiveSigRL8_ADC_Channel_U29_J5(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuit_RL8_U29_J5]);
      /*第二字节*/
      COM_ReceiveSigIoHwAb_Channel_7708_U10_A6(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom7708ShortCircuit_RL10_U10_A6]);
      COM_ReceiveSigIoHwAb_Channel_7708_U10_A12(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom7708ShortCircuit_RL10_U10_A12]);
//      /*第三字节*/
      COM_ReceiveSigIoHwAb_Channel_7708_U10_A9(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom7708ShortCircuit_RL10_U10_A9]);
      /*第四字节*/
      /*第五字节*/
      COM_ReceiveSigIoHwAb_Channel_7708_U11_C16(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom7708ShortCircuit_RL10_U11_C16]);
      COM_ReceiveSigIoHwAb_Channel_7708_U11_A17(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom7708ShortCircuit_RL10_U11_A17]);
//      /*第六字节*/
      COM_ReceiveSigIoHwAb_Channel_7708_U11_G6(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom7708ShortCircuit_RL10_U11_G6]);
      COM_ReceiveSigIoHwAb_Channel_7708_U11_A11(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom7708ShortCircuit_RL10_U11_A11]);
      /*第七字节*/
      COM_ReceiveSigIoHwAb_Channel_7708_U11_C5(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom7708ShortCircuit_RL10_U11_C5]);
      COM_ReceiveSigIoHwAb_Channel_7708_U11_C18(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom7708ShortCircuit_RL10_U11_C18]);
      /*第八字节*/
      COM_ReceiveSigPTE22_21_20_PTA14_FuelSenser_F20(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom_PTE22_21_20_PTA14_FuelSenser_F20]);
      COM_ReceiveSigPTE22_PTA14_FuelSenser_F22(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom_PTE22_PTA14_FuelSenser_F22]);
      COM_ReceiveSigAiIs12vOut_G5(&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom_Ails12vOut_G5]);

      /**2021.01.25接收装置板检测程序发送的报文0xCFE6CEE**/
      /*第一字节*/
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y0(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y0]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y1(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y1]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y2(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y2]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y3(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y3]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y4(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y4]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y5(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y5]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y6(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y6]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y7(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y7]);
      /*第二字节*/
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y8(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y8]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y9(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y9]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y10(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y10]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y11(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y11]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y12(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y12]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y13(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y13]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y14(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y14]);
      COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y15(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_1HC_Y15]);
      /*第三字节*/
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y0(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y0]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y1(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y1]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y2(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y2]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y3(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y3]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y4(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y4]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y5(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y5]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y6(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y6]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y7(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y7]);
      /*第四字节*/
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y8(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y8]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y9(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y9]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y10(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y10]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y11(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y11]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y12(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y12]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y13(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y13]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y14(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y14]);
      COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y15(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_2HC_Y15]);
      /*第五字节*/
      COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y0(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_3HC_Y0]);
      COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y1(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_3HC_Y1]);
      COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y2(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_3HC_Y2]);
      COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y3(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_3HC_Y3]);
      COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y4(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_3HC_Y4]);
      COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y5(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_3HC_Y5]);
      COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y6(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_3HC_Y6]);
      COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y7(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_3HC_Y7]);
      /*第六字节*/
      COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y8(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_3HC_Y8]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y0(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y0]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y1(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y1]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y2(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y2]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y3(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y3]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y4(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y4]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y5(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y5]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y6(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y6]);
      /*第七字节*/
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y7(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y7]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y8(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y8]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y9(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y9]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y10(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y10]);
      COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y11(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_4HC_Y11]);
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y0(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y0]);
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y1(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y1]);
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y2(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y2]);
      /*第八字节*/
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y3(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y3]);
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y4(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y4]);
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y5(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y5]);
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y6(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y6]);
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y7(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y7]);
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y8(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y8]);
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y9(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y9]);
      COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y10(&CPPDT_RxcomHc4067DiagnoseSignal[RxcomHc4067Diagnose_5HC_Y10]);
/********CAN_RX Flag Check END***********************************************************/
}

/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : void CanApp(void)
* Description   : The function is used to main function CAN.
*
* Inputs        : void
*
* Outputs       : void
*
* Limitations   : cycle call
*********************************************************************************************************
END_FUNCTION_HDR */

void CanApp(void) 
{

    CanReadProc();
    CanWriteProc();
    #if(STD_ON == USE_COM_MODULE)
    Com_MainFunctionRx();
    Com_MainFunctionTx();
    #endif
	#if(USE_INDBUSOFF_MODULE == STD_ON)
	BusOffProcFun(0);
	#endif

    #if(USE_UDS_MODULE == STD_ON)
    CanTimeOutCnt();
    /*can tp*/
    CanTp_MainFunction();
    /*DCM*/
    Dcm_MainFunction();
#if (USE_AUTOSARDEM_MODULE == STD_OFF)
    /*DTC*/
    DTC_Collect_MainFun();
#endif

    #endif
    J1939Tp_MainFunction();
	J1939Rm_MainFunction();
    J1939Dcm_MainFunction();

    //test_receive_data = J1939Dcm_DmBuff.DMBuff;
//    if(J1939Dcm_DmBuff.DMBuff[0] == 0xCA && J1939Dcm_DmBuff.DMBuff[1] == 0xFE && J1939Dcm_DmBuff.DMBuff[2] == 0x00)
//    {
//    	Test_Trigger = 1;
//    }

}
