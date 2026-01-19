

/*******************************************************************************
*  Includes
*******************************************************************************/
#include "J1939Tp.h"
//#include "J1939DcmApp_Cfg.h"
/*******************************************************************************
*  Macros
*******************************************************************************/
/******** J1939TP Connnection Management ********/
/* CMDT */
#define TP_CM_RTS          16
#define TP_CM_CTS          17
#define TP_CM_EndOfMsgACK  19
#define TP_CM_ConnAbort    255
/* BAM */
#define TP_CM_BAM          32

/******** J1939TP Connection Management offsets ********/
/* RTS,EndOfACK,BAM */
#define CTRL_BYTE                 0
#define TOTAL_MSG_SIZE_LOW        CTRL_BYTE+1
#define TOTAL_MSG_SIZE_HIGH       CTRL_BYTE+2
#define TOTAL_NUM_OF_PACK         CTRL_BYTE+3
#define MAX_NUM_OF_PACK           CTRL_BYTE+4
#define PGN_LOW                   CTRL_BYTE+5
#define PGN_MIDDLE                CTRL_BYTE+6
#define PGN_HIGH                  CTRL_BYTE+7

/* CTS */
#define NUM_OF_PACK               CTRL_BYTE+1
#define NEXT_PACK_NUM             CTRL_BYTE+2
/* Abort */
#define ABORT_REASON              CTRL_BYTE+1
#define ABORT_REASON_RECONNECTION     1u
#define ABORT_REASON_NORESOURCE       2u
#define ABORT_REASON_TIMEOUT          3u
/******** J1939TP State Machine ********/
#define J1939TP_OFF                    (boolean)0
#define J1939TP_ON                     (boolean)1
#define J1939TP_UNLOCKED               (boolean)0
#define J1939TP_LOCKED                 (boolean)1
/* Transmission State */
#define J1939TP_IDLE                   (uint16)0x0000
#define J1939TP_TXBAM                  (uint16)0x0001 /* BAM */
#define J1939TP_WAITTXBAMDT            (uint16)0x0002 /* BAM */
#define J1939TP_BAMTXFINISHED          (uint16)0x0004 /* BAM */
#define J1939TP_WAITRXCTS              (uint16)0x0008 /* CMDT */
#define J1939TP_WAITTXCMDT             (uint16)0x0010 /* CMDT */
#define J1939TP_WAITRXENDOFACK         (uint16)0x0020 /* CMDT */
#define J1939TP_TXCMDT                 (uint16)0x0040 /* CMDT */
#define J1939TP_TXENDOFACK             (uint16)0x0080 /* CMDT */
#define J1939TP_TXABORT                (uint16)0x0100 /* CMDT */
#define J1939TP_WAITTXCONFIRM          (uint16)0x0200 /* Single frame*/
/* Reception State */
#define J1939TP_RxCMDT                 (uint16)0x0400 /* CMDT */
#define J1939TP_TxEndOfAck             (uint16)0x0800 /* CMDT */
#define J1939TP_RXABORT                (uint16)0x1000 /* CMDT */
#define J1939TP_RxBAMDT                (uint16)0x2000 /* BAM */
#define J1939TP_TxCTS                  (uint16)0x4000 /* CMDT */
#define J1939TP_TxAbort                (uint16)0x8000 

/******** J1939TP Abort Reason ********/
#define J1939TP_ABORT_REASON_BUSY              1
#define J1939TP_ABORT_REASON_RESOUCE           2
#define J1939TP_ABORT_REASON_TIMEOUT           3

#ifdef  J1939TP_FORMAT_SOURCE
/*Start*/
/*******************************************************************************
*  Global Variables (Scope: Local)
*******************************************************************************/  
static VAR(J1939TpState, J1939TP_VAR) gJ1939TpState[J1939TP_CHANNELS]=
{
  {J1939TP_OFF,J1939TP_UNLOCKED,J1939TP_IDLE,0,0}
};
static VAR(uint8, J1939TP_VAR) J1939TpBuffer[J1939TP_CHANNELS][8]={0};
static VAR(uint8, J1939TP_VAR) J1939TpTotalNumOfPackege[J1939TP_CHANNELS];
static VAR(PduLengthType, J1939TP_VAR) J1939TpLengthRemained[J1939TP_CHANNELS];

static VAR(PduLengthType, J1939TP_VAR) J1939TpTotalLength[J1939TP_CHANNELS];
 
static VAR(uint8, J1939TP_VAR) J1939TpSN[J1939TP_CHANNELS];
 
#ifdef J1939TP_CMDT_RXENABLE
static VAR(uint16, J1939TP_VAR) gTotalLength[J1939TP_CHANNELS];
#endif
 
#define PGNID_INT 0xFFFF 
#define PgnId_Init(channel)   gCurrentPgnId[channel]=PGNID_INT

static VAR(PduIdType, J1939TP_VAR)    gCurrentPgnId[J1939TP_CHANNELS];


static VAR(uint8, J1939TP_VAR) J1939TpMaxNumOfPackRx[J1939TP_CHANNELS];

static VAR(uint8, J1939TP_VAR) J1939TpBlockPackRemained[J1939TP_CHANNELS];
static VAR(uint8, J1939TP_VAR) J1939TpMaxPackPerBlock[J1939TP_CHANNELS];
static VAR(uint8, J1939TP_VAR) J1939TpNextNumOfPackTx[J1939TP_CHANNELS];
static VAR(uint16, J1939TP_VAR) J1939TpAbortReason[J1939TP_CHANNELS];

#else

#define PGNID_INT 0xFFFF 
#define PgnId_Init(channel)   gCurrentPgnId[channel]=PGNID_INT

#endif

J1939Com_InfoType J1939Com_RxData[J1939TP_RXPGNNUM];
J1939Com_BuffType J1939Com_RxDataBuffer[J1939TP_RXPGNNUM];
/*End  J1939TP_FORMAT_SOURCE*/ 
/*******************************************************************************
*  Macro Functions (Scope: Local)
*******************************************************************************/  
#define J1939Tp_SetTimer(channel,x) (gJ1939TpState[channel].Timer = (uint16)(x/J1939Tp_Configure.SchedulePeriod))
#define J1939Tp_DecTimer(channel)  (gJ1939TpState[channel].Timer--)
#define J1939Tp_GetTimer(channel)  (gJ1939TpState[channel].Timer)
/******************************************************************************
*  Global Functions (Scope: Local)
******************************************************************************/  
#ifdef J1939TP_RX_ENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_ChannelRxMainFunction( uint8 channel );

#endif

#ifdef J1939TP_TX_ENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_ChannelTxMainFunction( uint8 channel );

#endif

static FUNC(void, J1939TP_CODE) J1939Tp_TimerFunction(void);

#ifdef J1939TP_CMDT_TXENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_RxCTS(uint8 channel, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr);
#endif

#ifdef J1939TP_CMDT_ENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_RxAbort(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr);
#endif

#ifdef J1939TP_TX_ENABLE
FUNC(void, J1939TP_CODE)  J1939Tp_TxDT(uint8 channel,P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) PduInfo);
#endif

#ifdef J1939TP_CMDT_ENABLE
FUNC(void, J1939TP_CODE) J1939Tp_TxAbort(uint8 channel);
#endif

#ifdef J1939TP_RX_ENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_DirectReception(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr);
#endif

#ifdef J1939TP_CMDT_RXENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_RxRTS(uint8 Channel, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr);
#endif

#ifdef J1939TP_BAM_RXENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_RxBAM(uint8 Channel, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr);
#endif

#ifdef J1939TP_RX_ENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_RxDT(uint8 channel,P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr);
#endif

#ifdef J1939TP_CMDT_RXENABLE
FUNC(void, J1939TP_CODE) J1939Tp_TxCTS(uint8 Channel);
FUNC(void, J1939TP_CODE) J1939Tp_TxEndOfAck(uint8 channel);
#endif

