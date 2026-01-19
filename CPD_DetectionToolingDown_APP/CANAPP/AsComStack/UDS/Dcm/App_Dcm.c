/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: App_Dcm.c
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
*   1.0         2018/05/29    zhongliang.yang    N/A         Original 
*   1.1         xxxx/xx/xx    xxxxx              N/A         xxxxxxxx 
*
************************************************************************************************
* END_FILE_HDR*/

/**************************************************************************************************
* Include files
**************************************************************************************************/
#include "App_Dcm.h"
#include "Dcm.h"
#include "DTC_Collect.h"
#if(STD_ON == USE_OSEKNM_MODULE)
#include "OsekNm.h"
#endif 
#if(STD_ON == USE_AUTOSARNM_MODULE)
#include "CanNm.h"
#endif 


/**************************************************************************************************
* User Code
**************************************************************************************************/
static FUNC(void,DCM_CODE) GetMagicSeed( uint8* MSeed);
static FUNC(void,DCM_CODE) GetKey(uint8 Dcm_SecuirityLevel, uint8* MSeed,uint8* Key);

/* For 0x27 */
FUNC(void,DCM_CODE) GetMagicSeed( uint8* MSeed)
{
    // add you code here
    uint16 tempSeed = 0;
	uint32 seed = 0 ;
	//tempSeed = RunningCnt;
    seed =((uint32)(tempSeed) << 16) + tempSeed+0xAA55AA55;
    seed = 0xA190535F;  /***for test***/
    MSeed[0] = (uint8)((seed & 0xff000000) >> 24);
    MSeed[1] = (uint8)((seed & 0x00ff0000) >> 16);
    MSeed[2] = (uint8)((seed & 0x0000ff00) >> 8);
    MSeed[3] = (uint8)(seed & 0x000000ff);
}

FUNC(void,DCM_CODE) GetKey(uint8 Dcm_SecuirityLevel, uint8* MSeed,uint8* Key)
{
    // add you code here
    uint32 ACCESSMASK = 0x5839;
	uint8 Seed[4];
	uint8 Mask[4];
	uint8 Seed2[4];
	uint8 Key1[4];
	uint8 Key2[4];
	uint8 i;
	uint8 j = 3;

	uint8 xorArray[4] = {0x48,0x56,0x53,0x4D};
	uint8 calData[4];
	Seed[0] = MSeed[0];
	Seed[1] = MSeed[1];
	Seed[2] = MSeed[2];
	Seed[3] = MSeed[3];

	for(i=0;i<4;i++)
	{
	  calData[i]=Seed[i]^ xorArray[i] ;
	}

	Key[0]= (((calData[2]&0x03)<<6)|((calData[3]&0xFC)>>2));
	Key[1]= (((calData[3]&0x03)<<6)|(calData[0]&0x3F));
	Key[2]= ((calData[0]&0xFC)|((calData[1]&0xC0)>>6));
	Key[3]= ((calData[1]&0xFC)|(calData[2]&0x03));
}

#if(DCM_SERVICE_2F_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_ReturnControlToEcu0x740E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x740E(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x740E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x740E(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x740F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x740F(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x740F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x740F(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7410 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7410(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7410 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7410(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7411 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7411(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7411 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7411(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7412 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7412(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7412 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7412(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7413 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7413(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7413 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7413(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7414 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7414(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7414 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7414(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7415 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7415(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7415 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7415(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7416 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7416(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7416 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7416(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7417 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7417(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7417 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7417(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7418 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7418(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7418 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7418(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7419 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7419(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7419 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7419(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x741A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x741A(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x741A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x741A(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x741B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x741B(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x741B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x741B(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x741C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x741C(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x741C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x741C(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x741D 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x741D(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x741D 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x741D(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x741E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x741E(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x741E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x741E(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x741F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x741F(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x741F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x741F(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7420 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7420(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7420 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7420(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7421 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7421(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7421 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7421(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7422 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7422(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7422 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7422(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7423 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7423(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7423 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7423(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7424 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7424(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7424 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7424(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7425 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7425(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7425 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7425(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7426 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7426(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7426 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7426(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7427 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7427(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7427 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7427(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7428 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7428(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7428 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7428(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7429 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7429(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7429 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7429(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x742A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x742A(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x742A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x742A(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x742B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x742B(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x742B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x742B(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x742C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x742C(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x742C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x742C(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x742D 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x742D(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x742D 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x742D(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x742E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x742E(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x742E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x742E(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x742F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x742F(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x742F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x742F(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7430 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7430(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7430 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7430(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7431 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7431(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7431 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7431(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7432 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7432(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7432 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7432(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7433 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7433(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7433 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7433(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7434 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7434(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7434 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7434(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7435 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7435(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7435 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7435(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7436 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7436(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7436 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7436(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7437 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7437(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7437 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7437(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7438 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7438(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7438 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7438(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7439 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7439(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7439 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7439(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x743A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x743A(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x743A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x743A(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x743B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x743B(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x743B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x743B(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x743C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x743C(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x743C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x743C(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x743D 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x743D(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x743D 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x743D(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x743E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x743E(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x743E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x743E(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x743F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x743F(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x743F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x743F(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7440 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7440(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7440 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7440(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7441 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7441(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7441 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7441(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ReturnControlToEcu0x7442 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ReturnControlToEcu0x7442(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_ShortTermAdjustment0x7442 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_ShortTermAdjustment0x7442(Dcm_MsgContextType* pMsgContext)
{
	 /***add used code for state response  for example : 
	 pMsgContext->resData[4]=0x00;*********************/ 
    pMsgContext->resDataLen=4+gDcmDsdSubService_2F[0].RecordSizes.DcmDspDidControlStatusRecordSize;
    DsdInternal_ProcessingDone(pMsgContext);
}
#endif 

/* 31 */
/**************************************************************************************************
* Macros and Tyedef
**************************************************************************************************/
            
/* For 0x10 */
uint8 gsPendingFlag=0;
uint32 spresponseflag = 0;
/* For 0x19 */
static uint8 SupportedDTCPriority[NUM_OF_DTC]={
   0
};

