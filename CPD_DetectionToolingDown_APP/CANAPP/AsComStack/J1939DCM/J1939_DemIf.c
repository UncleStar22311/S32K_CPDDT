/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: Dcm_DemIf.c
************************************************************************************************
*   Project/Product @: DCM
*   Title           @: 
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
*   1.0         2019/08/06    zhongliang.yang    N/A         Original
*   1.1         xxxx/xx/xx    xxxxx              N/A         xxxxxxxx 
*     
************************************************************************************************
* END_FILE_HDR*/

/*******************************************************************************
* Include files
*******************************************************************************/
#include "J1939_DemIf.h"
#if (USE_AUTOSARDEM_MODULE == STD_ON)
#include "Dem.h"
#include "Dem_Dcm.h"
#endif/* (USE_AUTOSARDEM_MODULE == STD_OFF)*/
#if(USE_UDS_MODULE == STD_ON)
#include "App_Dcm.h"
#include "DTC_Collect.h"
#endif/* (USE_UDS_MODULE == STD_ON)*/

/*******************************************************************************
* Global Functin Prototype (Scope:local)
*******************************************************************************/
#if (USE_AUTOSARDEM_MODULE == STD_ON)
/*DM 01*/
/******************************************************************************
* Name         :J1939DcmDm01ReqHandle
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :Report DTC by status mask.
*
******************************************************************************/
//FUNC(Std_ReturnType,DCM_CODE) J1939Dcm_DemIf_Dm01DM02ReqHandle(uint8 Dm01Dm02ReqID )
#if 1
Std_ReturnType J1939Dcm_DemIf_Dm01ReqHandle(void )
{
	Std_ReturnType result = E_NOT_OK;
    uint32 dtc;
    uint16 dtcCounter=0;
    uint8 dtcOccurCounter=0;
    uint8 getNextDtcResult=DEM_WRONG_FILTER;
    J1939DcmLampStatusType iLampStatus = 0;
    static uint8 J1939Dcm_DM01Buff[J1939DM_DM01BUFFSIZE]={0};

#if 0
    if(J1939DCM_DM01REQID == Dm01Dm02ReqID)
    {
    	DtcStatusReqMask = 0x01;
    }else if (J1939DCM_DM02REQID == Dm01Dm02ReqID)
    {
    	DtcStatusReqMask = 0x08;
    }
    else
    {
    	return result;
    }
#endif
    if(BUFF_UNLOCK == J1939Dcm_DmBuff.DMBuffLock)
    {
		if(Dem_J1939DcmSetDTCFilter(DEM_J1939DTC_ACTIVE,DEM_DTC_KIND_ALL_DTCS,\
		        DEM_DTC_ORIGIN_PRIMARY_MEMORY,J1939DCM_NODEADDRESS,&iLampStatus)!=DEM_FILTER_ACCEPTED
		  )
		{
			return result;
		}
		else
		{
			J1939Dcm_DmBuff.DMBuffLock = BUFF_LOCKED;
			J1939Dcm_DM01Buff[0] = (uint8)iLampStatus;
			J1939Dcm_DM01Buff[1] = (uint8)(0xff);
			getNextDtcResult=Dem_J1939DcmGetNextFilteredDTC(&dtc, &dtcOccurCounter,J1939DCM_NODEADDRESS);
			if(getNextDtcResult!=DEM_WRONG_FILTER)
			{
				if(getNextDtcResult==DEM_FILTERED_PENDING)/*The requested value is currently not available. The caller can retry later.*/
				{
					/*getNextDtcResult=DEM_FILTERED_OK or DEM_FILTERED_NO_MATCHING_DTC*/
					getNextDtcResult=Dem_J1939DcmGetNextFilteredDTC(&dtc, &dtcOccurCounter,J1939DCM_NODEADDRESS);
				}
				while((getNextDtcResult==DEM_FILTERED_OK)
				   && dtcCounter<Dem_Cfg_GlobalEventCount())
				{

					J1939Dcm_DM01Buff[2+dtcCounter*4] = (uint8)(dtc);
					J1939Dcm_DM01Buff[3+dtcCounter*4] = (uint8)(dtc >> 8);
					J1939Dcm_DM01Buff[4+dtcCounter*4] = (uint8)(dtc >>16 );
					J1939Dcm_DM01Buff[5+dtcCounter*4] = ((uint8)dtcOccurCounter & 0x7f);/***CM = 0 ,Version 4-DTC Recommended Version**/

					getNextDtcResult=Dem_J1939DcmGetNextFilteredDTC(&dtc, &dtcOccurCounter,J1939DCM_NODEADDRESS);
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
    }
    else
    {
    	result = E_NOT_OK;
    }
    return result;
}

#endif/*#if (USE_AUTOSARDEM_MODULE == STD_ON)*/
#endif


#if (USE_AUTOSARDEM_MODULE == STD_ON)
/*DM 02*/
/******************************************************************************
* Name         :J1939DcmDm02ReqHandle
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :Report DTC by status mask.
*
******************************************************************************/
//FUNC(Std_ReturnType,DCM_CODE) J1939Dcm_DemIf_Dm01DM02ReqHandle(uint8 Dm01Dm02ReqID )
#if 1
Std_ReturnType J1939Dcm_DemIf_Dm02ReqHandle(void)
{
	Std_ReturnType result = E_NOT_OK;
    uint32 dtc;
    uint16 dtcCounter=0;
    uint8  dtcOccurCounter=0;
    uint8 getNextDtcResult=DEM_WRONG_FILTER;
    J1939DcmLampStatusType iLampStatus = 0;
    static uint8 J1939Dcm_DM02Buff[J1939DM_DM01BUFFSIZE]={0};
#if 0
    if(J1939DCM_DM01REQID == Dm01Dm02ReqID)
    {
    	DtcStatusReqMask = 0x01;
    }else if (J1939DCM_DM02REQID == Dm01Dm02ReqID)
    {
    	DtcStatusReqMask = 0x08;
    }
    else
    {
    	return result;
    }
#endif

    if(BUFF_UNLOCK == J1939Dcm_DmBuff.DMBuffLock)
    {
    	if(Dem_J1939DcmSetDTCFilter(DEM_J1939DTC_PREVIOUSLY_ACTIVE,DEM_DTC_KIND_ALL_DTCS,\
    		 DEM_DTC_ORIGIN_PRIMARY_MEMORY,J1939DCM_NODEADDRESS,&iLampStatus)!=DEM_FILTER_ACCEPTED
    	  )
    	{
    		return result;
		}
		else
		{
			J1939Dcm_DmBuff.DMBuffLock = BUFF_LOCKED;
			J1939Dcm_DM02Buff[0] = (uint8)(iLampStatus );
			J1939Dcm_DM02Buff[1] = (uint8)(0xff);
			getNextDtcResult=Dem_J1939DcmGetNextFilteredDTC(&dtc, &dtcOccurCounter,J1939DCM_NODEADDRESS);
			if(getNextDtcResult!=DEM_WRONG_FILTER)
			{
				if(getNextDtcResult==DEM_FILTERED_PENDING)/*The requested value is currently not available. The caller can retry later.*/
				{
					/*getNextDtcResult=DEM_FILTERED_OK or DEM_FILTERED_NO_MATCHING_DTC*/
					getNextDtcResult=Dem_J1939DcmGetNextFilteredDTC(&dtc, &dtcOccurCounter,J1939DCM_NODEADDRESS);
				}
				while((getNextDtcResult==DEM_FILTERED_OK)
				   && dtcCounter<Dem_Cfg_GlobalEventCount())
				{
					J1939Dcm_DM02Buff[2+dtcCounter*4] = (uint8)(dtc);
					J1939Dcm_DM02Buff[3+dtcCounter*4] = (uint8)(dtc >> 8);
					J1939Dcm_DM02Buff[4+dtcCounter*4] = (uint8)(dtc >>16 );
					J1939Dcm_DM02Buff[5+dtcCounter*4] = ((uint8)dtcOccurCounter & 0x7f);/***CM = 0 ,Version 4-DTC Recommended Version**/

					getNextDtcResult=Dem_J1939DcmGetNextFilteredDTC(&dtc, &dtcOccurCounter,J1939DCM_NODEADDRESS);
					dtcCounter++;
				}
			}
			J1939Dcm_DmInfo.SduDataPtr = (SduDataPtrType)J1939Dcm_DM02Buff;
			J1939Dcm_DmInfo.SduLength = (PduLengthType)(dtcCounter*4 + 2);
			if(J1939Dcm_DmInfo.SduLength < 3)
			{
				J1939Dcm_DmInfo.SduLength = 8;
				J1939Dcm_DM02Buff[2] = 0u;
				J1939Dcm_DM02Buff[3] = 0u;
				J1939Dcm_DM02Buff[4] = 0u;
				J1939Dcm_DM02Buff[5] = 0u;
				J1939Dcm_DM02Buff[6] = 0xffu;
				J1939Dcm_DM02Buff[7] = 0xffu;
			}
			else if(J1939Dcm_DmInfo.SduLength < 8)
			{
			 J1939Dcm_DmInfo.SduLength = 8;
			 /*
			 J1939Dcm_DM02Buff[2] = 0u;
			 J1939Dcm_DM02Buff[3] = 0u;
			 J1939Dcm_DM02Buff[4] = 0u;
			 J1939Dcm_DM02Buff[5] = 0u;
			 */
			 J1939Dcm_DM02Buff[6] = 0xffu;
			 J1939Dcm_DM02Buff[7] = 0xffu;
			}
			J1939Dcm_DmInfo.SduDataPtr = (SduDataPtrType)J1939Dcm_DM02Buff;
			result = E_OK;
		}
    }
    else
    {
    	result = E_NOT_OK;
    }
    return result;
}

#endif/*#if (USE_AUTOSARDEM_MODULE == STD_ON)*/

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_DemIf_Dm03ReqHandle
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
Std_ReturnType J1939Dcm_DemIf_Dm03ReqHandle( void )
{
    Std_ReturnType result = E_NOT_OK;

    result = Dem_J1939DcmClearDTC(DEM_J1939DTC_CLEAR_PREVIOUSLY_ACTIVE,DEM_DTC_KIND_ALL_DTCS,J1939DCM_NODEADDRESS);
    J1939Dcm_DmInfo.SduLength = 0; /**don't need response**/
    return result;

}
/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_DemIf_Dm11ReqHandle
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
Std_ReturnType J1939Dcm_DemIf_Dm11ReqHandle( void )
{
    Std_ReturnType result = E_NOT_OK;

    result = Dem_J1939DcmClearDTC(DEM_J1939DTC_CLEAR_ALL,DEM_DTC_ORIGIN_PRIMARY_MEMORY,J1939DCM_NODEADDRESS);
    J1939Dcm_DmInfo.SduLength = 0; /**don't need response**/
    return result;

}

/* BEGIN_FUNCTION_HDR
********************************************************************************
* Function Name: J1939Dcm_DemIf_Dm13ReqHandle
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
Std_ReturnType J1939Dcm_DemIf_Dm13ReqHandle( void )
{
    Std_ReturnType result = E_NOT_OK;
    //if()
    J1939Dcm_DmInfo.SduLength = 0; /**don't need response**/
    result = E_OK;
    return result;
 }


#endif