/*******************************************************************************
*  for J1939Tp Timeout monitor
*******************************************************************************/ 
#ifdef  J1939TP_FORMAT_SOURCE
/*Start*/
static VAR(uint16, J1939TP_VAR)   J1939Tp_TxTimeOutTime[J1939TP_CHANNELS];
static VAR(uint8, J1939TP_VAR)    J1939Tp_ChannelSendingFlag[J1939TP_CHANNELS];
#endif
/*End*/

#define  J1939Tp_GetTxTOTimer(channel)                 J1939Tp_TxTimeOutTime[channel] 
#define  J1939Tp_GetChannelSendingFlag(channel)        J1939Tp_ChannelSendingFlag[channel] 
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_InitChannel 
* Description:
*    
* Inputs:    -ConfigPtr: Pointer pointing to configuration parameter
*   
*       
* Outputs:    None
*   
* Limitations:Must be called before using any J1939Tp service
*   
********************************************************************
 END_FUNCTION_HDR*/
FUNC(void, J1939TP_CODE) J1939Tp_InitChannel
( 
    uint8  channel
)
{
   gJ1939TpState[channel].Active=J1939TP_ON;
   gJ1939TpState[channel].StateMachine=J1939TP_IDLE;
   gJ1939TpState[channel].AbortReason = 0;
   J1939TpTotalNumOfPackege[channel]=0;
   J1939TpLengthRemained[channel]=0;
   J1939TpTotalLength[channel] = 0;
   
   J1939TpSN[channel]=1;
   PgnId_Init(channel);


   J1939TpMaxNumOfPackRx[channel]=0;

   J1939TpBlockPackRemained[channel]=0;
   J1939TpNextNumOfPackTx[channel]=1;
   J1939TpAbortReason[channel]=0;   
   J1939Tp_TxTimeOutTime[channel]= 0;
   J1939Tp_ChannelSendingFlag[channel]=0;
}


/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_Init 
* Description:
*    
* Inputs:    -ConfigPtr: Pointer pointing to configuration parameter
*   
*       
* Outputs:    None
*   
* Limitations:Must be called before using any J1939Tp service
*   
********************************************************************
 END_FUNCTION_HDR*/
FUNC(void, J1939TP_CODE) J1939Tp_Init
( 
		P2CONST(J1939Tp_ConfigType, AUTOMATIC, AUTOMATIC) ConfigPtr
)
{
   VAR(uint8, J1939TP_VAR) channel;
   (void)ConfigPtr;

   for(channel=0;channel<J1939Tp_Configure.ChannelUsed ;channel++)
   {  
      J1939Tp_InitChannel(channel);  
   }   
}

/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_Shutdown 
* Description:  Set J1939Tp in to J1939TP_OFF state 
*                                  
* Inputs:       - None
*   
*       
* Outputs:      - None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
FUNC(void, J1939TP_CODE) J1939Tp_Shutdown
( 
    void 
)
{
	VAR(uint8, J1939TP_VAR) channel;
	for(channel=0;channel<J1939Tp_Configure.ChannelUsed ;channel++)
	{
		gJ1939TpState[channel].Active=J1939TP_OFF;
	}
    
}
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_GetVersionInfo 
* Description:  Get J1939Tp's version info.
*    
* Inputs:       -versionInfo: Pointer pointing to the version info of Dcm
*   
*       
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#if (J1939TP_VERSION_INFO_API==STD_ON)
FUNC(void, J1939TP_CODE)  J1939Tp_GetVersionInfo
( 
		P2VAR(Std_VersionInfoType, AUTOMATIC, AUTOMATIC) VersionInfo
)
{
    VersionInfo->vendorID =J1939TP_VENDOR_ID;
    VersionInfo->moduleID =J1939TP_MODULE_ID;
    VersionInfo->instanceID= 0;
    VersionInfo->sw_major_version=J1939TP_SW_MAJOR_VERSION;
    VersionInfo->sw_minor_version=J1939TP_SW_MINOR_VERSION;
    VersionInfo->sw_patch_version=J1939TP_SW_PATCH_VERSION;
} 
#endif
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_Transmit 
* Description:  Tranmist TP.CM.BAM or TP.CM.CMDT or direct transmit. 
*               PGN data with dynamic length whose length is shorter
*               than 8 bytes when running and PGN with fixed length
*               bigger than 8 bytes are suitable.
* Inputs:       - TxSduId:Tx PGN's PduId
*               - TxInfoPtr: Pointer pointing to transmitting data info
*                            including data saving addressing and length.
* Outputs:      - E_OK
*               - E_NOT_OK:error happened
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR */
#ifdef J1939TP_TX_ENABLE

FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_Transmit
( 
    PduIdType TxSduId, 
	P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) TxInfoPtr
)
{   
	VAR(uint8, J1939TP_VAR) channel;
	VAR(Std_ReturnType, J1939TP_VAR) result;
	VAR(PduInfoType, J1939TP_VAR) TxPduInfo;
	result=E_OK;


	channel=J1939Tp_Configure.TxPgnTable[TxSduId].Channel;
	if(gJ1939TpState[channel].StateMachine != J1939TP_IDLE)
	{
		result=E_NOT_OK;
	}
	else
	{

		if((TxSduId != 0xFF)&&(TxSduId < J1939Tp_Configure.TxObjNum))
		{
			gCurrentPgnId[channel]  =TxSduId;

			/* J1939Tp is only used for PGN whose data length is longer than 8 */
			if(TxInfoPtr->SduLength<=8)
			{
				/* When it comes to PGN whose data length is longer than 8 bytes
				and dynamic,it is possible that PGN's length is shorter than 8
				bytes when running.In this case, it can also be transmitted by J1939Tp */
				if((J1939Tp_Configure.TxPgnTable[TxSduId].LengthType==J1939TP_DYNAMICLENGHT)||\
				((J1939Tp_Configure.TxPgnTable[TxSduId].LengthType==J1939TP_FIXEDLENGHT) && \
				(J1939Tp_Configure.TxPgnTable[TxSduId].MaxLength==TxInfoPtr->SduLength)))
				{
					TxPduInfo.SduDataPtr=J1939TpBuffer[channel];
					TxPduInfo.SduLength=TxInfoPtr->SduLength;
					gJ1939TpState[channel].StateMachine=J1939TP_WAITTXCONFIRM;
					(void)J1939Tp_CopyTxData(TxSduId,&TxPduInfo,J1939TP_NULL,J1939TP_NULL);
					J1939Tp_TxTimeOutTime[channel]= J1939Tp_ChannelConfig[channel].Ttimeout/J1939Tp_Configure.SchedulePeriod;
					J1939Tp_ChannelSendingFlag[channel]=1;
					result=J1939Tp_CanTransmit(J1939Tp_Configure.TxPgnTable[TxSduId].DirectUnderLayID,&TxPduInfo);
				}
				else
				{
					result=E_NOT_OK;
				}
			}
			/* Fixed length>8 bytes or dynamic length >8 bytes */
			else if( ((J1939Tp_Configure.TxPgnTable[TxSduId].LengthType==J1939TP_DYNAMICLENGHT) && \
			(J1939Tp_Configure.TxPgnTable[TxSduId].MaxLength>=TxInfoPtr->SduLength)) || \
			((J1939Tp_Configure.TxPgnTable[TxSduId].LengthType==J1939TP_FIXEDLENGHT) && \
			(J1939Tp_Configure.TxPgnTable[TxSduId].MaxLength==TxInfoPtr->SduLength)) )
			{
				J1939TpLengthRemained[channel]=TxInfoPtr->SduLength;
				#ifdef J1939TP_BAM_TXENABLE
				if(J1939Tp_Configure.TxPgnTable[TxSduId].TpType==J1939TP_BAM)
				{
					J1939TpBuffer[channel][CTRL_BYTE]=TP_CM_BAM;
					gJ1939TpState[channel].StateMachine=J1939TP_TXBAM;
					J1939TpBuffer[channel][MAX_NUM_OF_PACK]=0xFF;
				}
				else
				#endif
				{
					#ifdef J1939TP_CMDT_TXENABLE
					if(J1939Tp_Configure.TxPgnTable[TxSduId].TpType==J1939TP_CMDT)/* CMDT */
					{
						J1939TpBuffer[channel][CTRL_BYTE]=TP_CM_RTS;
						gJ1939TpState[channel].StateMachine=J1939TP_WAITRXCTS;
						J1939TpBuffer[channel][MAX_NUM_OF_PACK]=J1939Tp_Configure.MaxPackagePerBlock;
						gCurrentChannelId  = channel ;
					}
					else
					#endif
					{
					/*report error here*/
					}
				}


				J1939TpBuffer[channel][ TOTAL_MSG_SIZE_HIGH]=(uint8)((TxInfoPtr->SduLength)>>8);
				J1939TpBuffer[channel][TOTAL_MSG_SIZE_LOW]=(uint8)TxInfoPtr->SduLength;

				if((TxInfoPtr->SduLength%7)==0)
				{
					J1939TpTotalNumOfPackege[channel]=(uint8)(TxInfoPtr->SduLength/7);
				}
				else
				{
					J1939TpTotalNumOfPackege[channel]=(uint8)(TxInfoPtr->SduLength/7)+1;
				}
				J1939TpBuffer[channel][TOTAL_NUM_OF_PACK]=J1939TpTotalNumOfPackege[channel];
				J1939TpBuffer[channel][PGN_LOW]=(uint8)(J1939Tp_Configure.TxPgnTable[TxSduId].Pgn);
				J1939TpBuffer[channel][PGN_MIDDLE]=(uint8)(J1939Tp_Configure.TxPgnTable[TxSduId].Pgn>>8);
				J1939TpBuffer[channel][PGN_HIGH]=(uint8)(J1939Tp_Configure.TxPgnTable[TxSduId].Pgn>>16);
				TxPduInfo.SduDataPtr = &J1939TpBuffer[channel][0];
				TxPduInfo.SduLength = 8;
				J1939Tp_TxTimeOutTime[channel]= J1939Tp_ChannelConfig[channel].Ttimeout/J1939Tp_Configure.SchedulePeriod;
				J1939Tp_ChannelSendingFlag[channel]=1;
				J1939TpSN[channel]=1;/* Sequence number of DT is always started with 1 */
				result=J1939Tp_CanTransmit(J1939Tp_Configure.TxPgnTable[TxSduId].Tp_CMUnderLayID,&TxPduInfo);
			}
			else
			{
				result=E_NOT_OK;
			}
		}
		else
		{
			result=E_NOT_OK;
		}
		if(result == E_NOT_OK)
		{
			J1939Tp_InitChannel(channel);
			J1939Tp_NUSDataConfirm(TxSduId,E_NOT_OK);
		}
		else
		{
		/* do nothing */
		}
	}

	return result;
}
#endif

 
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_CancelTransmitRequest 
* Description:   Cancel Transmit Request
*    
* Inputs:       - TxSduId:Tx PGN's PduId
*   
*       
* Outputs:      - E_OK
*               - E_NOT_OK:error happened
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_TX_ENABLE
FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CancelTransmitRequest
( 
    PduIdType TxSduId 
)
{
	VAR(uint8, J1939TP_VAR) result;
	VAR(uint8, J1939TP_VAR) channel;
    
    channel=J1939Tp_Configure.TxPgnTable[TxSduId].Channel;  
    if(channel<J1939Tp_Configure.ChannelUsed)
    {
      J1939Tp_InitChannel(channel);    
      result=E_OK;
    }
    else
    {
      result=E_NOT_OK;        
    }

    return result;
}
#endif
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_CancelReceiveRequest 
* Description:  Cancel receive request
*    
* Inputs:       - RxSduId:Rx PGN's PduId
*   
*       
* Outputs:      - E_OK
*               - E_NOT_OK:error happened
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_RX_ENABLE
FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CancelReceiveRequest
( 
    PduIdType RxSduId 
)
{
	VAR(uint8, J1939TP_VAR) result;
	VAR(uint8, J1939TP_VAR) channel;
    
    channel=J1939Tp_Configure.RxPgnTable[RxSduId].Channel;  
      
    if(channel < J1939Tp_Configure.ChannelUsed)
    {

      J1939Tp_InitChannel(channel);    
      result=E_OK;
    }
    else
    {
      result=E_NOT_OK;        
    }

    return result;
}
#endif

/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_RxIndication 
* Description:  J1939 Rx Indication.
*    
* Inputs:       - RxSduId:Rx PGN's PduId
*               - PduInfoPtr: Pointer pointing to receiving data info
*                           including data saving addressing and length.
*       
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#if(J1939TP_RXOBJTNUM>0)
FUNC(void, J1939TP_CODE)  J1939Tp_RxIndication
( 
    PduIdType RxPduId, 
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_CBK_DRV_VAR)PduInfoPtr
)
{
  VAR(uint8, J1939TP_VAR) channel;
  VAR(uint8, J1939TP_VAR) TPRxChannelIdIndex;
 
  for(TPRxChannelIdIndex = 0 ; TPRxChannelIdIndex < J1939Tp_Configure.RxObjNum ; TPRxChannelIdIndex++)
  {
	  if(RxPduId == J1939Tp_Configure.J1939Tp_RxPgnMapTable[TPRxChannelIdIndex].DirectUnderLayID )
	  {
		  RxPduId = TPRxChannelIdIndex ;
		  channel=J1939Tp_Configure.J1939Tp_RxPgnMapTable[RxPduId].Channel;
		  break;
	  }
	  else
	  {
		  channel =J1939Tp_Configure.ChannelUsed;
	  }
  }

  if( (RxPduId < J1939Tp_Configure.RxObjNum) 
    && (channel < J1939Tp_Configure.ChannelUsed) 
    && (gJ1939TpState[channel].Active==J1939TP_ON) )
  {

    
	  if(J1939Tp_Configure.J1939Tp_RxPgnMapTable[RxPduId].PgnType==J1939TP_CM)
	  {
  			for(channel= 0;channel < J1939Tp_Configure.ChannelUsed;channel++)
  			{
				switch(gJ1939TpState[channel].StateMachine)
				{
					#ifdef J1939TP_CMDT_TXENABLE
						case J1939TP_WAITRXCTS:
						{
								if(PduInfoPtr->SduDataPtr[CTRL_BYTE]==TP_CM_CTS)
								{
									if(PduInfoPtr->SduDataPtr[NUM_OF_PACK]==0)/* CTS0 */
									{
										J1939Tp_SetTimer(channel,J1939TP_T4_TIMER);
									}
									else
									{
										channel = gCurrentChannelId ;
										gCurrentChannelId = 0;
										J1939Tp_RxCTS(channel,PduInfoPtr);
									}
								}
								else if(PduInfoPtr->SduDataPtr[CTRL_BYTE]==TP_CM_ConnAbort)
								{
								  J1939Tp_InitChannel(channel);
								}
								else
								{
								}
							break;
						}

						case J1939TP_WAITRXENDOFACK:
						{
							if(PduInfoPtr->SduDataPtr[CTRL_BYTE]==TP_CM_EndOfMsgACK)
							{

								//J1939Tp_NUSDataConfirm(PgnId,NTFRSLT_OK); /*fanzhongtao fix*/
								J1939Tp_NUSDataConfirm(gCurrentPgnId[channel],NTFRSLT_OK); /*fanzhongtao fix*/

								J1939Tp_InitChannel(channel);
							}
							else
							{
							/*do nothing*/
							}

							if(PduInfoPtr->SduDataPtr[CTRL_BYTE]==TP_CM_ConnAbort)
							{
								//J1939Tp_NUSDataConfirm(PgnId,NTFRSLT_E_ABORT); /*fanzhongtao fix*/
								J1939Tp_NUSDataConfirm(gCurrentPgnId[channel],NTFRSLT_E_ABORT); /*fanzhongtao fix*/

								J1939Tp_InitChannel(channel);

							}
							else
							{
							/*do nothing*/
							}

							break;
						}


						#endif

					case J1939TP_IDLE:
					{
						#ifdef J1939TP_RX_ENABLE

						#ifdef J1939TP_BAM_RXENABLE
						if(PduInfoPtr->SduDataPtr[CTRL_BYTE]==TP_CM_BAM)
						{
							J1939Tp_RxBAM(channel,PduInfoPtr);
						}
						else
						#endif

						#ifdef J1939TP_CMDT_RXENABLE
						if(PduInfoPtr->SduDataPtr[CTRL_BYTE]==TP_CM_RTS)
						{
							J1939Tp_RxRTS(channel,PduInfoPtr);
						}
						else
						#endif

						#endif
						{
						 /*Report Error Here*/
						}

						break;
					}

						default:
					{
						#ifdef J1939TP_CMDT_ENABLE
							if(PduInfoPtr->SduDataPtr[CTRL_BYTE]==TP_CM_ConnAbort)
							{
								J1939Tp_RxAbort(RxPduId,PduInfoPtr);
							}
							else
							#endif
							{
							}
							break;
					}
				}
  			}
  			            
    } 
    else if(J1939Tp_Configure.J1939Tp_RxPgnMapTable[RxPduId].PgnType==J1939TP_DT)
    {      
        switch(gJ1939TpState[channel].StateMachine)
        {
    				#ifdef J1939TP_RX_ENABLE
    				
    				#ifdef J1939TP_BAM_RXENABLE
    				case J1939TP_RxBAMDT:
    			  {              
    					 J1939Tp_RxDT(channel,PduInfoPtr);
    					 break;
    				}      				
    				#endif
    				
    		    #ifdef J1939TP_CMDT_RXENABLE	
    	      case J1939TP_RxCMDT:
    			  {              
    					 J1939Tp_RxDT(channel,PduInfoPtr);
    					 break;
    				}
    			  #endif
    			  
    				#endif      			  
    			  default:
    			  break; 
        }
    }
    else
    {
    /*report error here*/
    }   
  }
  else
  {
  /*report error here*/
  }
 
}
#endif