uint32 SupportedDTCGroup=0x00;
uint32 SupportedDTC[NUM_OF_DTC]=
{
    0x910101,0x910103,0x910104,0x910105,0x910106,0x910107,0x910108,0x910109,0x91010A,0x91010B,0x910119,0x91011A,0x91011B,0x910122,0x910123,0x910124,0x910125,0x910126,0x910127,0x910128,0x910129,0x91012A,0x91012B,0x91012C,0x91012D,0x910135,0x910136,0x91014B,0x91014D,0x91014E,0x910150,0x910152,0x910154,0x910155,0x910157,0x910600,0x910601,0x910602,0x910603,0x910604,0x910605,0x910606,0x910607,0x910608,0x910609,0x91060A,0x91060B,0x91060C,0x91060D,0x91060E,0x91060F,0x910610,0x910611,0x910612,0x910613,0x910614,0x910615,0x910616,0x910617,0x910618,0x910619,0x91061A,0x91061B,0x91061C,0x91061D,0x91061E,0x91061F,0x910620,0x910621,0x910622,0x910623,0x910624,0x910625,0x910626,0x910627,0x910628,0x910629,0x91062A,0x91062B,0x91062C,0x91062D,0x91062E,0x91062F,0x910630,0x910631,0x910632,0x910633,0x910634,0x910635,0x910636,0x910637,0x910638,0x910639,0x91063A,0x91063B,0x91063C,0x91063D,0x91063E,0x91063F,0x910640,0x910641,0x910642,0x910643,0x910644,0x910645,0x910646,0x910647,0x910648,0x910649,0x91064A,0x91064B,0x91064C,0x91064D,0x91064E,0x91064F,0x910650,0x910651,0x910652,0x910653,0x910654,0x910655,0x910656,0x910657,0x910658,0x910659,0x91065A,0x91065B,0x91065C,0x91065D,0x91065E,0x91065F,0x910660,0x910661,0x910662,0x910663,0x910664,0x910665,0x910666,0x910667,0xD00250,0xD00251,0xD00252,0xD00253,0xD00254,0xD00255,0xD00256,0xD00257,0xD00258,0xD00259,0xD0025A,0xD0025B,0xD00873,0xD00874
};

uint8 DTCStatus[NUM_OF_DTC]=
{
    0x08
};
/* For 0x22 */
uint8 DATA_0x7400[1];
uint8 DATA_0x7401[1];
uint8 DATA_0x7402[1];
uint8 DATA_0x7403[1];
uint8 DATA_0x7404[1];
uint8 DATA_0x7405[1];
uint8 DATA_0x7406[1];
uint8 DATA_0x7407[1];
uint8 DATA_0x7408[1];
uint8 DATA_0x7409[1];
uint8 DATA_0x740A[1];
uint8 DATA_0x740B[1];
uint8 DATA_0x740C[1];
uint8 DATA_0x740D[1];
uint8 DATA_0x740E[1];
uint8 DATA_0x740F[1];
uint8 DATA_0x7410[1];
uint8 DATA_0x7411[1];
uint8 DATA_0x7412[1];
uint8 DATA_0x7413[1];
uint8 DATA_0x7414[1];
uint8 DATA_0x7415[1];
uint8 DATA_0x7416[1];
uint8 DATA_0x7417[1];
uint8 DATA_0x7418[1];
uint8 DATA_0x7419[1];
uint8 DATA_0x741A[1];
uint8 DATA_0x741B[1];
uint8 DATA_0x741C[1];
uint8 DATA_0x741D[1];
uint8 DATA_0x741E[1];
uint8 DATA_0x741F[1];
uint8 DATA_0x7420[1];
uint8 DATA_0x7421[1];
uint8 DATA_0x7422[1];
uint8 DATA_0x7423[1];
uint8 DATA_0x7424[1];
uint8 DATA_0x7425[1];
uint8 DATA_0x7426[1];
uint8 DATA_0x7427[1];
uint8 DATA_0x7428[1];
uint8 DATA_0x7429[1];
uint8 DATA_0x742A[1];
uint8 DATA_0x742B[1];
uint8 DATA_0x742C[1];
uint8 DATA_0x742D[1];
uint8 DATA_0x742E[1];
uint8 DATA_0x742F[1];
uint8 DATA_0x7430[1];
uint8 DATA_0x7431[1];
uint8 DATA_0x7432[1];
uint8 DATA_0x7433[1];
uint8 DATA_0x7434[1];
uint8 DATA_0x7435[1];
uint8 DATA_0x7436[1];
uint8 DATA_0x7437[1];
uint8 DATA_0x7438[1];
uint8 DATA_0x7439[1];
uint8 DATA_0x743A[1];
uint8 DATA_0x743B[1];
uint8 DATA_0x743C[1];
uint8 DATA_0x743D[1];
uint8 DATA_0x743E[1];
uint8 DATA_0x743F[1];
uint8 DATA_0x7440[1];
uint8 DATA_0x7441[1];
uint8 DATA_0x7442[1];
uint8 DATA_0x7443[16];
uint8 DATA_0x7501[1];
uint8 DATA_0x7502[1];
uint8 DATA_0x7503[1];
uint8 DATA_0xF180[7];
uint8 DATA_0xF181[7];
uint8 DATA_0xF182[7];
uint8 DATA_0xF183[42];
uint8 DATA_0xF184[42];
uint8 DATA_0xF185[42];
uint8 DATA_0xF187[13];
uint8 DATA_0xF18A[8];
uint8 DATA_0xF18B[4];
uint8 DATA_0xF18C[20];
uint8 DATA_0xF190[17];
uint8 DATA_0xF193[6];
uint8 DATA_0xF195[6];
/* For 0x2E */
uint8 gSaveDID7443Flag = 0;
uint8 gSaveDID7501Flag = 0;
uint8 gSaveDID7502Flag = 0;
uint8 gSaveDID7503Flag = 0;
uint8 gSaveDIDF183Flag = 0;
uint8 gSaveDIDF184Flag = 0;
uint8 gSaveDIDF185Flag = 0;
uint8 gSaveDIDF190Flag = 0;
uint8 gSaveDIDF195Flag = 0;
/* For 0x27 */
#if(DCM_SERVICE_27_ENABLED==STD_ON)
static uint8 MagicSeed[8] ;
#endif
/* For 0x28 */
uint8 gUds_CanRxAppFlag = CAN_START;
uint8 gUds_CanTxAppFlag = CAN_START;
/* For 0x85 */
uint8 gDTCRecordDiagControl = CAN_ACTIVE;

/**************************************************************************************************
* Global Function Implementation
**************************************************************************************************/
#if(DCM_GENERAL_DIAGNOSTIC_REQUEST_CTL==STD_ON)
/******************************************************************************
* Name         :App_DiagnosticActive 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :N/A  
* Return code  :N/A  
* Description  :Check is it possible to enable Dcm module.  
*                
******************************************************************************/
Std_ReturnType App_DiagnosticActive(void)
{
     return E_OK;
}
#endif 
#if(DCM_SERVICE_10_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_DefaultSession 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Default session callback function  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_DefaultSession(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint32 tempP2Star;
    /* Step 1:Transmit positive response*/

    if(GetSuppressPosResponseBit()==0)/* If positive response is supressed, dont' need make it */
    {
        #if(RESPONSE_WITH_P2TIMER==STD_ON)
        pMsgContext->resData[2]=(uint8)(gDcmDspSessionRow[0].DcmDspSessionP2ServerMax>>8);
        pMsgContext->resData[3]=(uint8)(gDcmDspSessionRow[0].DcmDspSessionP2ServerMax); 
        tempP2Star=gDcmDspSessionRow[0].DcmDspSessionP2StarServerMax/10;
        pMsgContext->resData[4]=(uint8)(tempP2Star>>8);
        pMsgContext->resData[5]=(uint8)(tempP2Star);
        pMsgContext->resDataLen=6;
        #else
        pMsgContext->resDataLen=2;
        #endif
        DsdInternal_ProcessingDone(pMsgContext);
    }
    else
    {
        DsdInternal_ProcessingDoneNoResponse();
    }  
	 App_DefaultSessionPost(E_OK);
}

