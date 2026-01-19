


/* Includes */
/******************************************************************************/
#include "J1939Rm.h"
#include "J1939Rm_Types.h"
#include "J1939Rm_Cfg.h"
#include "J1939Dcm_App.h"

typedef uint16 J1939RmTimerCntType;
typedef uint16 J1939Rm_TxStatusType;

#define J1939Rm_TXIDLE                    ((J1939Rm_TxStatusType)0x00u)
#define J1939Rm_TXPERIOD                  ((J1939Rm_TxStatusType)0x01u)
#define J1939Rm_TXTRIG                    ((J1939Rm_TxStatusType)0x02u)
#define J1939Rm_TXREQSPEC                 ((J1939Rm_TxStatusType)0x04u)
#define J1939Rm_TXREQGLOBAL               ((J1939Rm_TxStatusType)0x08u)

#define J1939Rm_WAITTXCFM                 ((J1939Rm_TxStatusType)0x30u)
#define J1939Rm_WAITTXCFMSPEC             ((J1939Rm_TxStatusType)0x10u)
#define J1939Rm_WAITTXCFMGLOBAL           ((J1939Rm_TxStatusType)0x20u)


static J1939Rm_StateType J1939RmStatus = J1939Rm_STATE_OFFLINE;
static J1939Rm_RmACKType J1939Rm_ReqAckState = {0,0};


/*******************************************************************************
  Local function definitions
*******************************************************************************/
static void J1939Rm_ProcessReqNAck();
static void J1939Rm_TxMainFunction();

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Rm_Init
*                
* Description:   
*                
* Inputs:        
*                   
* Outputs:       
* 
* Limitations:   
******************************************************************************** 
END_FUNCTION_HDR*/
void J1939Rm_Init( const J1939Rm_ConfigType* configPtr )
{
    J1939RmStatus = (configPtr->InitState);
}
/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Rm_DeInit
*                
* Description:   
*                
* Inputs:        
*                   
* Outputs:       
* 
* Limitations:   
******************************************************************************** 
END_FUNCTION_HDR*/

void J1939Rm_DeInit( void )
{
    J1939RmStatus = J1939Rm_STATE_OFFLINE;
}

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Rm_SetState
*                
* Description:   
*                
* Inputs:        
*                   
* Outputs:       
* 
* Limitations:   
******************************************************************************** 
END_FUNCTION_HDR*/
Std_ReturnType J1939Rm_SetState( NetworkHandleType channel, uint8 node, J1939Rm_StateType newState )
{
    (void)(channel);
    (void)(node);
    J1939RmStatus = newState;
    return E_OK;
}


/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Rm_SendRequest
*
* Description: Requests transmission of a Request or Request2 PG
*
* Inputs:
* userId:Identification of the calling module,
* channel:Channel on which the request shall be sent,
* requestedPgn:PGN of the requested PG,
* extIdInfo:Extended identifier bytes. J1939RM_EXTID_NONE is assumed if a NULL pointer is provided,
* destAddress:Address of the destination node or 0xFF for broadcast,
* priority:Priority of the Request PG,
* checkTimeout:TRUE: Timeout supervision will be performed
               FALSE: No timeout supervision will be started
* Outputs:
* E_OK: Transmission request is accepted
* E_NOT_OK: Transmission request is not accepted
* Limitations:
********************************************************************************
END_FUNCTION_HDR*/

Std_ReturnType J1939Rm_SendRequest(uint8 userId,NetworkHandleType channel,uint32 requestedPgn,const J1939Rm_ExtIdInfoType* extIdInfo,uint8 destAddress,uint8 priority,boolean checkTimeout)
{

	Std_ReturnType result = E_NOT_OK;

	return result;
}


/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Rm_CancelRequestTimeout
*
* Description:Cancels timeout monitoring of a request. If the request is not active, or timeout monitoring was not requested, this call has no effect
* 
* Inputs:
* userId: Identification of the calling module,
* channel: Channel on which the request was sent,
* requestedPgn: PGN of the requested PG,
* extIdInfo: Extended identifier bytes. J1939RM_EXTID_NONE is assumed if a NULL pointer is provided,
* destAddress: Address of the destination node or 0xFF for broadcast
*
* Outputs:
* E_OK: Cancellation of request timeout was successful
* E_NOT_OK: Cancellation of request timeout was not successful
* Limitations:
********************************************************************************
END_FUNCTION_HDR*/

Std_ReturnType J1939Rm_CancelRequestTimeout(uint8 userId, NetworkHandleType channel, uint32 requestedPgn, const J1939Rm_ExtIdInfoType* extIdInfo, uint8 destAddress)
{
Std_ReturnType result = E_NOT_OK;
	
	
return result;
}


/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Rm_SendAck
*
* Description:Requests transmission of an Acknowledgement PG