/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_TxConfirmation 
* Description:  Means a PGN related data has been sucessfully transmitted.
*    
* Inputs:       - TxPduId:Tx PGN's PduId
*   
*       
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
FUNC(void, J1939TP_CODE) J1939Tp_TxConfirmation
( 
    PduIdType TxPduId 
)
{
	VAR(PduIdType, J1939TP_VAR) PgnId;
	VAR(uint8, J1939TP_VAR)  channel = 0;
	VAR(uint8, J1939TP_VAR)  TPTxChannelIdIndex ;
  /* Reset the channel's TxTimeout timer and clear the sending flag   
     here the  TxPduId is equals to the channel */
    for(TPTxChannelIdIndex = 0 ; TPTxChannelIdIndex < J1939Tp_Configure.TxObjNum ; TPTxChannelIdIndex++)
    {
  	  if(TxPduId == J1939Tp_Configure.TxPduIdChannelMap[TPTxChannelIdIndex].DirectUnderLayID )
  	  {
  		  TxPduId = TPTxChannelIdIndex ;
  		  channel=J1939Tp_Configure.TxPduIdChannelMap[TxPduId].Channel;
  		  channel = gCurrentChannelId ;
  		  gCurrentChannelId = 0;
  		  break;
  	  }
  	  else
  	  {
  		  channel =J1939Tp_Configure.ChannelUsed;
  	  }
    }

     
 
    if(channel < J1939Tp_Configure.ChannelUsed)
    {
      PgnId=gCurrentPgnId[channel];

      J1939Tp_ChannelSendingFlag[channel]=0;
      if( (gJ1939TpState[channel].Active!=J1939TP_OFF) && (PgnId!=PGNID_INT) )
      {
          switch(gJ1939TpState[channel].StateMachine)
          {
              #ifdef J1939TP_BAM_TXENABLE  /* BAM transmision finished */
              case J1939TP_BAMTXFINISHED:
              case J1939TP_WAITTXCONFIRM: 
              {
                  J1939Tp_NUSDataConfirm(PgnId,NTFRSLT_OK);
                  J1939Tp_InitChannel(channel);
                  break;            
              }
              #endif
              
              
              case J1939TP_TXBAM: 
              {
                  J1939Tp_SetTimer(channel,J1939TP_TR_TIMER); 
                  break;            
              }
                 
              #ifdef J1939TP_CMDT_ENABLE
              
              #ifdef J1939TP_CMDT_TXENABLE /* CMDT DT transmision finished */
              case J1939TP_WAITRXENDOFACK: 
              {
                  J1939Tp_SetTimer(channel,J1939TP_T3_TIMER); 

                  /*J1939Tp_NUSDataConfirm(PgnId,NTFRSLT_OK);*/
                  break;            
              }
              #endif            

              #ifdef J1939TP_CMDT_RXENABLE /* CMDT DT transmision finished */            
              case J1939TP_TXENDOFACK:
              {
                  J1939Tp_InitChannel(channel);
                  break;
              }   
              case J1939TP_RxCMDT: 
              {
                  J1939Tp_SetTimer(channel,J1939TP_T2_TIMER);
                  break;
              }
              #endif
              
              case J1939TP_WAITRXCTS: 
              {
                  J1939Tp_SetTimer(channel,J1939TP_T3_TIMER); 
                  break;        
              }

              case J1939TP_TXABORT: 
              {
                  J1939Tp_InitChannel(channel);
                  J1939Tp_NUSDataConfirm(PgnId,NTFRSLT_E_ABORT);
                  break;
              }   
#ifdef J1939TP_CMDT_RXENABLE /* CMDT DT transmision finished */

              case J1939TP_RXABORT: 
              {
                  J1939Tp_InitChannel(channel);
                  J1939Tp_NUSDataIndication(PgnId,NTFRSLT_E_ABORT);
                  break;
              }
#endif
              case J1939TP_TXCMDT:  
              {
                  gJ1939TpState[channel].StateMachine = J1939TP_WAITTXCMDT;
                  J1939Tp_SetTimer(channel,J1939TP_TR_TIMER);  
                  break;        
              }
              break;
              
              #endif
              
              default:
              break;
              
          }
      }
      else
      {
      /*do nothing*/
      } 
    }
    else
    {
     /*Report error here*/
    }
}
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_ChannelRxMainFunction 
* Description:  Sunfunction of J1939Tp_RxMainFunction.Processing recepetion. 
*    
* Inputs:       None
*   
*       
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
static FUNC(void, J1939TP_CODE) J1939Tp_ChannelRxMainFunction
(
    uint8 Channel
)
{
   if(gJ1939TpState[Channel].Active==J1939TP_ON)
   {
        switch(gJ1939TpState[Channel].StateMachine)
        {
            #ifdef J1939TP_CMDT_RXENABLE
            case J1939TP_TxCTS: /* Transmit CTS when received RTS request */
            {   
				        gJ1939TpState[Channel].StateMachine=J1939TP_RxCMDT;
				        
				        gJ1939TpState[Channel].TxActive=0;    
				                   
				        (void)J1939Tp_TxCTS(Channel);
				        
				        break;
            }
            

            case J1939TP_TxEndOfAck: /* Transmit EndOfAck when received last CMDT */
            {
                (void)J1939Tp_TxEndOfAck(Channel);
                gJ1939TpState[Channel].StateMachine=J1939TP_TXENDOFACK;
                break;              
            }

            case J1939TP_TxAbort:
            {
                /*Not realize yet*/
                gJ1939TpState[Channel].StateMachine=J1939TP_RXABORT;                
                (void)J1939Tp_TxAbort(Channel);
				J1939Tp_InitChannel(Channel);/***add by yzl: ****/
                break;
            }
                        
            #endif
            
            default:
            break;
        }                             
   }
   else
   {
    
   }
}