/******************************************************************************
* Name         :App_DefaultSessionSessionPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Jump to default session once positive response is transmitted.  
*               Otherwise, do not change session type. 
******************************************************************************/
FUNC(void,DCM_CODE) App_DefaultSessionPost(Std_ReturnType Result)
{
    uint8 i=0;
    if(Result==E_OK)
    {
        Set_SesCtrl(DCM_SESSION_DEFAULTSESSION);                                              
        for(i=0;i<KIND_OF_SECURITY_LEVEL;i++)
        {
            gSecurityAcessSequence[i]=0;
        }
        gSecLevelType=DCM_SEC_LEV_LOCK;
        
         //reset routine Control
         #if(DCM_SERVICE_31_ENABLED==STD_ON)
         gRountineControlDidHandle=0xFFu;/* Reset */           
         for(i=0;i<NUMBER_OF_RID;i++) 
         {
             gRountineControlSequence[i] = 0;
      
         }
         #endif
        
        // add you code here
		 gUds_CanRxAppFlag = CAN_START;
		 gUds_CanTxAppFlag = CAN_START;
		 gDTCRecordDiagControl = CAN_ACTIVE;
		 #if(USE_OSEKNM_MODULE == STD_ON)
		 	CanNm_Talk(0);
		 #endif
		 #if(USE_AUTOSARNM_MODULE == STD_ON)
		 	CanNm_EnableCommunication(0);
         #endif
    }
    else
    {
    }
}
/******************************************************************************
* Name         :App_ProgrammingSession 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Default session callback function  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_ProgrammingSession(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{

    uint32 tempP2Star;
    
    static uint8 DelyMoCycleTimer=0;
    /* Step 1:Transmit positive response*/
    if(GetSuppressPosResponseBit() == 1 )
    {
    	spresponseflag = CAN_ACTIVE;
    }
    else
    {
    	spresponseflag = CAN_INACTIVE;
    	DslInternal_RCRResponsePending(1);
    }
    if(DelyMoCycleTimer >= 1)
    {
    	gsPendingFlag = 0x1;
    	DelyMoCycleTimer = 0;
    }
    DelyMoCycleTimer++;
    return;
    
    /******responsed by BT , So follow response_code is not used. start*******/
    if(GetSuppressPosResponseBit()==0)/* If positive response is supressed, dont' need make it */
    {
    	#if(RESPONSE_WITH_P2TIMER==STD_ON)
    	pMsgContext->resData[2]=(uint8)(gDcmDspSessionRow[0].DcmDspSessionP2ServerMax>>8);
    	pMsgContext->resData[3]=(uint8)(gDcmDspSessionRow[0].DcmDspSessionP2ServerMax);
    	tempP2Star=gDcmDspSessionRow[0].DcmDspSessionP2StarServerMax/10;
    	pMsgContext->resData[4]=(uint8)(tempP2Star>>8);
    	pMsgContext->resData[5]=(uint8)(tempP2Star);
    	pMsgContext->resDataLen=6;
    	#else
    	pMsgContext->resDataLen=2;
    	#endif
    	DsdInternal_ProcessingDone(pMsgContext);
    }
    else
    {
    	DsdInternal_ProcessingDoneNoResponse();
    }
    /******responsed by BT , So follow response_code is not used end*********/
}
/******************************************************************************
* Name         :App_ProgrammingSessionSessionPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Jump to default session once positive response is transmitted.  
*               Otherwise, do not change session type. 
******************************************************************************/
FUNC(void,DCM_CODE) App_ProgrammingSessionPost(Std_ReturnType Result)
{


    uint8 i=0;
    if(Result==E_OK)
    {
		 gS3ServerTimerStartFlag = DCM_FLAG_ACTIVE;
		 Set_S3_Server_Timer(gDcmDspNonDefaultSessionS3Server); 
        Set_SesCtrl(DCM_SESSION_PROGRAMMINGSESSION);
        for(i=0;i<KIND_OF_SECURITY_LEVEL;i++)
        {
            gSecurityAcessSequence[i]=0;
        }
        gSecLevelType=DCM_SEC_LEV_LOCK;
        
         //reset routine Control
         #if(DCM_SERVICE_31_ENABLED==STD_ON)
         gRountineControlDidHandle=0xFFu;/* Reset */           
         for(i=0;i<NUMBER_OF_RID;i++) 
         {
             gRountineControlSequence[i] = 0;
      
         }
         #endif
        
        // add you code here
    }
    else
    {
    }
}
/******************************************************************************
* Name         :App_ExtendedDiagnosticSession 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Default session callback function  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_ExtendedDiagnosticSession(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint32 tempP2Star;
    /* Step 1:Transmit positive response*/

    if(GetSuppressPosResponseBit()==0)/* If positive response is supressed, dont' need make it */
    {
        #if(RESPONSE_WITH_P2TIMER==STD_ON)
        pMsgContext->resData[2]=(uint8)(gDcmDspSessionRow[0].DcmDspSessionP2ServerMax>>8);
        pMsgContext->resData[3]=(uint8)(gDcmDspSessionRow[0].DcmDspSessionP2ServerMax); 
        tempP2Star=gDcmDspSessionRow[0].DcmDspSessionP2StarServerMax/10;
        pMsgContext->resData[4]=(uint8)(tempP2Star>>8);
        pMsgContext->resData[5]=(uint8)(tempP2Star);
        pMsgContext->resDataLen=6;
        #else
        pMsgContext->resDataLen=2;
        #endif
        DsdInternal_ProcessingDone(pMsgContext);
    }
    else
    {
        DsdInternal_ProcessingDoneNoResponse();
    }  
	 App_ExtendedDiagnosticSessionPost(E_OK);
}

