
/* Includes */
/******************************************************************************/
//#include "CommonMacroDefine.h"
#include "BaseComm.h"
#include "J1939_DemIf.h"
#include "J1939Dcm_App.h"

J1939DcmDtcUserType  J1939DcmDtcTable[J1939DCM_DTC_NUM] = {{0x55,0x01,0x0A,0x8AE2FDC4},{0x55,0x01,0x0A,0x8AE2FDC4},{0x55,0x01,0x0A,0x8AE2FDC4},{0x55,0x01,0x0A,0x8AE2FDC4}};
//J1939DcmDtcTable[J1939DCM_DTC_NUM]=;

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: APP_J1939Dcm_DM01Trigger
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
Std_ReturnType APP_J1939Dcm_DM01Trigger(void)
{
	Std_ReturnType result;
	if((START_BROADCAST == J1939DcmBAMCtrl) /*&& (Test_Trigger == 1)*/)
	{
		J1939DCM_DMReq[J1939DCM_DM01REQID] = J1939DM_TXGLOBAL;
		result = E_OK;
	}
	else
	{
		result = E_NOT_OK;
	}
	return result;
}
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: APP_J1939Dcm_DM01ReqHandle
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
Std_ReturnType APP_J1939Dcm_DM01ReqHandle( void )
{
    Std_ReturnType result = E_NOT_OK;
	#if (USE_AUTOSARDEM_MODULE == STD_ON)
    result = J1939Dcm_DemIf_Dm01ReqHandle();
	#endif/*(USE_AUTOSARDEM_MODULE == STD_ON)*/
    static uint8 J1939Dcm_DM01Buff[J1939DM_DM01BUFFSIZE]={0};
    uint16 dtcCounter = 0;
    uint16 i = 0;
    if(BUFF_UNLOCK == J1939Dcm_DmBuff.DMBuffLock)
    {
    	J1939Dcm_DmBuff.DMBuffLock = BUFF_LOCKED;

		for(i = 0; i < J1939DCM_DTC_NUM; i++)
		{
			J1939Dcm_DM01Buff[0] = (uint8)J1939DcmDtcTable[i].iLampStatus;
			J1939Dcm_DM01Buff[1] = (uint8)(0xff);
			if((J1939DcmDtcTable[i].J1939DcmDtcStats & 0x01U) != 0 )
			{
				uint32 dtc =  J1939DcmDtcTable[i].J1939DcmDtc;
				uint32 dtcOccurCounter = J1939DcmDtcTable[i].J1939DcmDtcOC;
				J1939Dcm_DM01Buff[2+dtcCounter*4] = (uint8)(dtc);
				J1939Dcm_DM01Buff[3+dtcCounter*4] = (uint8)(dtc >> 8);
				J1939Dcm_DM01Buff[4+dtcCounter*4] = (uint8)(dtc >>16 );
				J1939Dcm_DM01Buff[5+dtcCounter*4] = ((uint8)dtcOccurCounter & 0x7f);/***CM = 0 ,Version 4-DTC Recommended Version**/
				dtcCounter++;
			}
		}

		J1939Dcm_DmInfo.SduDataPtr = (SduDataPtrType)J1939Dcm_DM01Buff;
		J1939Dcm_DmInfo.SduLength = (PduLengthType)(dtcCounter*4 + 2);
		if(J1939Dcm_DmInfo.SduLength < 3)
		{
			J1939Dcm_DmInfo.SduLength = 8;
			J1939Dcm_DM01Buff[2] = 0u;
			J1939Dcm_DM01Buff[3] = 0u;
			J1939Dcm_DM01Buff[4] = 0u;
			J1939Dcm_DM01Buff[5] = 0u;
			J1939Dcm_DM01Buff[6] = 0xffu;
			J1939Dcm_DM01Buff[7] = 0xffu;
		}
		else if(J1939Dcm_DmInfo.SduLength < 8)
		{
		 J1939Dcm_DmInfo.SduLength = 8;
		 /*
		 J1939Dcm_DM01Buff[2] = 0u;
		 J1939Dcm_DM01Buff[3] = 0u;
		 J1939Dcm_DM01Buff[4] = 0u;
		 J1939Dcm_DM01Buff[5] = 0u;
		 */
		 J1939Dcm_DM01Buff[6] = 0xffu;
		 J1939Dcm_DM01Buff[7] = 0xffu;
		}
		J1939Dcm_DmInfo.SduDataPtr = (SduDataPtrType)J1939Dcm_DM01Buff;
		result = E_OK;

	}
	else
	{
		result = E_NOT_OK;
	}

    return result;
}

