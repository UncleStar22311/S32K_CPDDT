


/* Includes */
/******************************************************************************/
#include "J1939Dcm.h"
#include "J1939Dcm_App.h"


#define J1939DCM_TXIDLE                    ((J1939Dcm_TxStatusType)0x00u)
#define J1939DCM_TXPERIOD                  ((J1939Dcm_TxStatusType)0x01u)
#define J1939DCM_TXTRIG                    ((J1939Dcm_TxStatusType)0x02u)
#define J1939DCM_TXREQSPEC                 ((J1939Dcm_TxStatusType)0x04u)
#define J1939DCM_TXREQGLOBAL               ((J1939Dcm_TxStatusType)0x08u)

#define J1939DCM_WAITTXCFM                 ((J1939Dcm_TxStatusType)0x30u)
#define J1939DCM_WAITTXCFMSPEC             ((J1939Dcm_TxStatusType)0x10u)
#define J1939DCM_WAITTXCFMGLOBAL           ((J1939Dcm_TxStatusType)0x20u)




uint8 J1939DcmBAMCtrl = START_BROADCAST;
static J1939DcmTimerCntType  J1939DcmBamAutoTimerCnt = 0;
static J1939DcmTimerCntType  J1939Dcm_BAMPgnTimerCnt[J1939DCM_REQPGNSUPPORTNUM] ={1,1,1};

PduInfoType J1939Dcm_DmInfo;
static uint8 J1939Dcm_DMMsgBuff[J1939DM_DM01BUFFSIZE];
J1939Dcm_DmBuffType J1939Dcm_DmBuff = {BUFF_UNLOCK,J1939Dcm_DMMsgBuff};

J1939Dcm_DmReqType J1939DCM_DMReq[J1939DCM_REQPGNSUPPORTNUM];
static J1939Dcm_DmTxCmdType J1939Dcm_DmTxCmd[J1939DCM_REQPGNSUPPORTNUM];
J1939Dcm_DmReqType J1939DCM_DMCmdReq[J1939DCM_REQCMDSUPPORTNUM];


static J1939Dcm_StateType J1939DcmStatus = J1939DCM_STATE_OFFLINE;
static uint32 J1939Dcm_TrigDTC[J1939DCM_DMTRIGMAXTIMES] = 
{0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u};
static uint8 J1939Dcm_DTCTrigTimes  = 0u;

/*******************************************************************************
  Local function definitions
*******************************************************************************/
static void J1939Dcm_SetBamAutoStarTimer(void);
static J1939DcmTimerCntType J1939Dcm_GetetBamAutoStarTimer(void);
static void J1939Dcm_ClearetBamAutoStarTimer(void);
static void J1939Dcm_BAM_TimerFunction(void);
static void J1939Dcm_TxMainFunction(void);

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Dcm_Init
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
void J1939Dcm_Init( const J1939Dcm_ConfigType* configPtr )
{
	uint8 i;
    J1939DcmStatus = (configPtr->InitState);

    for(i=0;i<J1939DCM_REQPGNSUPPORTNUM;i++)
    {
    	J1939DCM_DMReq[i] = J1939DCM_DMNOTREQ; //init the reqtype
    	J1939DCM_DMCmdReq[i] = J1939DCM_DMNOTREQ; //init the reqtype

    }
    J1939Dcm_DmInfo.SduDataPtr = J1939Dcm_DmBuff.DMBuff;

#ifdef J1939DCM_DM01_SUPPORT  
    //init laocal value here  
#endif


#ifdef J1939DCM_DM02_SUPPORT  
#endif
}
/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Dcm_DeInit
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