/******************************************************************************
* Name         :App_ExtendedDiagnosticSessionSessionPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Jump to default session once positive response is transmitted.  
*               Otherwise, do not change session type. 
******************************************************************************/
FUNC(void,DCM_CODE) App_ExtendedDiagnosticSessionPost(Std_ReturnType Result)
{
    uint8 i=0;
    if(Result==E_OK)
    {
		 gS3ServerTimerStartFlag = DCM_FLAG_ACTIVE; 
		 Set_S3_Server_Timer(gDcmDspNonDefaultSessionS3Server); 

        Set_SesCtrl(DCM_SESSION_EXTENDEDDIAGNOSTICSESSION);                                              
        for(i=0;i<KIND_OF_SECURITY_LEVEL;i++)
        {
            gSecurityAcessSequence[i]=0;
        }
        gSecLevelType=DCM_SEC_LEV_LOCK;
        
         //reset routine Control
         #if(DCM_SERVICE_31_ENABLED==STD_ON)
         gRountineControlDidHandle=0xFFu;/* Reset */           
         for(i=0;i<NUMBER_OF_RID;i++) 
         {
             gRountineControlSequence[i] = 0;
      
         }
         #endif
        
        // add you code here
    }
    else
    {
    }
}
#endif 
#if(DCM_SERVICE_11_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_HardReset 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :HardReset.  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_HardReset(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    static uint8 DelyMoCycleTimer=0;
    if(GetSuppressPosResponseBit() == 1 )
    {
    	spresponseflag = CAN_ACTIVE;
    }
    else
    {
    	spresponseflag = CAN_INACTIVE;
    	DslInternal_RCRResponsePending(1);
    }
    if(DelyMoCycleTimer >= 1)
    {
    	gsPendingFlag = 0x2;
    	DelyMoCycleTimer = 0;
    }
    DelyMoCycleTimer++;
    return ;
    
    /******responsed by BT , So follow response_code is not used start*******/
    pMsgContext->resData[1]= 0x01;
    pMsgContext->resDataLen=2;
    DsdInternal_ProcessingDone(pMsgContext);
    /******responsed by BT , So follow response_code is not used end*********/
}
/******************************************************************************
* Name         :App_HardResetPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Std_ReturnType Result  
* Return code  :N/A  
* Description  : 
******************************************************************************/
FUNC(void,DCM_CODE) App_HardResetPost(Std_ReturnType Result)
{
    uint8 i=0;

    if(Result==E_OK)
    {
        Set_SesCtrl(DCM_SESSION_DEFAULTSESSION);

        for(i=0;i<KIND_OF_SECURITY_LEVEL;i++)
        {
            gSecurityAcessSequence[i]=0;
        }
        gSecLevelType=DCM_SEC_LEV_LOCK;
           //reset routine Control
         #if(DCM_SERVICE_31_ENABLED==STD_ON)
         gRountineControlDidHandle=0xFFu;           
         for(i=0;i<NUMBER_OF_RID;i++) 
         {
             gRountineControlSequence[i] = 0;
      
         }
         #endif
        /* Reset from here */                    
    }
    else
    {
    }


}

/******************************************************************************
* Name         :App_SoftReset 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :SoftReset.  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_SoftReset(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
        pMsgContext->resData[1]= 0x03;
        pMsgContext->resDataLen=2;
        DsdInternal_ProcessingDone(pMsgContext);   
}

/******************************************************************************
* Name         :App_SoftResetPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Std_ReturnType Result  
* Return code  :N/A  
* Description  : 
******************************************************************************/
FUNC(void,DCM_CODE) App_SoftResetPost(Std_ReturnType Result)
{
    uint8 i=0;

    if(Result==E_OK)
    {
        Set_SesCtrl(DCM_SESSION_DEFAULTSESSION);

        for(i=0;i<KIND_OF_SECURITY_LEVEL;i++)
        {
            gSecurityAcessSequence[i]=0;
        }
        gSecLevelType=DCM_SEC_LEV_LOCK;
         #if(DCM_SERVICE_31_ENABLED==STD_ON)
         gRountineControlDidHandle=0xFFu;           
         for(i=0;i<NUMBER_OF_RID;i++) 
         {
             gRountineControlSequence[i] = 0;
      
         }
         #endif
    }
    else
    {
    }

  gsPendingFlag = 0xFF;
}

#endif 
#if(DCM_SERVICE_14_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_ClearDiagnosticInformation 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A 
* Description  :Clear single DTC or group of DTC.  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_ClearDiagnosticInformation(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 error=0;
    uint32 Dtc;
    uint32 i;

    Dtc=Make32Bit(pMsgContext->reqData[1],pMsgContext->reqData[2],pMsgContext->reqData[3]);
    for(i=0;i<NUM_OF_DTC;i++)
    {
        if(Dtc==SupportedDTC[i])
        {
            i=NUM_OF_DTC;                                
        }
        else
        {
            if(i==NUM_OF_DTC-1)
            {
                if( (Dtc!=0xffffff) && (Dtc!=SupportedDTCGroup))
                {
                    error=1;
                    DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE); 
                }
                else
                {
                }
            }
            else
            {
            }
        }
    }
    if(error==0)
    {
        for(i=0;i<NUM_OF_DTC;i++)
        {
           DTCStatus[i]=0;        
        }
        pMsgContext->resDataLen=1; 
        DsdInternal_ProcessingDone(pMsgContext);
		 DTC_Status_14Service_Hook(Dtc);
        //clear you DTC information here
    }
    else
    {
    }
}
#endif
#if(DCM_SERVICE_22_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_Read0x7400 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7400(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x00;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7400].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7400[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7400].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7400].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7401 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7401(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x01;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7401].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7401[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7401].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7401].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7402 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7402(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x02;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7402].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7402[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7402].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7402].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7403 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7403(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x03;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7403].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7403[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7403].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7403].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7404 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7404(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x04;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7404].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7404[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7404].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7404].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7405 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7405(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x05;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7405].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7405[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7405].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7405].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7406 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7406(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x06;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7406].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7406[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7406].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7406].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7407 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7407(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x07;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7407].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7407[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7407].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7407].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7408 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7408(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x08;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7408].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7408[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7408].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7408].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7409 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7409(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x09;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7409].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7409[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7409].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7409].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x740A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x740A(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x0A;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x740A].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x740A[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x740A].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x740A].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x740B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x740B(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x0B;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x740B].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x740B[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x740B].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x740B].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x740C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x740C(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x0C;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x740C].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x740C[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x740C].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x740C].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x740D 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x740D(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x0D;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x740D].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x740D[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x740D].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x740D].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x740E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x740E(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x0E;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x740E].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x740E[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x740E].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x740E].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x740F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x740F(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x0F;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x740F].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x740F[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x740F].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x740F].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7410 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7410(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x10;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7410].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7410[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7410].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7410].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7411 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7411(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x11;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7411].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7411[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7411].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7411].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7412 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7412(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x12;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7412].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7412[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7412].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7412].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7413 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7413(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x13;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7413].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7413[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7413].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7413].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7414 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7414(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x14;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7414].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7414[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7414].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7414].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7415 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7415(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x15;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7415].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7415[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7415].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7415].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7416 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7416(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x16;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7416].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7416[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7416].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7416].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7417 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7417(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x17;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7417].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7417[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7417].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7417].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7418 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7418(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x18;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7418].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7418[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7418].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7418].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7419 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7419(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x19;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7419].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7419[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7419].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7419].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x741A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x741A(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x1A;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x741A].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x741A[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x741A].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x741A].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x741B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x741B(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x1B;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x741B].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x741B[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x741B].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x741B].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x741C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x741C(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x1C;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x741C].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x741C[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x741C].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x741C].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x741D 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x741D(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x1D;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x741D].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x741D[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x741D].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x741D].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x741E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x741E(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x1E;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x741E].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x741E[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x741E].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x741E].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x741F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x741F(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x1F;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x741F].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x741F[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x741F].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x741F].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7420 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7420(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x20;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7420].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7420[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7420].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7420].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7421 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7421(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x21;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7421].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7421[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7421].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7421].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7422 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7422(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x22;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7422].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7422[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7422].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7422].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7423 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7423(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x23;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7423].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7423[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7423].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7423].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7424 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7424(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x24;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7424].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7424[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7424].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7424].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7425 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7425(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x25;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7425].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7425[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7425].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7425].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7426 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7426(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x26;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7426].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7426[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7426].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7426].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7427 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7427(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x27;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7427].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7427[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7427].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7427].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7428 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7428(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x28;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7428].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7428[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7428].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7428].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7429 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7429(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x29;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7429].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7429[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7429].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7429].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x742A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x742A(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x2A;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x742A].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x742A[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x742A].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x742A].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x742B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x742B(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x2B;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x742B].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x742B[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x742B].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x742B].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x742C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x742C(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x2C;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x742C].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x742C[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x742C].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x742C].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x742D 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x742D(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x2D;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x742D].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x742D[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x742D].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x742D].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x742E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x742E(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x2E;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x742E].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x742E[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x742E].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x742E].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x742F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x742F(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x2F;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x742F].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x742F[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x742F].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x742F].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7430 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7430(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x30;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7430].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7430[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7430].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7430].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7431 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7431(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x31;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7431].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7431[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7431].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7431].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7432 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7432(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x32;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7432].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7432[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7432].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7432].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7433 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7433(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x33;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7433].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7433[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7433].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7433].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7434 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7434(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x34;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7434].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7434[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7434].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7434].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7435 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7435(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x35;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7435].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7435[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7435].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7435].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7436 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7436(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x36;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7436].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7436[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7436].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7436].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7437 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7437(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x37;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7437].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7437[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7437].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7437].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7438 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7438(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x38;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7438].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7438[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7438].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7438].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7439 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7439(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x39;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7439].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7439[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7439].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7439].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x743A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x743A(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x3A;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x743A].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x743A[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x743A].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x743A].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x743B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x743B(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x3B;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x743B].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x743B[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x743B].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x743B].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x743C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x743C(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x3C;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x743C].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x743C[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x743C].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x743C].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x743D 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x743D(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x3D;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x743D].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x743D[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x743D].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x743D].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x743E 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x743E(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x3E;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x743E].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x743E[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x743E].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x743E].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x743F 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x743F(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x3F;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x743F].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x743F[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x743F].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x743F].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7440 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7440(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x40;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7440].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7440[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7440].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7440].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7441 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7441(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x41;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7441].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7441[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7441].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7441].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7442 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7442(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x42;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7442].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7442[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7442].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7442].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7443 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7443(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x74;
    pMsgContext->resData[1]=0x43;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7443].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7443[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7443].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7443].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7501 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7501(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x75;
    pMsgContext->resData[1]=0x01;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7501].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7501[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7501].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7501].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7502 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7502(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x75;
    pMsgContext->resData[1]=0x02;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7502].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7502[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7502].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7502].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0x7503 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0x7503(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0x75;
    pMsgContext->resData[1]=0x03;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x7503].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0x7503[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x7503].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x7503].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF180 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF180(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x80;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF180].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF180[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF180].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF180].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF181 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF181(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x81;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF181].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF181[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF181].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF181].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF182 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF182(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x82;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF182].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF182[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF182].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF182].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF183 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF183(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x83;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF183].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF183[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF183].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF183].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF184 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF184(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x84;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF184].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF184[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF184].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF184].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF185 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF185(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x85;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF185].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF185[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF185].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF185].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF187 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF187(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x87;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF187].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF187[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF187].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF187].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF18A 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF18A(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x8A;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF18A].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF18A[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF18A].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF18A].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF18B 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF18B(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x8B;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF18B].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF18B[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF18B].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF18B].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF18C 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF18C(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x8C;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF18C].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF18C[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF18C].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF18C].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF190 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF190(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x90;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF190].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF190[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF190].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF190].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF193 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF193(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x93;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF193].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF193[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF193].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF193].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

