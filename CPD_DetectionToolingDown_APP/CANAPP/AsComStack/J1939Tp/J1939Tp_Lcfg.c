

/*******************************************************************************
*  Includes
*******************************************************************************/
#include "J1939Tp.h"
#include "J1939Dcm_Cbk.h"


#if (J1939TP_TXPGNNUM>0)
CONST(J1939Tp_TxPgnType, J1939TP_CONST)  J1939Tp_TxPgnTable[J1939TP_TXPGNNUM]=
{
  {J1939TP_BAM,7/*DirectID*/,17/*CMID*/,18/*DTID*/,J1939TP_DYNAMICLENGHT,100,0xFECA,0,0},/*0xFECA*/

};
#endif

#if (J1939TP_TXOBJTNUM>0)
CONST(J1939Tp_TxChannelMapType, J1939TP_CONST) J1939Tp_TxPduIdChannelMapTable[J1939TP_TXOBJTNUM]=
{
	/*31*/  {0,7}, //DM01
	/*31*/  {0,17}, //DM01
	/*31*/  {0,18}, //DM01
};
#endif

#if(J1939TP_RXPGNNUM>0)

CONST(J1939Tp_RxPgnType, J1939TP_CONST) J1939Tp_RxPgnTable[J1939TP_RXPGNNUM]=
{
  {J1939TP_BAM,J1939TP_FIXEDLENGHT,0,0xFFFF,255,255,255}, //DM010x1cecc2f4
  {J1939TP_BAM,J1939TP_DYNAMICLENGHT,100,0xFEEC,0,1,0}, //DM01
  {J1939TP_BAM,J1939TP_DYNAMICLENGHT,100,0xFFEC,0,1,0}, //DM01

};
#endif
#if(J1939TP_RXOBJTNUM>0)
CONST(J1939Tp_RxPgnMapType, J1939TP_CONST) J1939Tp_RxPgnMap[J1939TP_RXOBJTNUM] =
{
	/*26*/  {1,0,J1939TP_CM}, //CM_RTS(Gloable)
	/*26*/  {1,1,J1939TP_CM}, //CM_RTS(Special)
	/*26*/  {1,2,J1939TP_DT}, //CM_DT(Gloable)
	/*26*/  {1,3,J1939TP_DT}, //CM_DT(Special)

};
#endif

CONST(J1939Tp_ChannelConfigType, J1939TP_CONST) J1939Tp_ChannelConfig[J1939TP_CHANNELS] =
{ 
  {J1939TP_TX, 20},
  {J1939TP_RX, 20},/*56*/
};
FUNC(BufReq_ReturnType, J1939TP_CODE) PduR_J1939TpStartOfReception
(
    PduIdType Id,
    PduLengthType TpSduLength,
    P2VAR(PduLengthType, AUTOMATIC, AUTOMATIC) bufferSizePtr
)
{
    BufReq_ReturnType result=BUFREQ_E_NOT_OK;

    PduInfoType Buffer = {0};
    if(Id ==0)
    {
    	result = J1939Dcm_StartOfReception(0,&Buffer,TpSduLength,bufferSizePtr);
    }
    else
    {
    	if(TpSduLength < J1939TP_RXCOMPGN_MAXDATALENGTH)
    	{
			J1939Com_RxData[Id].Channel = Id;
			//J1939Com_RxData[Id].RxPgn = J1939Tp_RxPgnTable[Id].Pgn;
			J1939Com_RxData[Id].ComPgnInfo.SduDataPtr= J1939Com_RxDataBuffer[Id].PgnInfoBuff;
			J1939Com_RxData[Id].ComPgnInfo.SduLength = TpSduLength;
			result=BUFREQ_OK;
    	}
    }
    return result;
}
FUNC(BufReq_ReturnType, J1939TP_CODE) PduR_J1939TpCopyRxData
(
    PduIdType Id,
    P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) info,
    P2VAR(PduLengthType, AUTOMATIC, AUTOMATIC) bufferSizePtr
)
{
	BufReq_ReturnType result = BUFREQ_E_NOT_OK;
	uint8 i = 0;
    if(Id ==0)
    {
    	J1939Dcm_CopyRxData(0,info,bufferSizePtr);
    	result = BUFREQ_OK;
    }
    else
    {
    	if(J1939Com_RxData[Id].Channel == Id)
    	{
    		for(i = 0;i < info->SduLength;i++)
			{
    			J1939Com_RxData[Id].ComPgnInfo.SduDataPtr[i] = info->SduDataPtr[i];
			}
    		J1939Com_RxData[Id].ComPgnInfo.SduDataPtr += info->SduLength;
        	result = BUFREQ_OK;
    	}
    }

	return result;

}
FUNC(void, J1939TP_CODE) PduR_J1939TpRxIndication
(
    PduIdType Id,
    NotifResultType Result
)
{
	if(Id == 0)
	{
		J1939Dcm_TpRxIndication(Id,Result);
	}
	else
	{
		J1939Com_RxData[Id].ComPgnInfo.SduDataPtr= J1939Com_RxDataBuffer[Id].PgnInfoBuff;
		J1939Com_RxData[Id].NewDataFlag = 1;
	}

}