/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_ChannelTxMainFunction 
* Description:  Sunfunction of J1939Tp_TxMainFunction.Processing transmission. 
*    
* Inputs:       None
*   
*       
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
static FUNC(void, J1939TP_CODE) J1939Tp_ChannelTxMainFunction
(
    uint8 channel
)
{
	VAR(PduInfoType, J1939TP_VAR)  PduInfoTemp;
    if(gJ1939TpState[channel].Active==J1939TP_ON)
    {
        if(gJ1939TpState[channel].TxActive==1)
        {
            switch(gJ1939TpState[channel].StateMachine)
            {
                #ifdef J1939TP_CMDT_ENABLE
                case J1939TP_TxAbort:
                {
                    /*Not realize yet*/
                    gJ1939TpState[channel].StateMachine=J1939TP_TXABORT;
                    gJ1939TpState[channel].TxActive=0;
                    (void)J1939Tp_TxAbort(channel);
                    break;
                }
                
                #endif

                #ifdef J1939TP_BAM_TXENABLE
                case J1939TP_WAITTXBAMDT:
                {
                    if(J1939TpLengthRemained[channel]>0)
                    { 
                        J1939TpTotalNumOfPackege[channel]--;
                        if(J1939TpTotalNumOfPackege[channel]!=0)
                        {
                            gJ1939TpState[channel].StateMachine=J1939TP_TXBAM;
                            /*J1939Tp_SetTimer(channel,J1939TP_TR_TIMER);*/
                            PduInfoTemp.SduDataPtr=J1939TpBuffer[channel];
                            PduInfoTemp.SduLength=7;
                            J1939Tp_TxTimeOutTime[channel]= J1939Tp_ChannelConfig[channel].Ttimeout/J1939Tp_Configure.SchedulePeriod;                            
                            J1939Tp_TxDT(channel,&PduInfoTemp);
                            if(J1939TpLengthRemained[channel]>7)
                            {
                              J1939TpLengthRemained[channel]-=7;                                                      
                            }
                            else
                            {
                            /*report error here*/
                            }

                            J1939TpSN[channel]++;                            
                        }
                        else
                        {
                            gJ1939TpState[channel].StateMachine=J1939TP_BAMTXFINISHED;
                            PduInfoTemp.SduDataPtr=J1939TpBuffer[channel];
                            PduInfoTemp.SduLength=J1939TpLengthRemained[channel];
                            J1939Tp_TxTimeOutTime[channel]= J1939Tp_ChannelConfig[channel].Ttimeout/J1939Tp_Configure.SchedulePeriod;                            
                            J1939Tp_TxDT(channel,&PduInfoTemp);
                            J1939TpLengthRemained[channel]=0;                                               
                        }
                        gJ1939TpState[channel].TxActive=0;
                    }
                    
                    break;
                }
                
                #endif

                #ifdef J1939TP_CMDT_TXENABLE
                case  J1939TP_WAITTXCMDT:
                {
                    if(J1939TpMaxNumOfPackRx[channel]!=0)
                    {
                        if(J1939TpSN[channel]<J1939TpTotalNumOfPackege[channel])
                        {
                            PduInfoTemp.SduDataPtr=J1939TpBuffer[channel];
                            PduInfoTemp.SduLength=7;
                            J1939Tp_TxTimeOutTime[channel]= J1939Tp_ChannelConfig[channel].Ttimeout/J1939Tp_Configure.SchedulePeriod;
                            J1939TpMaxNumOfPackRx[channel]--;
                            if(J1939TpMaxNumOfPackRx[channel]==0)
                            {
                                gJ1939TpState[channel].StateMachine=J1939TP_WAITRXCTS;
                                gJ1939TpState[channel].TxActive=0;
                            }
                            else
                            {
                                gJ1939TpState[channel].StateMachine=J1939TP_TXCMDT;
                            }                            
                            
                            
                            J1939Tp_TxDT(channel,&PduInfoTemp);
                            J1939TpLengthRemained[channel]-=7;                            
                            J1939TpSN[channel]++;/* Sequence number of DT is increased by 1*/
                        }
                        else
                        {
                            PduInfoTemp.SduDataPtr=J1939TpBuffer[channel];
                            PduInfoTemp.SduLength=J1939TpLengthRemained[channel];
                            J1939Tp_TxTimeOutTime[channel]= J1939Tp_ChannelConfig[channel].Ttimeout/J1939Tp_Configure.SchedulePeriod;
                            J1939Tp_TxDT(channel,&PduInfoTemp);
                            gJ1939TpState[channel].TxActive=0;
                            gJ1939TpState[channel].StateMachine=J1939TP_WAITRXENDOFACK;
                        }
                    }
                    else
                    {

                    }
                    
                    break;
                }
                
                #endif

                default:
                break;
            }
        }
    }
    else
    {
    }
}