/******************************************************************************
* Name         :App_Read0xF195 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :activeDiagnosticSessionDataIdentifier,Data lenth=1 Byte  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Read0xF195(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
 
    uint8 i;
    pMsgContext->resData[0]=0xF1;
    pMsgContext->resData[1]=0x95;
    for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF195].DcmDspDataSize;i++)
    {
        pMsgContext->resData[2+i]=DATA_0xF195[i];
    }
    #if(DCM_SERVICE_22_COMBINED_DID==STD_ON)
    DsdInternal_DidProcessingDone();
    #else
    pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF195].DcmDspDataSize+2);
    pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF195].DcmDspDataSize+2);
    DsdInternal_ProcessingDone(pMsgContext);
    #endif 	
}

#endif 
#if(DCM_SERVICE_2E_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_Write0x7443 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Write0x7443(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
    for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0x7443].DcmDspDataSize;i++)
    {
        DATA_0x7443[i] = pMsgContext->resData[2+i];
    }
    gSaveDID7443Flag =1;
	 DslInternal_RCRResponsePending(1);
    gMsgContextType.resDataLen=3;
    DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Write0x7501 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Write0x7501(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
    for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0x7501].DcmDspDataSize;i++)
    {
        DATA_0x7501[i] = pMsgContext->resData[2+i];
    }
    gSaveDID7501Flag =1;
	 DslInternal_RCRResponsePending(1);
    gMsgContextType.resDataLen=3;
    DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Write0x7502 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Write0x7502(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
    for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0x7502].DcmDspDataSize;i++)
    {
        DATA_0x7502[i] = pMsgContext->resData[2+i];
    }
    gSaveDID7502Flag =1;
	 DslInternal_RCRResponsePending(1);
    gMsgContextType.resDataLen=3;
    DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Write0x7503 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Write0x7503(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
    for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0x7503].DcmDspDataSize;i++)
    {
        DATA_0x7503[i] = pMsgContext->resData[2+i];
    }
    gSaveDID7503Flag =1;
	 DslInternal_RCRResponsePending(1);
    gMsgContextType.resDataLen=3;
    DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Write0xF183 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Write0xF183(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
    for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0xF183].DcmDspDataSize;i++)
    {
        DATA_0xF183[i] = pMsgContext->resData[2+i];
    }
    gSaveDIDF183Flag =1;
	 DslInternal_RCRResponsePending(1);
    gMsgContextType.resDataLen=3;
    DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Write0xF184 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Write0xF184(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
    for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0xF184].DcmDspDataSize;i++)
    {
        DATA_0xF184[i] = pMsgContext->resData[2+i];
    }
    gSaveDIDF184Flag =1;
	 DslInternal_RCRResponsePending(1);
    gMsgContextType.resDataLen=3;
    DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Write0xF185 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Write0xF185(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
    for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0xF185].DcmDspDataSize;i++)
    {
        DATA_0xF185[i] = pMsgContext->resData[2+i];
    }
    gSaveDIDF185Flag =1;
	 DslInternal_RCRResponsePending(1);
    gMsgContextType.resDataLen=3;
    DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Write0xF190 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Write0xF190(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
    for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0xF190].DcmDspDataSize;i++)
    {
        DATA_0xF190[i] = pMsgContext->resData[2+i];
    }
    gSaveDIDF190Flag =1;
	 DslInternal_RCRResponsePending(1);
    gMsgContextType.resDataLen=3;
    DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Write0xF195 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Write0xF195(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
    for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0xF195].DcmDspDataSize;i++)
    {
        DATA_0xF195[i] = pMsgContext->resData[2+i];
    }
    gSaveDIDF195Flag =1;
	 DslInternal_RCRResponsePending(1);
    gMsgContextType.resDataLen=3;
    DsdInternal_ProcessingDone(pMsgContext);
}

#endif 
/* 19 */
/******************************************************************************
* Name         :App_ReportNumberOfDTCByStatusMask 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A 
* Description  :Report number of DTC by status mask.  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_ReportNumberOfDTCByStatusMask(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
   //uint8  result=0;
    uint16 counter=0;
    uint8  DtcStatus;
    DtcStatus=pMsgContext->reqData[2];
        for(i=0;i<NUM_OF_DTC;i++)
        {
            if((DtcStatus&DTCStatusAvailabilityMask&DTCStatus[i])!=0)
            {
                counter++;
            }
            else
            {  
            }
        }
        pMsgContext->resData[2]=DTCStatusAvailabilityMask;
        pMsgContext->resData[3]=0x00;/* 0x00 ISO15031-6Format,0x01 ISO14229-1Format,0x02 J1939 Format */
        pMsgContext->resData[4]=(uint8)(counter>>8);
        pMsgContext->resData[5]=(uint8)(counter);
        pMsgContext->resDataLen=6;/* Always equals 6 */ 

    	 DsdInternal_ProcessingDone(pMsgContext);
    }