FUNC(BufReq_ReturnType, J1939TP_CODE) PduR_J1939TpCopyTxData
(
    PduIdType Id,
    P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) info,
    P2VAR(RetryInfoType, AUTOMATIC, AUTOMATIC) retry,
    P2VAR(PduLengthType, AUTOMATIC, AUTOMATIC) availableDataPtr
)
{
	BufReq_ReturnType result = BUFREQ_OK;
	return result;
}


FUNC(void, J1939TP_CODE) PduR_J1939TpTxConfirmation
(
    PduIdType PduId, 
    NotifResultType Result
)
{

}


extern FUNC(BufReq_ReturnType, J1939TP_CODE) J1939User_CopyTxData
( PduIdType id,
  P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC) info,
  P2VAR(RetryInfoType, AUTOMATIC, AUTOMATIC) retry,
  P2VAR(PduLengthType, AUTOMATIC, AUTOMATIC) availableDataPtr
);

extern FUNC(void, J1939TP_CODE) J1939User_TpTxConfirmation( PduIdType id, Std_ReturnType result );



CONST(J1939Tp_ConfigType, J1939TP_CONST) J1939Tp_Configure =
{
    J1939TP_MAIN_FUNCTION_PERIOD,/*Schedule Period:ms*/
    J1939TP_CHANNELS,/*J1939Tp Channels used*/
    J1939TP_MAX_PACKETS_PER_BLOCK,/*Max Package In CTS*/
    J1939TP_PACKETS_PER_BLOCK,/*Package In CTS*/
    J1939TP_UNUSEDBYTE,/*Fill Unused Byre*/
    J1939TP_TXPGNNUM,/*PGN Sent by J1939Tp*/
    J1939TP_TXOBJTNUM,/*Ipdu Sent by J1939Tp*/    
    J1939TP_RXPGNNUM,/*PGN Received by J1939Tp*/
    J1939TP_RXOBJTNUM,/*Ipdu Received by J1939Tp*/
	PduR_J1939TpStartOfReception,/*StartOfReception Function Point*/
	PduR_J1939TpCopyRxData,//J1939Dcm_CopyRxData,/*Copy Rx Data Function Point*/
	PduR_J1939TpRxIndication,/*Rx Indication Function Point*/
	CanIf_Transmit,/*TransmitFunction*/
	J1939Dcm_CopyTxData,/*Copy Tx Data Function Point*/
	J1939Dcm_TpTxConfirmation,//J1939Dcm_TpTxConfirmation, /*Tx Confirmation Function Point*/
    #if (J1939TP_TXPGNNUM>0)
    J1939Tp_TxPgnTable,/*Tx PGN Information Table*/   
    #else
    NULL_PTR,
    #endif
    #if (J1939TP_TXOBJTNUM>0) 
    J1939Tp_TxPduIdChannelMapTable, 
    #else
    NULL_PTR,
    #endif    
    #if(J1939TP_RXPGNNUM>0)
    J1939Tp_RxPgnTable,/*Rx PGN Information Table*/
    #else
    NULL_PTR,
    #endif
    #if(J1939TP_RXOBJTNUM>0)
    J1939Tp_RxPgnMap  /*Rx Object Mapping Information Table*/
    #else
    NULL_PTR
    #endif
};

#ifndef  J1939TP_FORMAT_SOURCE
/*Start*/
/*******************************************************************************
*  Global Variables (Scope: Local)
*******************************************************************************/  
VAR(J1939TpState , J1939TP_VAR) gJ1939TpState[J1939TP_CHANNELS];
VAR(uint8 , J1939TP_VAR) J1939TpBuffer[J1939TP_CHANNELS][8];
VAR(uint8 , J1939TP_VAR) J1939TpTotalNumOfPackege[J1939TP_CHANNELS];

VAR(PduLengthType , J1939TP_VAR) J1939TpLengthRemained[J1939TP_CHANNELS];
VAR(PduLengthType , J1939TP_VAR) J1939TpTotalLength[J1939TP_CHANNELS];

VAR(uint8 , J1939TP_VAR) J1939TpSN[J1939TP_CHANNELS];
 
#ifdef J1939TP_CMDT_RXENABLE
uint16 gTotalLength[J1939TP_CHANNELS];
#endif

VAR(PduIdType , J1939TP_VAR)    gCurrentPgnId[J1939TP_CHANNELS];
VAR(PduIdType , J1939TP_VAR)    gCurrentChannelId;


VAR(uint8 , J1939TP_VAR) J1939TpMaxNumOfPackRx[J1939TP_CHANNELS];
VAR(uint8 , J1939TP_VAR) J1939TpNextNumOfPackRx[J1939TP_CHANNELS];
VAR(uint8 , J1939TP_VAR) J1939TpBlockPackRemained[J1939TP_CHANNELS];

VAR(uint8 , J1939TP_VAR) J1939TpMaxPackPerBlock[J1939TP_CHANNELS];

VAR(uint8 , J1939TP_VAR) J1939TpNextNumOfPackTx[J1939TP_CHANNELS];
VAR(uint16 , J1939TP_VAR) J1939TpAbortReason[J1939TP_CHANNELS];

VAR(uint16 , J1939TP_VAR)   J1939Tp_TxTimeOutTime[J1939TP_CHANNELS];
VAR(uint8 , J1939TP_VAR)    J1939Tp_ChannelSendingFlag[J1939TP_CHANNELS];

#endif
/*End J1939TP_FORMAT_SOURCE*/