/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_TimerFunction 
* Description:  Sunfunction of J1939Tp_MainFunction.Processing timer. 
*    
* Inputs:       None
*   
*       
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/                                                                      
static FUNC(void, J1939TP_CODE) J1939Tp_TimerFunction(void)
{
  VAR(uint8, J1939TP_VAR) channel;
  for(channel=0; channel < J1939Tp_Configure.ChannelUsed; channel++)
  {
    if(J1939Tp_GetTimer(channel)!=0)
    {
        J1939Tp_DecTimer(channel);                 
        if((gJ1939TpState[channel].StateMachine&J1939TP_TXBAM)!=0)
        {
            if(J1939Tp_GetTimer(channel)<(uint32)((J1939TP_TR_TIMER-J1939TP_TXINTERVAL)/J1939Tp_Configure.SchedulePeriod))
            {
                gJ1939TpState[channel].StateMachine=J1939TP_WAITTXBAMDT;
                gJ1939TpState[channel].TxActive=1;
			    J1939Tp_SetTimer(channel,J1939TP_TR_TIMER);
            }
            else
            {
            }
        }
        else
        {
        }

    }
    else /* Transmit ConnAbort when T1,T2,T3 or T4 timeout */
    {
        #ifdef J1939TP_CMDT_ENABLE
        switch(gJ1939TpState[channel].StateMachine)
        {
            #ifdef J1939TP_CMDT_TXENABLE
            case J1939TP_WAITRXCTS:
            case J1939TP_WAITRXENDOFACK:
            case J1939TP_WAITTXCMDT: 
            
            #endif
            
            #ifdef J1939TP_CMDT_RXENABLE
            case J1939TP_RxCMDT:
            #endif
            gJ1939TpState[channel].StateMachine = J1939TP_TxAbort;
            gJ1939TpState[channel].AbortReason = ABORT_REASON_TIMEOUT; 
            gJ1939TpState[channel].TxActive=1;
            break;
            default:
            break;
        }
        #endif
        
        #ifdef J1939TP_BAM_RXENABLE
        switch(gJ1939TpState[channel].StateMachine)
        {
  			    case J1939TP_RxBAMDT: 
  			    {
  			        J1939Tp_NUSDataIndication(gCurrentPgnId[channel],NTFRSLT_E_TMIEOUT_T1);  			    
  			        J1939Tp_InitChannel(channel);

  			    }
  			    
            break;
            default:
            break;
        }        
  			#endif
    }  

    if( (J1939Tp_GetTxTOTimer(channel)!=0) && (J1939Tp_GetChannelSendingFlag(channel)!=0) )
    {                 
       J1939Tp_GetTxTOTimer(channel)--;
       if(J1939Tp_GetTxTOTimer(channel)==0) 
       {	     
         if(J1939Tp_ChannelConfig[channel].Direct == J1939TP_TX)
         {  
		    #if(J1939TP_TXPGNNUM>0)
         	J1939Tp_NUSDataConfirm(gCurrentPgnId[channel],NTFRSLT_E_NOT_OK); 
			#endif	
         }
         else
         {
		 	#if(J1939TP_RXPGNNUM>0)
         	J1939Tp_NUSDataIndication(gCurrentPgnId[channel],NTFRSLT_E_NOT_OK);	
			#endif	
         }
         J1939Tp_InitChannel(channel);    
       }
       else
       {
       //do nothing
       }   
    }
    else
    {
     //do nothing
    }
    
  }

}
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_MainFunction 
* Description:  Main function of J1939Tp, must be called periodically.
*    
* Inputs:       None
*   
*       
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
FUNC(void, J1939TP_CODE) J1939Tp_MainFunction
( 
    void 
)
{
	VAR(uint8, J1939TP_VAR)  channel;
    
    J1939Tp_TimerFunction(); 
    
    for(channel=0; channel < J1939Tp_Configure.ChannelUsed; channel++)
    {           
        #ifdef J1939TP_RX_ENABLE
        if(J1939Tp_ChannelConfig[channel].Direct == J1939TP_RX) 
        {
            J1939Tp_ChannelRxMainFunction(channel);      
        }
        else
        #endif 
        {
            #ifdef J1939TP_TX_ENABLE
            J1939Tp_ChannelTxMainFunction(channel);
            #endif      
        }
    }    

}
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_RxCTS 
* Description:  Receive TP.CM.CTS.
*    
* Inputs:       - RxSduId:Rx PGN's PduId
*               - RxPduPtr: Pointer pointing to receiving data info
*                           including data saving addressing and length.
*       
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_CMDT_TXENABLE
static FUNC(void, J1939TP_CODE)
J1939Tp_RxCTS(uint8 channel, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr)
{
    
    if(J1939TpSN[channel] == RxPduPtr->SduDataPtr[NEXT_PACK_NUM]) 
    {
        J1939TpMaxNumOfPackRx[channel]=RxPduPtr->SduDataPtr[NUM_OF_PACK];
        gJ1939TpState[channel].StateMachine=J1939TP_WAITTXCMDT;
        J1939Tp_SetTimer(channel,J1939TP_TR_TIMER);
        gJ1939TpState[channel].TxActive=1;        
    } 
    else 
    {
        gJ1939TpState[channel].StateMachine = J1939TP_TxAbort;
        gJ1939TpState[channel].AbortReason = ABORT_REASON_NORESOURCE;
        gJ1939TpState[channel].TxActive=1;    
    }
}
#endif
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_RxAbort 
* Description:  Receive TP.CM.ConnAbort.
*    
* Inputs:       - RxSduId:Rx PGN's PduId
*               - RxPduPtr: Pointer pointing to receiving data info
*                           including data saving addressing and length.
*               
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_CMDT_ENABLE
static FUNC(void, J1939TP_CODE)
J1939Tp_RxAbort(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr)
{
    
}
#endif
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_TxDT 
* Description:  Tranmistting TP.DT
*    
* Inputs:       - channel: The Tx channel
*               - PduInfo: Pointer pointing to transmitting data info
*                           including data saving addressing and length.*   
*       
* Outputs:      - E_OK
*               - E_NOT_OK:error happened
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_TX_ENABLE
FUNC(void, J1939TP_CODE)
J1939Tp_TxDT(uint8 channel,P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) PduInfo)
{
	P2VAR(uint8, AUTOMATIC, AUTOMATIC) PtrTemp;
    VAR(uint16, J1939TP_VAR) DataIndex;
    VAR(PduIdType, J1939TP_VAR) TxPduId;

    TxPduId= gCurrentPgnId[channel];
    PtrTemp=PduInfo->SduDataPtr;
    if(TxPduId!=PGNID_INT)
    {
      PduInfo->SduDataPtr[CTRL_BYTE]=J1939TpSN[channel];
      PduInfo->SduDataPtr+=1;
      (void)J1939Tp_CopyTxData(TxPduId,PduInfo,J1939TP_NULL,J1939TP_NULL);
      PduInfo->SduDataPtr=PtrTemp;
      PduInfo->SduLength+=1;
      #ifdef J1939TP_ENABLE_FILLEDUNUSED
      if(PduInfo->SduLength<8) 
      {
        for(DataIndex=PduInfo->SduLength;DataIndex<8;DataIndex++) 
        {
           PduInfo->SduDataPtr[DataIndex] = J1939Tp_Configure.UnusedByteFilled;
        }
        PduInfo->SduLength=8;         
      }
      else
      {
      /*do nothing*/
      }
      #endif
      J1939Tp_ChannelSendingFlag[channel]=1;
      
      (void)J1939Tp_CanTransmit(J1939Tp_Configure.TxPgnTable[TxPduId].Tp_DTUnderLayID,PduInfo);   
    }
    else
    {
    }
}
#endif
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_TxAbort 
* Description:  Transmitting TP.CM.ConnAbort.
*    
* Inputs:       None
*   
* Outputs:      - E_OK
*               - E_NOT_OK:error happened*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_CMDT_ENABLE
FUNC(void, J1939TP_CODE) J1939Tp_TxAbort(uint8 channel)
{

	VAR(PduInfoType, J1939TP_VAR) PduInfo;
	VAR(PduIdType, J1939TP_VAR) TxPduId;
    
    TxPduId = gCurrentPgnId[channel];
    PduInfo.SduDataPtr=J1939TpBuffer[channel];
    PduInfo.SduLength=8;  
       
    J1939TpBuffer[channel][CTRL_BYTE] = TP_CM_ConnAbort;
    J1939TpBuffer[channel][ABORT_REASON] = gJ1939TpState[channel].AbortReason;                       
    J1939TpBuffer[channel][2]=0xFF;
    J1939TpBuffer[channel][3]=0xFF;
    J1939TpBuffer[channel][4]=0xFF;            
    J1939TpBuffer[channel][PGN_LOW]=(uint8)(J1939Tp_Configure.TxPgnTable[TxPduId].Pgn);   
    J1939TpBuffer[channel][PGN_MIDDLE]=(uint8)(J1939Tp_Configure.TxPgnTable[TxPduId].Pgn>>8);
    J1939TpBuffer[channel][PGN_HIGH]=(uint8)(J1939Tp_Configure.TxPgnTable[TxPduId].Pgn>>16);
    J1939Tp_ChannelSendingFlag[channel]=1;              
    J1939Tp_TxTimeOutTime[channel]= J1939Tp_ChannelConfig[channel].Ttimeout/J1939Tp_Configure.SchedulePeriod;
    (void)J1939Tp_CanTransmit(J1939Tp_Configure.TxPgnTable[TxPduId].Tp_CMUnderLayID,&PduInfo);       
}
#endif
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_DirectReception 
* Description:  Direct recept a PGN's data whose length is dynamic and
                shorter than 8 bytes when running.