/******************************************************************************
* Name         :App_ReportDTCByStatusMask 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Report DTC by status mask.  
*                
******************************************************************************/
#if 0
FUNC(void,DCM_CODE) App_ConverDTCFormat_Inter(uint8* dest_buff,uint8 dtc_index){
     
     if(dtc_index<NUM_OF_DTC){
      
         *dest_buff     = (uint8)SupportedDTC[dtc_index]; //High
         *(dest_buff+1) = (uint8)(SupportedDTC[dtc_index]>>8u); //Middle
         *(dest_buff+2) = (uint8)(((SupportedDTC[dtc_index]>>11u)&0xE0)|(SupportedDTCPriority[dtc_index]&0x1F));//Low
          
     }
}
#endif
/******************************************************************************
* Name         :App_ReportDTCByStatusMask 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Report DTC by status mask.  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_ReportDTCByStatusMask(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i;
    uint16 counter=0;
    uint8  DtcStatus;
    DtcStatus=pMsgContext->reqData[2];
   
    for(i=0;i<NUM_OF_DTC;i++)
    {
        if((DtcStatus&DTCStatusAvailabilityMask&DTCStatus[i])!=0)
        {
            pMsgContext->resData[3+counter*4]=(uint8)(SupportedDTC[i]>>16);
            pMsgContext->resData[4+counter*4]=(uint8)(SupportedDTC[i]>>8);
            pMsgContext->resData[5+counter*4]=(uint8)SupportedDTC[i];
            pMsgContext->resData[6+counter*4]=DTCStatus[i]; 
            counter++;
        }
        else
        {
        }
    }
    pMsgContext->resData[1]=pMsgContext->reqData[1];
    pMsgContext->resData[2]=DTCStatusAvailabilityMask;
    pMsgContext->resDataLen=3+(counter*4);

    DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_ReportDTCSnapshotRecordByDTCNumber 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_ReportDTCSnapshotRecordByDTCNumber(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 error=0;
    uint32 Dtc;
    uint8 i = 0;
    uint8 sanpshotDIDSize;
    uint8 sanpshotnum;
    uint8 sanpshotInfonum;
    uint8 sanpshotindex;
	uint8 DTCSnapshotHandle = 0;
    uint8 DTCSnapshotRecordNumber;
    uint8 DTCSnapshotRecordTotalLength = 0;
    DTCSnapshotRecordNumber = pMsgContext->reqData[5];

        Dtc=Make32Bit(pMsgContext->reqData[2],pMsgContext->reqData[3],pMsgContext->reqData[4]);
        for(i=0;i<NUM_OF_DTC;i++)
        {
            if(Dtc==SupportedDTC[i])
            {

                DTCSnapshotHandle = i; 
				 pMsgContext->reqData[5] = DTCStatus[DTCSnapshotHandle]; 
                i=NUM_OF_DTC;                                
            }
            else
            {
                if(i==NUM_OF_DTC-1)
                {
                    if(Dtc!=0xffffff)
                    {
                        error=1;
                        DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE); 
                    }
                    else
                    {
                    }
                }
                else
                {
                }
            }
        }

    if(error==0)
    {
    	switch(DTCSnapshotRecordNumber)
		{
		  case 0xFF: /*return all DTCSnapshotRecordnumber*/
		  case 0x01:
 					
			if((DTCStatus[DTCSnapshotHandle] & 0x09) != 0)
			{
				pMsgContext->resData[6] = 0x01;/*DTCSnapshotRecordNumber #2*/
				pMsgContext->resData[7] = SNAPSHOT_RECORD_NUM;//0x04;/*DTCSnapshotRecordNumberOfIdentifiers #2*/
				sanpshotindex = 0x08;
				for(sanpshotnum=0; sanpshotnum < SNAPSHOT_RECORD_NUM ; sanpshotnum++)
				{   
					for(sanpshotDIDSize=0 ; sanpshotDIDSize < DTC_SnapShot_Config[sanpshotnum].DtcRecordDIDSize; sanpshotDIDSize++)
					{
						pMsgContext->resData[sanpshotindex++] = (uint8)((DTC_SnapShot_Config[sanpshotnum].DtcRecordDID >> ((DTC_SnapShot_Config[sanpshotnum].DtcRecordDIDSize - 1 - sanpshotDIDSize)*8)));
						
					}
					
					DTCSnapshotRecordTotalLength = DTCSnapshotRecordTotalLength + DTC_SnapShot_Config[sanpshotnum].DtcRecordDIDSize + DTC_SnapShot_Config[sanpshotnum].DTCRecordInfoLength;
					for(sanpshotInfonum =0 ; sanpshotInfonum < DTC_SnapShot_Config[sanpshotnum].DTCRecordInfoLength;sanpshotInfonum++)
					{
					
						pMsgContext->resData[sanpshotindex++] = (uint8)SnapShot[DTCSnapshotHandle][sanpshotnum][sanpshotInfonum];
						
					}
				}
			}
			else 
			{
				/*do nothing*/
			}
			
			DTCSnapshotRecordTotalLength = DTCSnapshotRecordTotalLength+8;/* change according to App	,if the current DTCSnapshotRecordNumber is not available the length should 0*/
		  break;

		  default:
			DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE); 
			error = 1;

		  break;

		}

  		if((DTCStatus[DTCSnapshotHandle] & 0x09) != 0)
         {
            pMsgContext->resDataLen = DTCSnapshotRecordTotalLength;
          }
        else
        {
            pMsgContext->resDataLen = 6;
        }
        DsdInternal_ProcessingDone(pMsgContext);
    }
    else
    {
     DsdInternal_ProcessingDone(pMsgContext);
    }
}
/******************************************************************************
* Name         :App_ReportDTCExtendedDataRecordByDTCNumber 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_ReportDTCExtendedDataRecordByDTCNumber(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{

    uint8 error=0;
    uint32 Dtc;
    uint8 i = 0;
    uint8 extendeddataDIDSize;
    uint8 extendeddatanum;
    uint8 extendeddataInfonum;
    uint8 extendeddataindex;
	uint8 DTCExtendedDataHandle = 0;
	uint8 DTCExtendedDataRecordNumber;
    uint8 DTCExtendedDataRecordLength = 0;
    DTCExtendedDataRecordNumber = pMsgContext->reqData[5];

        Dtc=Make32Bit(pMsgContext->reqData[2],pMsgContext->reqData[3],pMsgContext->reqData[4]);
        for(i=0;i<NUM_OF_DTC;i++)
        {
            if(Dtc==SupportedDTC[i])
            {
                DTCExtendedDataHandle=i;
				 pMsgContext->reqData[5] = DTCStatus[DTCExtendedDataHandle]; 
                i=NUM_OF_DTC;                                
            }
            else
            {
                if(i==NUM_OF_DTC-1)
                {
                    if(Dtc!=0xffffff)
                    {
                        error=1;
                        DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE); 
                    }
                    else
                    {
                    }
                }
                else
                {
                }
            }
        }

    if(error==0)
    {

    	switch(DTCExtendedDataRecordNumber)
		{

    		case 0xFF: /*return all DTCExtendedDataRecordNumber*/
    			extendeddataindex = 6;
				for(extendeddatanum=0; extendeddatanum < EXTENDED_DATA_RECORD_NUM ; extendeddatanum++)
				{ 
					for(extendeddataDIDSize=0 ; extendeddataDIDSize < DTC_ExtendedData_Config[extendeddatanum].DtcRecordDIDSize; extendeddataDIDSize++)
					{
						pMsgContext->resData[extendeddataindex++] = (uint8)((DTC_ExtendedData_Config[extendeddatanum].DtcRecordDID >> ((DTC_ExtendedData_Config[extendeddatanum].DtcRecordDIDSize - 1 - extendeddataDIDSize)*8)));
					}
					DTCExtendedDataRecordLength = DTCExtendedDataRecordLength + DTC_ExtendedData_Config[extendeddatanum].DtcRecordDIDSize + DTC_ExtendedData_Config[extendeddatanum].DTCRecordInfoLength;
					for(extendeddataInfonum =0 ; extendeddataInfonum < DTC_ExtendedData_Config[extendeddatanum].DTCRecordInfoLength;extendeddataInfonum++)
					{
						pMsgContext->resData[extendeddataindex++] = (uint8)ExtendedData[DTCExtendedDataHandle][extendeddatanum][extendeddataInfonum];
					}
				}
		  	DTCExtendedDataRecordLength = DTCExtendedDataRecordLength+6;

		  	break;

		  	default:
				DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE);
				error = 1;

		  	break;
			}

	 	 if((DTCStatus[DTCExtendedDataHandle] & 0x09) != 0)
        {
            pMsgContext->resDataLen = DTCExtendedDataRecordLength;
        }
        else
        {
            pMsgContext->resDataLen = 6;
        }
        DsdInternal_ProcessingDone(pMsgContext);
    }
    else
    {
     DsdInternal_ProcessingDone(pMsgContext);
    }
}

