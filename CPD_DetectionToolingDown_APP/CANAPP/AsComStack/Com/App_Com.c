/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: App_Com.c
************************************************************************************************
*   Project/Product @: COM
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
#include "Com_Types.h"
#include "CANApp.h"

#if(STD_ON == USE_COM_MODULE) 
void Com_TxIpduCallout(PduIdType PduId, uint8 *DataPtr){
	  (void)PduId;
	  (void)DataPtr;
	}
void Com_RxIpduCallout(PduIdType PduId, uint8 *DataPtr){
	  (void)PduId;
	  (void)DataPtr;
	}

void AppIpduTest_Request_Order_Conf(void){
}
void AppIpduTest_Request_Order_TxTOIndication(void){
}
void AppIpduHC_4067_Diag_Ind(void){
}
void AppIpduTest_Can_Lin_Switch_Others_State_Ind(void){
}
void AppIpduVND_Diag_1_Ind(void){
}
void AppIpduDiag_7708_VND_FuelSenser_2_Ind(void){
}
void AppRxIpduHC_4067_Diag_TimeOutInd(void){
}
void AppRxIpduTest_Can_Lin_Switch_Others_State_TimeOutInd(void){
}
void AppRxIpduVND_Diag_1_TimeOutInd(void){
}
void AppRxIpduDiag_7708_VND_FuelSenser_2_TimeOutInd(void){
}
#endif 