* Inputs:
* userId:Identification of the calling module,
* channel:Channel on which the acknowledgement shall be sent,
* ackPgn:Acknowledged PGN,
* extIdInfo:Extended identifier bytes. J1939RM_EXTID_NONE is assumed if a NULL pointer is provided,
* ackCode:Type of acknowledgement, see definition of J1939Rm_AckCode for available codes,
* ackAddress:Address of the node that sent the request,
* priority:Priority of the Acknowledgement PG,
* broadcast:Indicates whether the ACKM is a response to a broadcast request.

* Outputs:
* E_OK: Transmission request is accepted
* E_NOT_OK: Transmission request is not accepted

* Limitations: The J1939Rm_SendAck API function shall only be available if J1939RmUserSendAck is set for at least one user
********************************************************************************
END_FUNCTION_HDR*/
Std_ReturnType J1939Rm_SendAck(uint8 userId,NetworkHandleType channel,uint32 ackPgn,const J1939Rm_ExtIdInfoType* extIdInfo,J1939Rm_AckCode ackCode,uint8 ackAddress,uint8 priority,boolean broadcast)
{
	Std_ReturnType result = E_NOT_OK;
	uint8 AckBuf[8] = {0};
	PduInfoType AckPduIfo ;
	uint8 PduId = 0;

	AckBuf[0] = ackCode;
	AckBuf[1] = 0xffu;
	AckBuf[2] = 0xffu;
	AckBuf[3] = 0xffu;
	AckBuf[4] = 0xffu;
	AckBuf[5] = (uint8)ackPgn;
	AckBuf[6] = (uint8)(ackPgn >> 8);
	AckBuf[7] = (uint8)(ackPgn >> 16);
	AckPduIfo.SduDataPtr = &AckBuf[0];
	AckPduIfo.SduLength = 8;
	if(broadcast == 1 )
	{
		PduId = 0xff;
		result = E_OK;/**don't need Acknowledgment***/
	}
	else
	{
		PduId = J1939Rm_ACKCPDUID ;
		J1939Rm_CopyTxData(0,&AckPduIfo,&AckPduIfo.SduLength);
		result = J1939Rm_Transmit(PduId,&AckPduIfo);
	}

	
    return result;
}


/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Rm_RxIndication
*                
* Description:   Indication of a received PDU from a lower layer communication interface module(CANIf),
* The J1939 Request Manager shall use the meta data item type CAN_ID_32 to be able to identify the sender, 
* the destination address, and the priority of the request.
*                
* Inputs:   
* PduIdType RxPduId for ID of the received PDU,
* const PduInfoType* PduInfoPtr for Contains the length (SduLength) of the received PDU, 
* a pointer to a buffer (SduDataPtr) containing the PDU, and the MetaData related to this PDU     
*                   
* Outputs:  void      
* 
* Limitations:   
******************************************************************************** 
END_FUNCTION_HDR*/
void J1939Rm_RxIndication
( 
    PduIdType RxPduId, 
    const PduInfoType* PduInfoPtr 
)
{
    J1939Rm_PgnType ReqPgn;
    Std_ReturnType result = E_NOT_OK;

    int i;

	ReqPgn = ( (J1939Rm_PgnType)PduInfoPtr->SduDataPtr[0] |\
			  (((J1939Rm_PgnType)PduInfoPtr->SduDataPtr[1]) << 8) | (((J1939Rm_PgnType)PduInfoPtr->SduDataPtr[2]) << 16));

	for(i=0;i<=J1939RM_RXOBJTNUM;i++)
	{
		if (RxPduId == J1939Rm_RxPgnMap[i].DirectUnderLayID)
		{
			RxPduId = i;
			result = E_OK;
			break;
		}
	}

	if (result == E_OK)
	{

		if(RxPduId == J1939Tp_SPECIFIC)/**for Request pgn***/
		{
			result = E_NOT_OK;
			for(i=0;i<J1939RM_RXPGNNUM;i++)
			{
				if (ReqPgn == J1939Rm_RxPgnTable[i].Pgn)
				{
					result = E_OK;
					J1939Rm_RequestIndication(0,0,ReqPgn,J1939RM_REQNODESA,J1939RM_NODEADDRESS,6);
					J1939Tp_NUSDataIndication(RxPduId,NTFRSLT_OK);
					J1939Rm_ReqAckState.RxPgn = ReqPgn;
					J1939Rm_ReqAckState.RxAckState = J1939RM_ACK_POSITIVE;
				    if (ReqPgn == J1939Rm_RxPgnTable[0].Pgn)
				    {
				    	//Test_Trigger = 1;
				    }
					J1939Rm_ProcessReqNAck();
					break;
				}
			}
			if((J1939RM_RXPGNNUM == i)&&(result == E_NOT_OK))
			{
				result = E_NOT_OK; /***not support pgn****/
				J1939Rm_ReqAckState.RxPgn = ReqPgn;
				J1939Rm_ReqAckState.RxAckState = J1939RM_ACK_NEGATIVE;
				J1939Rm_ProcessReqNAck();
			}

		}
		else if(RxPduId == J1939Tp_GLOABLE)/**for Request pgn***/
		{
			result = E_NOT_OK;
			for(i=0;i< J1939RM_RXPGNNUM;i++)
			{
				if (ReqPgn == J1939Rm_RxPgnTable[i].Pgn)
				{
					result = E_OK;
					J1939Rm_RequestIndication(0,0,ReqPgn,J1939RM_REQNODESA,0xff,6);
					J1939Tp_NUSDataIndication(RxPduId,NTFRSLT_OK);
					break;
				}
			}
			if((J1939RM_RXPGNNUM == i)&&(result == E_NOT_OK))
			{
				result = E_NOT_OK; /***not support pgn****/
				//J1939Rm_ReqAckState = ReqPgn;
			}

		}
		else /***command request***/
		{
			if(J1939Rm_FrameIndication(RxPduId,PduInfoPtr->SduLength,J1939TP_NULL)==BUFREQ_OK)
			{
				(void)J1939Rm_CopyRxData(0,PduInfoPtr,NULL_PTR);
				J1939Rm_RequestIndication(0,0, J1939Rm_RxPgnTable[J1939Rm_RxPgnMap[RxPduId].PgnIndex].Pgn,J1939RM_REQNODESA,0xff,6);
				J1939Tp_NUSDataIndication(RxPduId,NTFRSLT_OK);
				if(J1939Rm_RxPgnMap[RxPduId].ReqIDType == J1939Tp_SPECIFIC)
				{
					J1939Rm_ReqAckState.RxPgn = J1939Rm_RxPgnTable[J1939Rm_RxPgnMap[RxPduId].PgnIndex].Pgn;
					J1939Rm_ReqAckState.RxAckState = J1939RM_ACK_POSITIVE;
					J1939Rm_ProcessReqNAck();
				}
				else
				{
					/**do nothing**/
				}
			}
		}
	}
	else
	{
//		J1939Rm_ReqAckState.RxPgn = ReqPgn;
//		J1939Rm_ReqAckState.RxAckState = J1939RM_ACK_NEGATIVE;
	}

}

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Rm_TpTxConfirmation
*                
* Description:   
* The lower layer communication interface module confirms the transmission of a 
* PDU, or the failure to transmit a PDU.               
* Inputs:        
* ID of the PDU that has been transmitted   
* E_OK: The PDU was transmitted.
* E_NOT_OK: Transmission of the PDU failed.               
* Outputs:       
* 
* Limitations:   
******************************************************************************** 
END_FUNCTION_HDR*/
void J1939Rm_TxConfirmation( PduIdType id, Std_ReturnType result )
{
	result = E_OK;
}