/******************************************************************************
* Name         :App_ReportSupportedDTC 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_ReportSupportedDTC(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    //uint8 result=0;
    uint32 i;
    pMsgContext->resData[2]=DTCStatusAvailabilityMask;
    for(i=0;i<NUM_OF_DTC;i++)
    {
       pMsgContext->resData[3+i*4]=(uint8)(SupportedDTC[i]>>16);
       pMsgContext->resData[4+i*4]=(uint8)(SupportedDTC[i]>>8);
       pMsgContext->resData[5+i*4]=(uint8)(SupportedDTC[i]);
       pMsgContext->resData[6+i*4]=DTCStatus[i]; 
    }
    pMsgContext->resDataLen=3+NUM_OF_DTC*4;
    DsdInternal_ProcessingDone(pMsgContext);
}
/* 23 */
/* 27 */
#if(DCM_SERVICE_27_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_Request_Seed_L1 
* Called by    :Dcm  
* Preconditions:Dcm_MsgContextType* pMsgContext 
* Parameters   :N/A  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/

FUNC(void,DCM_CODE) App_Request_Seed_L1(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
     uint8 i;


    GetMagicSeed(MagicSeed);
    pMsgContext->resData[1]=pMsgContext->reqData[1];
    for(i=0;i<gDcmDspSecurityRow[0].DcmDspSecuritySeedSize;i++)
    {
        /* add user code here ,generate App Seed */
        gMsgContextType.resData[2+i]=MagicSeed[i];
    }
    pMsgContext->resDataLen=gDcmDspSecurityRow[0].DcmDspSecuritySeedSize+2; 
    DsdInternal_ProcessingDone(pMsgContext); 
}

/******************************************************************************
* Name         :App_Send_Key_L1 
* Called by    :Dcm  
* Preconditions:Dcm_MsgContextType* pMsgContext 
* Parameters   :N/A  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Send_Key_L1(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i,temp=0;
    uint8 key[4];
    
    
    GetKey(DCM_SEC_LEV_L1,MagicSeed,key);
    for(i=0;i<gDcmDspSecurityRow[0].DcmDspSecurityKeySize;i++)
    {
        /* add user code here ,check key according App Seed */

       if(pMsgContext->reqData[2+i]!=key[i])
       {
            temp++;
            i= gDcmDspSecurityRow[0].DcmDspSecurityKeySize;
        } 
        else 
        {
        
        }
    }

    if(temp==0)
    {
        DsdInternal_SecurityAccessKeyCompared(DCM_SEC_LEV_L1,KEY_IS_VALID);
        pMsgContext->resDataLen=2;
        DsdInternal_ProcessingDone(pMsgContext);
    }
    else
    {
        DsdInternal_SecurityAccessKeyCompared(DCM_SEC_LEV_L1,KEY_IS_NOT_VALID);
		 if(gSecurityAcessAttempNumberExceeded[gCurrentSecurityAccessRequestLevel - 1] == 1)
		 {
		 	DsdInternal_SetNegResponse(pMsgContext,DCM_E_EXCEEDNUMBEROFATTEMPTS);
		 }
		 else
		 {
        	DsdInternal_SetNegResponse(pMsgContext,DCM_E_INVALIDKEY);
		 }
    }
}