*    
* Inputs:       - RxSduId:Rx PGN's PduId
*               - RxPduPtr: Pointer pointing to receiving data info
*                           including data saving addressing and length.
*       
* Outputs:      None
*   
* Limitations:  It is not suitable for PGN whose length is fixed and shorter 
*               than 8 bytes.
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_RX_ENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_DirectReception(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr)
{
	/******RxPduId is TPRxChannelIdIndex****/
  if(J1939Tp_FrameIndication(RxPduId,RxPduPtr->SduLength,J1939TP_NULL)==BUFREQ_OK)
  {
	  RxPduId = J1939Tp_Configure.J1939Tp_RxPgnMapTable[RxPduId].ReqIDType; /**specific request OR gloable request***/
	  (void)J1939Tp_CopyRxData(RxPduId,RxPduPtr,J1939TP_NULL);
      J1939Tp_NUSDataIndication(RxPduId,NTFRSLT_OK);
  }
  else
  {
  }


}
#endif
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_RxRTS 
* Description:  Receiving TP.CM.RTS
*    
* Inputs:       - Channel: J1939Tp Logic Channel
*               - RxPduPtr: Pointer pointing to receiving data info
*                           including data saving addressing and length.
*   
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_CMDT_RXENABLE
FUNC(void, J1939TP_CODE) J1939Tp_RxRTS
(
    uint8 Channel, 
	P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr
)
{
	VAR(uint32, J1939TP_VAR) tempPGN;
	VAR(PduInfoType, J1939TP_VAR) PduInfoTemp;
	VAR(uint16, J1939TP_VAR) i;
	VAR(BufReq_ReturnType, J1939TP_VAR) ReqResult;

    tempPGN=((uint32)RxPduPtr->SduDataPtr[PGN_HIGH]<<16)|\
		    ((uint32)RxPduPtr->SduDataPtr[PGN_MIDDLE]<<8)|\
			((uint32)RxPduPtr->SduDataPtr[PGN_LOW]);
    for(i = 0;i < J1939Tp_Configure.RxPgnNum; i++)
    {
        
        if( (tempPGN == J1939Tp_Configure.RxPgnTable[i].Pgn) 
           && (J1939Tp_Configure.RxPgnTable[i].TpType == J1939TP_CMDT) 
           && (J1939Tp_Configure.RxPgnTable[i].Channel == Channel) )
        {
		       	gCurrentPgnId[Channel] = i;
            PduInfoTemp.SduLength = ((uint16)RxPduPtr->SduDataPtr[TOTAL_MSG_SIZE_HIGH]<<8)
                                     | ((uint16)RxPduPtr->SduDataPtr[TOTAL_MSG_SIZE_LOW]);
                                    
                                    
          	if( ((J1939Tp_Configure.RxPgnTable[i].LengthType == J1939TP_DYNAMICLENGHT)
          	  && (PduInfoTemp.SduLength <= J1939Tp_Configure.RxPgnTable[i].MaxLength)) 
          	  || ((J1939Tp_Configure.RxPgnTable[i].LengthType == J1939TP_FIXEDLENGHT)
          	  && (PduInfoTemp.SduLength == J1939Tp_Configure.RxPgnTable[i].MaxLength))) 
          	{
                if(PduInfoTemp.SduLength % 7 == 0) 
                {
                    J1939TpTotalNumOfPackege[Channel] = (PduInfoTemp.SduLength / 7);
                
                } 
                else 
                {
                    J1939TpTotalNumOfPackege[Channel] = ((PduInfoTemp.SduLength / 7) + 1);
                }
                
                if(J1939TpTotalNumOfPackege[Channel] == RxPduPtr->SduDataPtr[TOTAL_NUM_OF_PACK]) 
                {
                    gTotalLength[Channel] = PduInfoTemp.SduLength;
                    
                    ReqResult = J1939Tp_FrameIndication(gCurrentPgnId[Channel], PduInfoTemp.SduLength, J1939TP_NULL);
                    
                    if(ReqResult==BUFREQ_OK) 
                    {
                        J1939TpNextNumOfPackTx[Channel] = 1;
                        
                        J1939TpTotalLength[Channel] = PduInfoTemp.SduLength;
                        
                        J1939TpLengthRemained[Channel] = PduInfoTemp.SduLength;
                        
                        J1939TpMaxPackPerBlock[Channel] = RxPduPtr->SduDataPtr[MAX_NUM_OF_PACK]; 
                        
                        if(J1939TpMaxPackPerBlock[Channel] > J1939Tp_Configure.PackageNumPerBlock) 
                        {
        				            J1939TpMaxPackPerBlock[Channel] = J1939Tp_Configure.PackageNumPerBlock;
                        } 
                        else 
                        {
                        }
                        
        				        if(J1939TpTotalNumOfPackege[Channel]<J1939TpMaxPackPerBlock[Channel])
        				        {		          
        				            J1939TpMaxPackPerBlock[Channel] = J1939TpTotalNumOfPackege[Channel];
        				        }
        				        else
        				        {
        				        }                    
                        
                        J1939TpBlockPackRemained[Channel] = J1939TpMaxPackPerBlock[Channel];
          
                        J1939Tp_SetTimer(Channel,J1939TP_TR_TIMER);
                        
                        gJ1939TpState[Channel].StateMachine = J1939TP_TxCTS;
                        
                        J1939TpSN[Channel] = 1;
                    }
                    else if(ReqResult==BUFREQ_E_BUSY)
                    {
                        J1939TpAbortReason[Channel] = J1939TP_ABORT_REASON_BUSY;
                        gJ1939TpState[Channel].StateMachine = J1939TP_TxAbort;  
                        J1939Tp_SetTimer(Channel,J1939TP_TR_TIMER);
                    }   
                    else
                    {
                    }      
                } 
                else
                {
                    J1939Tp_InitChannel(Channel);
                }
                        	  
          	} 
          	else 
          	{
          	/*Report Error here**/
          	}

            break;
        }
        else
        {
        }
	}
}
#endif
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_RxBAM 
* Description:  Receiving TP.CM.BAM
*    
* Inputs:       - RxSduId:Rx PGN's PduId
*               - RxPduPtr: Pointer pointing to receiving data info
*                           including data saving addressing and length.
*       
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_BAM_RXENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_RxBAM
(
    uint8 Channel, 
	P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr
)
{
	VAR(uint32, J1939TP_VAR) tempPGN;
	VAR(PduInfoType, J1939TP_VAR) PduInfoTemp;
	VAR(uint16, J1939TP_VAR) i;

    tempPGN=((uint32)RxPduPtr->SduDataPtr[PGN_HIGH]<<16)|\
        ((uint32)RxPduPtr->SduDataPtr[PGN_MIDDLE]<<8)|\
    	((uint32)RxPduPtr->SduDataPtr[PGN_LOW]);
    	
    for(i=0;i < J1939Tp_Configure.RxPgnNum;i++)
    {
        if( (tempPGN==J1939Tp_Configure.RxPgnTable[i].Pgn) 
            && (J1939Tp_Configure.RxPgnTable[i].TpType == J1939TP_BAM) 
            && (Channel == J1939Tp_Configure.RxPgnTable[i].Channel) )
        {
            gCurrentPgnId[Channel] =i;
          	PduInfoTemp.SduLength=((uint16)RxPduPtr->SduDataPtr[TOTAL_MSG_SIZE_HIGH]<<8) 
          	                     | ((uint16)RxPduPtr->SduDataPtr[TOTAL_MSG_SIZE_LOW]);
          	                     
          	                     
            if(PduInfoTemp.SduLength % 7 == 0) 
            {
                J1939TpTotalNumOfPackege[Channel] = (PduInfoTemp.SduLength / 7);

            } 
            else 
            {
                J1939TpTotalNumOfPackege[Channel] = ((PduInfoTemp.SduLength / 7) + 1);
            }

            if(J1939TpTotalNumOfPackege[Channel] == RxPduPtr->SduDataPtr[TOTAL_NUM_OF_PACK]) 
            {
            
              	if( ((J1939Tp_Configure.RxPgnTable[i].LengthType == J1939TP_DYNAMICLENGHT)
              	  && (PduInfoTemp.SduLength <= J1939Tp_Configure.RxPgnTable[i].MaxLength)) 
              	  || ((J1939Tp_Configure.RxPgnTable[i].LengthType == J1939TP_FIXEDLENGHT)
              	  && (PduInfoTemp.SduLength == J1939Tp_Configure.RxPgnTable[i].MaxLength))) 
              	{
                    if( J1939Tp_FrameIndication(gCurrentPgnId[Channel], 
                        PduInfoTemp.SduLength, J1939TP_NULL) == BUFREQ_OK) 
                    {
                        gJ1939TpState[Channel].StateMachine=J1939TP_RxBAMDT;
                        J1939TpLengthRemained[Channel]=PduInfoTemp.SduLength;
                        J1939Tp_SetTimer(Channel,J1939TP_T1_TIMER);
                    }
                    else
                    {
                    }    	
              	} 
              	else
              	{     
                /*report error here*/
              	}      
            
            } 
            else 
            {
                J1939Tp_InitChannel(Channel);
            }
        	                     

        	  break;
        }
        else
        {
        /*report error here*/
        }
    }
}
#endif
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_RxDT 
* Description:  Receiving TP.DT
*    
* Inputs:       - channel: Rx channel
*               - RxPduPtr: Pointer pointing to receiving data info
*                           including data saving addressing and length.
*       
* Outputs:      None
*   
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_RX_ENABLE
static FUNC(void, J1939TP_CODE) J1939Tp_RxDT
(
    uint8 channel, 
	P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) RxPduPtr
)
{
	VAR(PduInfoType, J1939TP_VAR) PduInfoTemp;

    if(J1939TpSN[channel] == RxPduPtr->SduDataPtr[0]) 
    {
        if(J1939TpSN[channel] == J1939TpTotalNumOfPackege[channel])/*package num == received package num*/
        {
        
            PduInfoTemp.SduLength = J1939TpLengthRemained[channel];
            PduInfoTemp.SduDataPtr = RxPduPtr->SduDataPtr + 1;
            (void)J1939Tp_CopyRxData(gCurrentPgnId[channel], &PduInfoTemp, J1939TP_NULL);
            J1939Tp_NUSDataIndication(gCurrentPgnId[channel], NTFRSLT_OK);/*J1939Com_RxData[Id].NewDataFlag = 1;*/
            
            if(gJ1939TpState[channel].StateMachine == J1939TP_RxBAMDT) /* BAM reception finished */
            {
                J1939Tp_InitChannel(channel);
            }
            else /* CMDT DT reception finished */
            {
                #ifdef  J1939TP_CMDT_RXENABLE
                gJ1939TpState[channel].StateMachine = J1939TP_TxEndOfAck;
                J1939Tp_SetTimer(channel, J1939TP_TR_TIMER);
                #endif
            }    
        } 
        else 
        {
            J1939TpSN[channel]++;
            PduInfoTemp.SduLength = 7;
            PduInfoTemp.SduDataPtr = RxPduPtr->SduDataPtr + 1;
            (void)J1939Tp_CopyRxData(gCurrentPgnId[channel], &PduInfoTemp, J1939TP_NULL);
            J1939TpNextNumOfPackTx[channel]++;
            J1939TpLengthRemained[channel] -= 7;
            #ifdef J1939TP_CMDT_RXENABLE
            if(J1939TpBlockPackRemained[channel] > 0)
            {
                J1939TpBlockPackRemained[channel]--;
                if(J1939TpBlockPackRemained[channel] == 0)
                {
                    gJ1939TpState[channel].StateMachine = J1939TP_TxCTS;
    				        gJ1939TpState[channel].TxActive = 1;
    				        J1939Tp_SetTimer(channel, J1939TP_TR_TIMER);
                } 
                else
                {
                  
                      J1939Tp_SetTimer(channel,J1939TP_T1_TIMER);
                }
            }
            else
            #endif
    	      {
    	    	  J1939Tp_SetTimer(channel, J1939TP_T1_TIMER);
            }            
        }    
    } 
    else
    {
        J1939TpAbortReason[channel] = J1939TP_ABORT_REASON_BUSY;
        gJ1939TpState[channel].StateMachine = J1939TP_TxAbort;   
        J1939Tp_SetTimer(channel,J1939TP_TR_TIMER);  
    }
}
#endif
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_TxCTS 
* Description:  Transmitting TP.CM.CTS
*    
* Inputs:      - channel: Rx channel
               - NumOfPackage: How many packages that ECU allow transmiting
