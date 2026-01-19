
/*******************************************************************************
*   Includes 
*******************************************************************************/
#include "LinIf_Cbk.h"
#include "LinIf.h" 

uint8 LIN_err[20] = {0};

uint8 LoseConnectCnt[20] ={0};


#if(LinIfWakeUpConfirmationUL == LINIF_CDD)
void   App_Wakeup_Confirmation
(
    NetworkHandleType Channel,
    boolean success
) 
{
   if(TRUE == success) 
   {
     
     
      
     
      /*APP code  For Example:LinIf_ScheduleRequest(0,1);*/ 
      
   }
  
}
#endif

#if(LinIfGotoSleepConfirmationUL == LINIF_CDD)
void   App_GotoSleep_Confirmation
(
    NetworkHandleType Channel,
    boolean success
)
{
   if(TRUE == success) 
   {

      
   }
  
}
#endif

#if(LinIfScheduleRequestConfirmationUL == LINIF_CDD)
void   App_ScheduleRequest_Confirmation
(
    NetworkHandleType Channel
) 
{

}
#endif

#if(LinIfTriggerTransmitUL == LINIF_CDD)
void App_TriggerTransmit_Confirmation
(
    PduIdType LinTxPduId,
    P2VAR(PduInfoType, AUTOMATIC, AUTOMATIC)  LinSduPtr
) 
{

}
#endif

#if(LinIfUserTxUL == LINIF_CDD)
void   App_Tx_Confirmation
(
    PduIdType LinTxPduId
) 
{

  
}
#endif

#if(LinIfUserRxIndicationUL == LINIF_CDD)
void   App_Rx_Indication
(
    PduIdType id, 
    P2VAR(PduInfoType, AUTOMATIC, LINIF_APPL_DATA) buffer
) 
{

  
}
#endif

#if(LinIfErrorIndicationUL == LINIF_CDD)
void   App_Error_Indication
(
    PduIdType LinPduId, 
    Lin_StatusType status
) 
{
   
 	switch(LinPduId)
 	{
 	
 		case 0:
 		if(LoseConnectCnt[0] >= LIN_LOSE_CONNECT_CHECK_TIME)
 		{
 			LIN_err[0] = 1;
 		}
 		else
 		{
 			LoseConnectCnt[0]++;
 		}
 		break;
 		
 		
 		case 1:
 		if(LoseConnectCnt[1] >= LIN_LOSE_CONNECT_CHECK_TIME)
 		{
 			LIN_err[1] = 1;
 		}
 		else
 		{
 			LoseConnectCnt[1]++;
 		}
 		break;
 		
 		case 2:
 		if(LoseConnectCnt[2] >= LIN_LOSE_CONNECT_CHECK_TIME)
 		{
 			LIN_err[2] = 1;
 		}
 		else
 		{
 			LoseConnectCnt[2]++;
 		}
 		break;
 
 		
 		case 3:
 		if(LoseConnectCnt[3] >= LIN_LOSE_CONNECT_CHECK_TIME)
 		{
 			LIN_err[3] = 1;
 		}
 		else
 		{
 			LoseConnectCnt[3]++;
 		}
 		break;
 		
 		case 4:
 		if(LoseConnectCnt[4] >= LIN_LOSE_CONNECT_CHECK_TIME)
 		{
 			LIN_err[4] = 1;
 		}
 		else
 		{
 			LoseConnectCnt[4]++;
 		}
 		break;
 		
 		case 5:
 		if(LoseConnectCnt[5] >= LIN_LOSE_CONNECT_CHECK_TIME)
 		{
 			LIN_err[5] = 1;
 		}
 		else
 		{
 			LoseConnectCnt[5]++;
 		}
 		break;
 		
 		case 6:
 		if(LoseConnectCnt[6] >= LIN_LOSE_CONNECT_CHECK_TIME)
 		{
 			LIN_err[6] = 1;
 		}
 		else
 		{
 			LoseConnectCnt[6]++;
 		}
 		break;
 		
 		case 7:
 		if(LoseConnectCnt[7] >= LIN_LOSE_CONNECT_CHECK_TIME)
 		{
 			LIN_err[7] = 1;
 		}
 		else
 		{
 			LoseConnectCnt[7]++;
 		}
 		break;
		
		default:
		break;	
 	}

}
#endif