/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Rm_CheckReceivedComIPdu
*                
* Description:   
* Reports a received ComIPdu. If this ComIPdu was requested via 
* J1939Rm_SendRequest or the SendRequest service operation, a request timeout 
* for this request is stopped              
* Inputs:        
* ID of the received ComIPdu    
* Length (SduLength) of the received ComIPdu and a pointer to the 
* data of the ComIPdu (SduDataPtr).             
* Outputs:       
* Shall be always true to ensure the ComIPdu is received
* Limitations:   
******************************************************************************** 
END_FUNCTION_HDR*/

boolean J1939Rm_CheckReceivedComIPdu( PduIdType id, Std_ReturnType* PduInfoPtr )
{
  boolean  result = TRUE;

  return result;
}

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Rm_MainFunction
*                
* Description:   
* Main function of the J1939 Request Manager. Used for scheduling purposes and timeout supervision.               
* Inputs:        
*                   
* Outputs:       
* 
* Limitations:   
******************************************************************************** 
END_FUNCTION_HDR*/
void J1939Rm_MainFunction(void)
{
    if(J1939Rm_STATE_ONLINE == J1939RmStatus)
    {
        //J1939Rm_TxMainFunction();
        //J1939Rm_ProcessReqNAck();

    }

}

Std_ReturnType J1939DcmDm02ReqHandler( void )
{
    Std_ReturnType result = E_OK;

    return result;
 }
 
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_RequestIndication_User
*
* Description:
*
* Inputs:
*
* Outputs:
*
* Limitations:
********************************************************************************
END_FUNCTION_HDR*/
void J1939Rm_RequestIndication_User
(
    uint8 node,
    NetworkHandleType channel,
    uint32 requestedPgn,
    uint8 sourceAddress,
    uint8 destAddress,
    uint8 priority
)
{

}

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Rm_ProcessReqNAck
*
* Description:
*
* Inputs:
*
* Outputs:
*
* Limitations:
********************************************************************************
END_FUNCTION_HDR*/
static void J1939Rm_ProcessReqNAck()
{
	Std_ReturnType result;
	J1939Rm_ExtIdInfoType extendedID;

    if(0 != J1939Rm_ReqAckState.RxPgn)
    {
        result = J1939Rm_SendAck(0,0,J1939Rm_ReqAckState.RxPgn,&extendedID,J1939Rm_ReqAckState.RxAckState,J1939RM_REQNODESA,6,0);
        if(E_OK == result)
        {
            J1939Rm_ReqAckState.RxPgn = 0;
            J1939Rm_ReqAckState.RxAckState = 0;
        }
        else
        {

        }

    }


}