/******************************************************************************
* Name         :App_Request_Seed_L2 
* Called by    :Dcm  
* Preconditions:Dcm_MsgContextType* pMsgContext 
* Parameters   :N/A  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Request_Seed_L2(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint32 i;
    GetMagicSeed(MagicSeed);
    pMsgContext->resData[1]=pMsgContext->reqData[1];
    for(i=0;i<gDcmDspSecurityRow[1].DcmDspSecuritySeedSize;i++)
    {
        /* add user code here ,generate App Seed */
        gMsgContextType.resData[2+i]=MagicSeed[i];
    }
    pMsgContext->resDataLen=gDcmDspSecurityRow[1].DcmDspSecuritySeedSize+2; 
    DsdInternal_ProcessingDone(pMsgContext); 
}
/******************************************************************************
* Name         :App_Send_Key_L2 
* Called by    :Dcm  
* Preconditions:Dcm_MsgContextType* pMsgContext 
* Parameters   :N/A  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_Send_Key_L2(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
    uint8 i,temp=0;
    uint8 key[4];

    GetKey(DCM_SEC_LEV_L2,MagicSeed,key);
    for(i=0;i<gDcmDspSecurityRow[1].DcmDspSecurityKeySize;i++)
    {
       if(pMsgContext->reqData[2+i]!=key[i])
       {
            temp++;
            i= gDcmDspSecurityRow[1].DcmDspSecurityKeySize;
        } 
        else 
        {
          //
        }
    }

    if(temp==0)
    {
        DsdInternal_SecurityAccessKeyCompared(DCM_SEC_LEV_L2,KEY_IS_VALID);
        pMsgContext->resDataLen=2;
        DsdInternal_ProcessingDone(pMsgContext);
    }
    else
    {
        DsdInternal_SecurityAccessKeyCompared(DCM_SEC_LEV_L2,KEY_IS_NOT_VALID);
        DsdInternal_SetNegResponse(pMsgContext,DCM_E_INVALIDKEY);
    }
}

#endif
/* 28 */
/******************************************************************************
* Name         :EnableRxAndTx 
* Called by    :Dcm  
* Preconditions:Dcm_MsgContextType* pMsgContext 
* Parameters   :N/A  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
  FUNC(void,DCM_CODE) App_EnableRxAndTx(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{

   switch(pMsgContext->reqData[2])
	{
		case 0x01 :
			gUds_CanRxAppFlag = CAN_START ;
    		gUds_CanTxAppFlag = CAN_START ;
			break ;
		case 0x02 :
			#if(USE_AUTOSARNM_MODULE == STD_ON)
			CanNm_EnableCommunication(0);
			#endif
			#if(USE_OSEKNM_MODULE == STD_ON)
			CanNm_Talk(0);
			#endif
			break ;
		case 0x03 :
			gUds_CanRxAppFlag = CAN_START ;
			gUds_CanTxAppFlag = CAN_START ;
			#if(USE_AUTOSARNM_MODULE == STD_ON)
			CanNm_EnableCommunication(0);
			#endif
			#if(USE_OSEKNM_MODULE == STD_ON)
			CanNm_Talk(0);
			#endif

			break ;
		default:

			break ;
    }
    pMsgContext->resDataLen = 2;
    DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :EnableRxAndDisableTx 
* Called by    :Dcm  
* Preconditions:Dcm_MsgContextType* pMsgContext 
* Parameters   :N/A  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
  FUNC(void,DCM_CODE) App_EnableRxAndDisableTx(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{

	switch(pMsgContext->reqData[2])
	{
		case 0x01 :
			gUds_CanRxAppFlag = CAN_START  ;
			gUds_CanTxAppFlag = CAN_STOP ;
			break ;
		case 0x02 :
			#if(USE_AUTOSARNM_MODULE == STD_ON)
			CanNm_DisableCommunication(0);
			#endif
			#if(USE_OSEKNM_MODULE == STD_ON)
			CanNm_Silent(0);
			#endif
			break ;
		case 0x03 :
			gUds_CanRxAppFlag = CAN_START  ;
			gUds_CanTxAppFlag = CAN_STOP ;
			#if(USE_AUTOSARNM_MODULE == STD_ON)
			CanNm_DisableCommunication(0);
			#endif
			#if(USE_OSEKNM_MODULE == STD_ON)
			CanNm_Silent(0);
			#endif

			break ;
		default:
			break ;
	}
	pMsgContext->resDataLen = 2;
   DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :DisableRxAndEnableTx 
* Called by    :Dcm  
* Preconditions:Dcm_MsgContextType* pMsgContext 
* Parameters   :N/A  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
  FUNC(void,DCM_CODE) App_DisableRxAndEnableTx(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{

	switch(pMsgContext->reqData[2])

	{
		case 0x01 :
			gUds_CanRxAppFlag = CAN_STOP  ;
			gUds_CanTxAppFlag = CAN_START ;
			break ;
		case 0x02 :
			#if(USE_AUTOSARNM_MODULE == STD_ON)
			CanNm_DisableCommunication(0);
			#endif
			#if(USE_OSEKNM_MODULE == STD_ON)
			CanNm_Silent(0);
			#endif
			break ;
		case 0x03 :
			gUds_CanRxAppFlag = CAN_STOP  ;
			gUds_CanTxAppFlag = CAN_START ;
			#if(USE_AUTOSARNM_MODULE == STD_ON)
			CanNm_DisableCommunication(0);
			#endif
			#if(USE_OSEKNM_MODULE == STD_ON)
			CanNm_Silent(0);
			#endif

			break ;
		default:
			break ;
	}

	pMsgContext->resDataLen = 2;
   DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :DisableRxAndTx 
* Called by    :Dcm  
* Preconditions:Dcm_MsgContextType* pMsgContext 
* Parameters   :N/A  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
  FUNC(void,DCM_CODE) App_DisableRxAndTx(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{

	switch(pMsgContext->reqData[2])
	{
		case 0x01 :
			gUds_CanRxAppFlag = CAN_STOP ;
			gUds_CanTxAppFlag = CAN_STOP ;

			break ;
		case 0x02 :
			#if(USE_AUTOSARNM_MODULE == STD_ON)
			CanNm_DisableCommunication(0);
			#endif
			#if(USE_OSEKNM_MODULE == STD_ON)
			CanNm_Silent(0);
			#endif
			break ;
		case 0x03 :
			gUds_CanRxAppFlag = CAN_STOP ;
			gUds_CanTxAppFlag = CAN_STOP ;
			#if(USE_AUTOSARNM_MODULE == STD_ON)
			CanNm_DisableCommunication(0);
			#endif
			#if(USE_OSEKNM_MODULE == STD_ON)
			CanNm_Silent(0);
			#endif

			break ;
		default:
			break ;
	}
   pMsgContext->resDataLen = 2;
   DsdInternal_ProcessingDone(pMsgContext);
}
/* 85 */
/******************************************************************************
* Name         :App_DTCRecordOn
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_DTCRecordOn(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
	(void)pMsgContext;
	gDTCRecordDiagControl=CAN_ACTIVE;
	pMsgContext->resDataLen=2;
	DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_DTCRecordOff
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
FUNC(void,DCM_CODE) App_DTCRecordOff(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext)
{
	(void)pMsgContext;
	gDTCRecordDiagControl=CAN_INACTIVE;
	pMsgContext->resDataLen=2;
	DsdInternal_ProcessingDone(pMsgContext);
}