*                              side to transmit.
*              - NextNumOfPackage: Next SN of package
*              - PGN: Page Number
*
* Outputs:     - E_OK
*              - E_NOT_OK:error happened
*   
* Limitations: None
*   
********************************************************************
 END_FUNCTION_HDR*/
#ifdef J1939TP_CMDT_RXENABLE
FUNC(void, J1939TP_CODE) J1939Tp_TxCTS(uint8 Channel)
{    

   
	VAR(PduInfoType, J1939TP_VAR) PduInfoTemp;
         
    VAR(uint8, J1939TP_VAR) BufferTemp[8];
    
    VAR(uint32, J1939TP_VAR) PGN = J1939Tp_Configure.RxPgnTable[gCurrentPgnId[Channel]].Pgn;
    
    VAR(PduIdType, J1939TP_VAR) CmId= J1939Tp_Configure.RxPgnTable[gCurrentPgnId[Channel]].CmId;
    

    if(J1939TpTotalNumOfPackege[Channel]<J1939TpMaxPackPerBlock[Channel])
    {		          
        J1939TpMaxPackPerBlock[Channel] = J1939TpTotalNumOfPackege[Channel];
    }
    else
    {
    }    
     
    J1939TpBlockPackRemained[Channel] = J1939TpMaxPackPerBlock[Channel];
    
    PduInfoTemp.SduDataPtr = &BufferTemp[0];
    
    PduInfoTemp.SduLength = 8;
    
    PduInfoTemp.SduDataPtr[CTRL_BYTE] = TP_CM_CTS;
    
    PduInfoTemp.SduDataPtr[NUM_OF_PACK] = J1939TpMaxPackPerBlock[Channel];
    
    PduInfoTemp.SduDataPtr[NEXT_PACK_NUM] = J1939TpNextNumOfPackTx[Channel];
    
    PduInfoTemp.SduDataPtr[3] = 0xFF;
    
    PduInfoTemp.SduDataPtr[4] = 0xFF;    
        
    PduInfoTemp.SduDataPtr[PGN_LOW] = (uint8)(PGN);
    
    PduInfoTemp.SduDataPtr[PGN_MIDDLE] = (uint8)(PGN>>8);
    
    PduInfoTemp.SduDataPtr[PGN_HIGH] = (uint8)(PGN>>16);
        
    J1939Tp_ChannelSendingFlag[Channel] = 1;      
            
    J1939Tp_TxTimeOutTime[Channel] = J1939Tp_ChannelConfig[Channel].Ttimeout/J1939Tp_Configure.SchedulePeriod;
    gCurrentChannelId = Channel;
    (void)J1939Tp_CanTransmit(CmId,&PduInfoTemp);

}
/* BEGIN_FUNCTION_HDR
********************************************************************
* Function Name:J1939Tp_TxEndOfAck 
* Description:  Transmitting TP.CM.EndOfAck
*    
* Inputs:       - channel: channel which would like to end the connection
                - TotalMsgSize: Total number of bytes ECU received
*               - TotalNumberOfPack:Total number of packages ECU received
*               - PGN: Page Number
*       
* Outputs:      - E_OK
*               - E_NOT_OK:error happened
* Limitations:  None
*   
********************************************************************
 END_FUNCTION_HDR*/
FUNC(void, J1939TP_CODE) J1939Tp_TxEndOfAck(uint8 channel)
{ 
	VAR(PduInfoType, J1939TP_VAR) PduInfoTemp;
	VAR(uint8, J1939TP_VAR) BufferTemp[8];
	VAR(PduIdType, J1939TP_VAR) CmId;
    
    CmId= J1939Tp_Configure.RxPgnTable[gCurrentPgnId[channel]].CmId; 
           
    PduInfoTemp.SduDataPtr=BufferTemp;
    
    PduInfoTemp.SduLength=8;
    
    BufferTemp[CTRL_BYTE]=TP_CM_EndOfMsgACK;
    
    BufferTemp[TOTAL_MSG_SIZE_LOW]=(uint8)(J1939TpTotalLength[channel]);
    
    BufferTemp[TOTAL_MSG_SIZE_HIGH]=(uint8)(J1939TpTotalLength[channel]>>8);
    
    BufferTemp[TOTAL_NUM_OF_PACK]=J1939TpTotalNumOfPackege[channel];

    BufferTemp[4] = 0xFF;
    
    BufferTemp[PGN_LOW]=(uint8)(J1939Tp_Configure.RxPgnTable[gCurrentPgnId[channel]].Pgn); 
    
    BufferTemp[PGN_MIDDLE]=(uint8)(J1939Tp_Configure.RxPgnTable[gCurrentPgnId[channel]].Pgn>>8);
    
    BufferTemp[PGN_HIGH]=(uint8)(J1939Tp_Configure.RxPgnTable[gCurrentPgnId[channel]].Pgn>>16);
    gCurrentChannelId = channel;
    (void)J1939Tp_CanTransmit(CmId,&PduInfoTemp);

    
}
#endif