void J1939Dcm_DeInit( void )
{
    J1939DcmStatus = J1939DCM_STATE_OFFLINE;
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
#if (J1939DCM_VERSIONAPI==STD_ON)
void J1939Dcm_GetVersionInfo
( 
    Std_VersionInfoType* VersionInfo 
)
{
    VersionInfo->vendorID =J1939DCM_VENDOR_ID;
    VersionInfo->moduleID =J1939DCM_MODULE_ID;
    VersionInfo->instanceID= 0;
    VersionInfo->sw_major_version=J1939DCM_SW_MAJOR_VERSION;
    VersionInfo->sw_minor_version=J1939DCM_SW_MINOR_VERSION;
    VersionInfo->sw_patch_version=J1939DCM_SW_PATCH_VERSION;
} 
#endif


/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Dcm_SetState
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
Std_ReturnType J1939Dcm_SetState( NetworkHandleType channel, uint8 node, J1939Dcm_StateType newState )
{
    (void)(channel);
    (void)(node);
    J1939DcmStatus = newState;
    return E_OK;
}

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Dcm_RequestIndication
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
void J1939Dcm_RequestIndication
( 
    uint8 node, //J1939DcmDevErrorDetect is enable
    NetworkHandleType channel, //J1939DcmDevErrorDetect is enable
    uint32 requestedPgn, 
    uint8 sourceAddress, 
    uint8 destAddress, //only used to determine the broadcast address
    uint8 priority //needs not to be verified
)
{

	uint8 i;

	for(i = 0;i < J1939DCM_REQPGNSUPPORTNUM;i++)
	{
		if(J1939Dcm_DmReqPgnTable[i].J1939Dcm_Pgn == requestedPgn) //find support pgn
		{
			if(J1939DCM_NODEADDRESS == destAddress)
			{
				J1939DCM_DMReq[i] = J1939DCM_DMREQSPEC; //for specific node
			}
			else
			{
				J1939DCM_DMReq[i] = J1939DCM_DMREQGLOBAL; //broadcast
			}

			break;

		}
	}
	for(i = 0;i < J1939DCM_REQCMDSUPPORTNUM;i++)
	{
		if(J1939Dcm_DmReqCmdTable[i].J1939Dcm_Pgn == requestedPgn) //find support pgn
		{
			if(J1939DCM_NODEADDRESS == destAddress)
			{
				J1939DCM_DMCmdReq[i] = J1939DCM_DMREQSPEC; //for specific node
			}
			else
			{
				J1939DCM_DMCmdReq[i] = J1939DCM_DMREQGLOBAL; //broadcast
			}

			break;

		}
	}


}


/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Dcm_RxIndication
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
void J1939Dcm_RxIndication
( 
    PduIdType RxPduId, 
    const PduInfoType* PduInfoPtr 
)
{
    J1939Dcm_PgnType ReqPgn;

    ReqPgn = ( (J1939Dcm_PgnType)PduInfoPtr->SduDataPtr[0] |\
              (((J1939Dcm_PgnType)PduInfoPtr->SduDataPtr[1]) << 8) | (((J1939Dcm_PgnType)PduInfoPtr->SduDataPtr[2]) << 16));

    if(0 == RxPduId) //id 0 for specific request(59904)
    {
        J1939Dcm_RequestIndication(0,0,ReqPgn,J1939DCM_REQNODESA,J1939DCM_NODEADDRESS,6);
    }
    else if(1 == RxPduId)//id 1 for global request(59904)
    {
        J1939Dcm_RequestIndication(0,0,ReqPgn,J1939DCM_REQNODESA,0xff,6);
    }
    else
    {

    }

}

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_TpRxIndication
*
* Description:   Callbak function Dcm provided by Dcm to Can_PduRouter
*
* Inputs:        DcmRxPduId: Receive PduId
*                Result: NTFRSLT_OK means the complete N-PDU has been
*                received and is stored in the receive buffer.Any other value
*                means the N_PDU has not been received,
*
* Outputs:       None
*
* Limitations:   None
********************************************************************************
END_FUNCTION_HDR*/
FUNC(void,DCM_PUBLIC_CODE) J1939Dcm_TpRxIndication
(
    PduIdType       DcmRxPduId,
    NotifResultType Result
)
{
	if(Result == NTFRSLT_OK)
	{

		J1939Dcm_DmBuff.DMBuff = J1939Dcm_DMMsgBuff;
		//J1939Dcm_DmInfo.SduDataPtr = J1939Dcm_DMMsgBuff;
	}

}
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_StartOfReception
*
* Description:   Callbak function Dcm provided by Dcm to Can_PduRouter
*
* Inputs:        DcmRxPduId: Receive PduId
*                Result: NTFRSLT_OK means the complete N-PDU has been
*                received and is stored in the receive buffer.Any other value
*                means the N_PDU has not been received,
*
* Outputs:       None
*
* Limitations:   None
********************************************************************************
END_FUNCTION_HDR*/

BufReq_ReturnType J1939Dcm_StartOfReception
(
    PduIdType id,
    const PduInfoType* info,
    PduLengthType TpSduLength,
    PduLengthType* bufferSizePtr
)
{

	J1939Dcm_DmBuff.DMBuff = J1939Dcm_DMMsgBuff;
//	J1939Dcm_DmInfo.SduLength = TpSduLength;
//	J1939Dcm_DmInfo.SduDataPtr = J1939Dcm_DMMsgBuff;
	return E_OK;
}
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_CopyRxData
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
BufReq_ReturnType J1939Dcm_CopyRxData(  PduIdType id, const PduInfoType* info, PduLengthType* bufferSizePtr )
{
	BufReq_ReturnType result = BUFREQ_OK;
    uint8 i;
    (void)id;
    (void)bufferSizePtr;
	for(i = 0;i < info->SduLength;i++)
	{
		J1939Dcm_DmBuff.DMBuff[i] = info->SduDataPtr[i];

	}
	J1939Dcm_DmBuff.DMBuff += info->SduLength;
	 return result;
}
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_CopyRxData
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
BufReq_ReturnType J1939Dcm_CopyRmTxData(  PduIdType id, const PduInfoType* info, PduLengthType* bufferSizePtr )
{
	BufReq_ReturnType result = BUFREQ_OK;
    id = id;
    bufferSizePtr = bufferSizePtr;

    J1939Dcm_DmInfo.SduDataPtr = info->SduDataPtr;
    J1939Dcm_DmInfo.SduLength = info->SduLength;

	 return result;
}

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Dcm_CopyTxData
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
BufReq_ReturnType J1939Dcm_CopyTxData( PduIdType id, PduInfoType* info, RetryInfoType* retry, PduLengthType* availableDataPtr )
{
	BufReq_ReturnType result = BUFREQ_OK;
    uint8 i;   

	for(i = 0;i < info->SduLength;i++)
	{
	   info->SduDataPtr[i] = J1939Dcm_DmInfo.SduDataPtr[i];
	}
	J1939Dcm_DmInfo.SduDataPtr += info->SduLength;
    return result;
}

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Dcm_TpTxConfirmation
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
void J1939Dcm_TpTxConfirmation( PduIdType id, Std_ReturnType result )
{
    J1939Dcm_DmBuff.DMBuffLock = BUFF_UNLOCK;
	J1939Dcm_DmInfo.SduDataPtr = J1939Dcm_DmBuff.DMBuff;
	J1939Dcm_DmInfo.SduLength = 0;

}


/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Dcm_TriggerOnDTCStatusChange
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
Std_ReturnType J1939Dcm_TriggerOnDTCStatusChange( uint32 DTC, uint8 DTCStatusOld, uint8 DTCStatusNew )
{
    Std_ReturnType result;
    uint8 i;
    result = E_OK;
#ifdef J1939DCM_DM01_SUPPORT 
    for(i = 0;i < J1939DCM_DMTRIGMAXTIMES;i++)
    {
        if(J1939Dcm_TrigDTC[i] == DTC)
        {
            break;
        }
    }
    
    if(J1939DCM_DMTRIGMAXTIMES <= i)
    {
   
    	//result = J1939Dcm_DM01Trigger();
    	result = APP_J1939Dcm_DM01Trigger();
        J1939Dcm_TrigDTC[J1939Dcm_DTCTrigTimes] = DTC;
        J1939Dcm_DTCTrigTimes++;    
    }
    else
    {
        result = E_NOT_OK;
    }
#endif    
    return result;
}

void J1939Dcm_ProcessReqMesage(void)
{
	uint8 i;
	/******command request process START****************************************************************/
	/**command请求会将response length设置为0，必须先处理command request**/
	for(i = 0;i < J1939DCM_REQCMDSUPPORTNUM;i++)
	{
		if(J1939DCM_DMNOTREQ != J1939DCM_DMCmdReq[i])
		{
			if(E_OK == J1939Dcm_DmReqCmdTable[i].J1939DcmDMReqHandle()) //get request data
			{
				J1939DCM_DMCmdReq[i] = J1939DCM_DMNOTREQ;
			}
			else
			{

			}

		}
	}
	/******command request process STOP****************************************************************/
	for(i = 0;i < J1939DCM_REQPGNSUPPORTNUM;i++)
	{
		if(J1939DCM_DMNOTREQ != J1939DCM_DMReq[i])
		{
			if(E_OK == J1939Dcm_DmReqPgnTable[i].J1939DcmDMReqHandle()) //get request data
			{
				if(J1939DCM_DMREQGLOBAL == J1939DCM_DMReq[i])
				{
					J1939Dcm_DmTxCmd[i] = J1939DM_TXGLOBAL;
					J1939DCM_DMReq[i] = J1939DCM_DMNOTREQ;
				}
				else
				{
					J1939Dcm_DmTxCmd[i] = J1939DCM_DMREQSPEC;
					J1939DCM_DMReq[i] = J1939DCM_DMNOTREQ;
				}
				break;
			}
			else
			{

			}

		}
	}

}
/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Dcm_MainFunction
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
void J1939Dcm_MainFunction(void)
{
    if(J1939DCM_STATE_ONLINE == J1939DcmStatus)
    {
    	if(STOP_BROADCAST == J1939DcmBAMCtrl)
    	{
			if(J1939Dcm_GetetBamAutoStarTimer() !=0 )
			{
				J1939DcmBamAutoTimerCnt --;
				if(J1939DcmBamAutoTimerCnt == 0)
				{
					J1939DcmBAMCtrl = START_BROADCAST;
					J1939Dcm_DmBuff.DMBuffLock = BUFF_UNLOCK;
				}
			}
    	}
    	J1939Dcm_BAM_TimerFunction();
        J1939Dcm_ProcessReqMesage();
        J1939Dcm_TxMainFunction();
    }

}

/* BEGIN_FUNCTION_HDR
******************************************************************************** 
* Function Name: J1939Dcm_TxMainFunction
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
static void J1939Dcm_TxMainFunction()
{
    uint8 i;
    PduInfoType DmInfo;
    Std_ReturnType result = E_NOT_OK;
    for(i = 0;i < J1939DCM_REQPGNSUPPORTNUM;i++)
    {

		 DmInfo = J1939Dcm_DmInfo;


        if(DmInfo.SduLength !=0) /***for command don't need response***/
        {
			if(J1939DM_TXGLOBAL == J1939Dcm_DmTxCmd[i]) //for all service
			{
				result = J1939Dcm_DmTx(J1939Dcm_DmTxPduIdTable[i].DmTxGlobalPduId,DmInfo);
				if(E_OK == result)
				{
					J1939Dcm_DmTxCmd[i] = J1939DM_TXIDLE;
				}
			}
			else if(J1939DM_TXSPEC == J1939Dcm_DmTxCmd[i])
			{
				result = J1939Dcm_DmTx(J1939Dcm_DmTxPduIdTable[i].DmTxSpecPduId,DmInfo);
				if(E_OK == result)
				{
					J1939Dcm_DmTxCmd[i] = J1939DM_TXIDLE;
				}
			}
			else
			{

			}
        }
        else
        {
        	J1939Dcm_DmTxCmd[i] = J1939DM_TXIDLE;
        }
    }
}

 /* BEGIN_FUNCTION_HDR
 ********************************************************************************
 * Function Name: J1939Dcm_BAM_TimerFunction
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
static void J1939Dcm_BAM_TimerFunction(void)
{
	J1939DcmDMReqHandleType J1939Dcm_BAMPgnTrigHandle;
    uint8 i;

	if(START_BROADCAST == J1939DcmBAMCtrl)
	{
    	for(i=0;i<J1939DCM_REQPGNSUPPORTNUM;i++)
    	{
    		J1939Dcm_BAMPgnTrigHandle =(J1939DcmDMReqHandleType) J1939Dcm_DmReqPgnTable[i].J1939DcmDMTrigerHandle;
    		if(J1939Dcm_BAMPgnTrigHandle != NULL_PTR)
    		{
    			if(J1939Dcm_BAMPgnTimerCnt[i] != 0)
				{
					J1939Dcm_BAMPgnTimerCnt[i]-- ;

					if(J1939Dcm_BAMPgnTimerCnt[i] == 0)
					{
						J1939Dcm_BAMPgnTimerCnt[i] = (uint32)(J1939Dcm_DmReqPgnTable[i].J1939DcmBordCastPeriod/J1939DCM_MAINFUNCPERIOD);
						(void)J1939Dcm_BAMPgnTrigHandle();
					}
				}
    		}
    	}
	}
	else
	{
		for(i=0;i<J1939DCM_REQPGNSUPPORTNUM;i++)
		{
			J1939Dcm_BAMPgnTimerCnt[i]= 0;
		}
	}

}


 /* BEGIN_FUNCTION_HDR
 ********************************************************************************
 * Function Name: J1939Dcm_SetBamAutoStarTimer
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
static void J1939Dcm_SetBamAutoStarTimer(void)
{
	J1939DcmBamAutoTimerCnt = (BROADCAST_AUTOSTARTIMER / J1939DCM_MAINFUNCPERIOD) ;
}
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_GetetBamAutoStarTimer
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
static J1939DcmTimerCntType J1939Dcm_GetetBamAutoStarTimer(void)
{

	return J1939DcmBamAutoTimerCnt;
}
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_ClearetBamAutoStarTimer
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
static void J1939Dcm_ClearetBamAutoStarTimer(void)
{

	J1939DcmBamAutoTimerCnt = 0 ;
}

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_StartBAMHandle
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
void J1939Dcm_StartBAMHandle( void )
{
    J1939DcmBAMCtrl = START_BROADCAST;
    J1939Dcm_ClearetBamAutoStarTimer();
}
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_StopBAMHandle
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
void J1939Dcm_StopBAMHandle( void )
{
    J1939DcmBAMCtrl = STOP_BROADCAST;
    J1939Dcm_SetBamAutoStarTimer();

}
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_StopBAMHandle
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
void J1939Dcm_HoldBAMState(void)
{
	J1939Dcm_SetBamAutoStarTimer();
}
