/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
* 
***********************************File Info***************************************************
*   File Name       @: Com_LCfg.c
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

/* Includes */
/**********************************************************************************************/
#include "Com_Cfg.h"
#include "Com.h"

void  COM_SendSigCan_Lin_State_Test_Order(void const* SigValue)
{
TxIpduTest_Request_Order.IpduTest_Request_Order.Can_Lin_State_Test_Order=(*(uint8 *)SigValue);
}
void  COM_SendSigSwitch_And_Others_Test_Order(void const* SigValue)
{
TxIpduTest_Request_Order.IpduTest_Request_Order.Switch_And_Others_Test_Order=(*(uint8 *)SigValue);
}
void  COM_SendSigVND_ON_Order(void const* SigValue)
{
TxIpduTest_Request_Order.IpduTest_Request_Order.VND_ON_Order=(*(uint8 *)SigValue);
}
void  COM_SendSigVND_Test_Order(void const* SigValue)
{
TxIpduTest_Request_Order.IpduTest_Request_Order.VND_Test_Order=(*(uint8 *)SigValue);
}
void  COM_SendSigNVC_7708_ON_Order(void const* SigValue)
{
TxIpduTest_Request_Order.IpduTest_Request_Order.NVC_7708_ON_Order=(*(uint8 *)SigValue);
}
void  COM_SendSigNVC_7708_Test_Order(void const* SigValue)
{
TxIpduTest_Request_Order.IpduTest_Request_Order.NVC_7708_Test_Order=(*(uint8 *)SigValue);
}
void  COM_SendSigHC_4067_Test_Order(void const* SigValue)
{
TxIpduTest_Request_Order.IpduTest_Request_Order.HC_4067_Test_Order=(*(uint8 *)SigValue);
}
void  COM_SendSigFuelSenser_1_Test_Oreder(void const* SigValue)
{
TxIpduTest_Request_Order.IpduTest_Request_Order.FuelSenser_1_Test_Oreder=(*(uint8 *)SigValue);
}
void  COM_SendSigFuelSenser_2_Test_Oreder(void const* SigValue)
{
TxIpduTest_Request_Order.IpduTest_Request_Order.FuelSenser_2_Test_Oreder=(*(uint8 *)SigValue);
}
void  COM_SendSigPowerON_12V_Output_Oreder(void const* SigValue)
{
TxIpduTest_Request_Order.IpduTest_Request_Order.PowerON_12V_Output_Oreder=(*(uint8 *)SigValue);
}
/*************************************************************
* table for send Signal function
*************************************************************/
#if (COM_TXIPDUNUM>=1)
CONST(Com_SendSignalType, COM_CONFIG_CONST) Com_SendSignalFunTable[COM_TXSIGNUM]={
  COM_SendSigCan_Lin_State_Test_Order,
  COM_SendSigSwitch_And_Others_Test_Order,
  COM_SendSigVND_ON_Order,
  COM_SendSigVND_Test_Order,
  COM_SendSigNVC_7708_ON_Order,
  COM_SendSigNVC_7708_Test_Order,
  COM_SendSigHC_4067_Test_Order,
  COM_SendSigFuelSenser_1_Test_Oreder,
  COM_SendSigFuelSenser_2_Test_Oreder,
  COM_SendSigPowerON_12V_Output_Oreder
};
#endif
/**************************************************************
* for Com_ReceivedSignal
**************************************************************/
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y0(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y0;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y1(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y1;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y2(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y2;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y3(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y3;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y4(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y4;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y5(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y5;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y6(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y6;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y7(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y7;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y8(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y8;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y9(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y9;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y10(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y10;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y11(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y11;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y12(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y12;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y13(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y13;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y14(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y14;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y15(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_1HC_Y15;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y0(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y0;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y1(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y1;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y2(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y2;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y3(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y3;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y4(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y4;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y5(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y5;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y6(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y6;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y7(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y7;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y8(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y8;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y9(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y9;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y10(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y10;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y11(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y11;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y12(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y12;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y13(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y13;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y14(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y14;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y15(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_2HC_Y15;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y0(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_3HC_Y0;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y1(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_3HC_Y1;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y2(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_3HC_Y2;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y3(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_3HC_Y3;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y4(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_3HC_Y4;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y5(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_3HC_Y5;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y6(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_3HC_Y6;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y7(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_3HC_Y7;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y8(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_3HC_Y8;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y0(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y0;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y1(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y1;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y2(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y2;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y3(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y3;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y4(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y4;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y5(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y5;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y6(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y6;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y7(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y7;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y8(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y8;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y9(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y9;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y10(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y10;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y11(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_4HC_Y11;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y0(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y0;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y1(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y1;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y2(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y2;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y3(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y3;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y4(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y4;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y5(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y5;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y6(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y6;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y7(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y7;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y8(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y8;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y9(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y9;
}
void  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y10(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduHC_4067_Diag.IpduHC_4067_Diag.IoHwAb_Adc_Channel_5HC_Y10;
}
void  COM_ReceiveSigIoHwAb_Di_Channel_PTC10_C4_CTR(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_Di_Channel_PTC10_C4_CTR;
}
void  COM_ReceiveSigIoHwAb_Di_Channel_PTC27_F3_CTR(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_Di_Channel_PTC27_F3_CTR;
}
void  COM_ReceiveSigIoHwAb_Di_Channel_PTB1_F6_CTR(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_Di_Channel_PTB1_F6_CTR;
}
void  COM_ReceiveSigIoHwAb_Di_Channel_PTB0_F5_CTR(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_Di_Channel_PTB0_F5_CTR;
}
void  COM_ReceiveSigIoHwAb_Di_Channel_PTC28_G7_CTR(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_Di_Channel_PTC28_G7_CTR;
}
void  COM_ReceiveSigIoHwAb_Di_Channel_PTC9_G9_CTR(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_Di_Channel_PTC9_G9_CTR;
}
void  COM_ReceiveSigIoHwAbl_PTA8_BrakeSwitch_PinF7(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAbl_PTA8_BrakeSwitch_PinF7;
}
void  COM_ReceiveSigIoHwAb_Di_Channel_PTC8_F4_CTR(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_Di_Channel_PTC8_F4_CTR;
}
void  COM_ReceiveSigIoHwAb_Di_Channel_PTC29_G8_CTR(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_Di_Channel_PTC29_G8_CTR;
}
void  COM_ReceiveSigIoHwAb_PTA9_KEY_IN_PinB1(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_PTA9_KEY_IN_PinB1;
}
void  COM_ReceiveSigIoHwAb_PTA11_KEY_R_PinB2(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_PTA11_KEY_R_PinB2;
}
void  COM_ReceiveSigIoHwAbl_PTA12_KEY_ON_PinB4(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAbl_PTA12_KEY_ON_PinB4;
}
void  COM_ReceiveSigIoHwAb_PTE25_KEY_Add15_PinB5(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_PTE25_KEY_Add15_PinB5;
}
void  COM_ReceiveSigIoHwAb_PTE24_F8_CTR_PinF8(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_PTE24_F8_CTR_PinF8;
}
void  COM_ReceiveSigIoHwAb_PTE23_F9_CTR_PinF9(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAb_PTE23_F9_CTR_PinF9;
}
void  COM_ReceiveSigIoHwAbl_PTA13_HORN_CTR_PinF15(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.IoHwAbl_PTA13_HORN_CTR_PinF15;
}
void  COM_ReceiveSigCAN_Lin_Detect_State(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.CAN_Lin_Detect_State;
}
void  COM_ReceiveSigSwitch_Detect_Flg(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.Switch_Detect_Flg;
}
void  COM_ReceiveSigVND_Detect_Flg(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.VND_Detect_Flg;
}
void  COM_ReceiveSigHC4067_Detect_Flg(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.HC4067_Detect_Flg;
}
void  COM_ReceiveSigFuelSenser_1_Test_Flg(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.FuelSenser_1_Test_Flg;
}
void  COM_ReceiveSigFuelSenser_2_Test_flg(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.FuelSenser_2_Test_flg;
}
void  COM_ReceiveSigRL2_ADC_Channel_U12_D6D7(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL2_ADC_Channel_U12_D6D7;
}
void  COM_ReceiveSigRL2_ADC_Channel_U12_C6(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL2_ADC_Channel_U12_C6;
}
void  COM_ReceiveSigRL2_ADC_Channel_U13_NA(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL2_ADC_Channel_U13_NA;
}
void  COM_ReceiveSigRL2_ADC_Channel_U13_J9(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL2_ADC_Channel_U13_J9;
}
void  COM_ReceiveSigRL2_ADC_Channel_U14_A20(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL2_ADC_Channel_U14_A20;
}
void  COM_ReceiveSigRL2_ADC_Channel_U14_A18(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL2_ADC_Channel_U14_A18;
}
void  COM_ReceiveSigRL2_ADC_Channel_U15_C9(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL2_ADC_Channel_U15_C9;
}
void  COM_ReceiveSigRL2_ADC_Channel_U15_C8(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL2_ADC_Channel_U15_C8;
}
void  COM_ReceiveSigRL3_ADC_Channel_U16_D12(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL3_ADC_Channel_U16_D12;
}
void  COM_ReceiveSigRL2_ADC_Channel_U16_D2(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL2_ADC_Channel_U16_D2;
}
void  COM_ReceiveSigRL3_ADC_Channel_U17_B8(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL3_ADC_Channel_U17_B8;
}
void  COM_ReceiveSigRL3_ADC_Channel_U17_B7(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL3_ADC_Channel_U17_B7;
}
void  COM_ReceiveSigRL3_ADC_Channel_U18_D8(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL3_ADC_Channel_U18_D8;
}
void  COM_ReceiveSigRL3_ADC_Channel_U18_C10(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL3_ADC_Channel_U18_C10;
}
void  COM_ReceiveSigRL4_ADC_Channel_U19_C17(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL4_ADC_Channel_U19_C17;
}
void  COM_ReceiveSigRL4_ADC_Channel_U19_C15(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL4_ADC_Channel_U19_C15;
}
void  COM_ReceiveSigRL4_ADC_Channel_U20_C7(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL4_ADC_Channel_U20_C7;
}
void  COM_ReceiveSigRL4_ADC_Channel_U20_B9(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL4_ADC_Channel_U20_B9;
}
void  COM_ReceiveSigRL5_ADC_Channel_U21_A19(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL5_ADC_Channel_U21_A19;
}
void  COM_ReceiveSigRL4_ADC_Channel_U21_A14(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL4_ADC_Channel_U21_A14;
}
void  COM_ReceiveSigRL5_ADC_Channel_U22_B15(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL5_ADC_Channel_U22_B15;
}
void  COM_ReceiveSigRL5_ADC_Channel_U22_B14(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL5_ADC_Channel_U22_B14;
}
void  COM_ReceiveSigRL5_ADC_Channel_U23_J2(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL5_ADC_Channel_U23_J2;
}
void  COM_ReceiveSigRL5_ADC_Channel_U23_J3(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL5_ADC_Channel_U23_J3;
}
void  COM_ReceiveSigRL6_ADC_Channel_U24_J1(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL6_ADC_Channel_U24_J1;
}
void  COM_ReceiveSigRL6_ADC_Channel_U24_J10(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL6_ADC_Channel_U24_J10;
}
void  COM_ReceiveSigRL6_ADC_Channel_U25_J18(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL6_ADC_Channel_U25_J18;
}
void  COM_ReceiveSigRL6_ADC_Channel_U25_J13(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL6_ADC_Channel_U25_J13;
}
void  COM_ReceiveSigRL7_ADC_Channel_U26_J6(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL7_ADC_Channel_U26_J6;
}
void  COM_ReceiveSigRL6_ADC_Channel_U26_J7(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL6_ADC_Channel_U26_J7;
}
void  COM_ReceiveSigRL7_ADC_Channel_U27_B6(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL7_ADC_Channel_U27_B6;
}
void  COM_ReceiveSigRL7_ADC_Channel_U27_B16(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduVND_Diag_1.IpduVND_Diag_1.RL7_ADC_Channel_U27_B16;
}
void  COM_ReceiveSigRL7_ADC_Channel_U28_J8(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.RL7_ADC_Channel_U28_J8;
}
void  COM_ReceiveSigRL7_ADC_Channel_U28_J11(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.RL7_ADC_Channel_U28_J11;
}
void  COM_ReceiveSigRL8_ADC_Channel_U29_J4(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.RL8_ADC_Channel_U29_J4;
}
void  COM_ReceiveSigRL8_ADC_Channel_U29_J5(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.RL8_ADC_Channel_U29_J5;
}
void  COM_ReceiveSigIoHwAb_Channel_7708_U10_A6(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.IoHwAb_Channel_7708_U10_A6;
}
void  COM_ReceiveSigIoHwAb_Channel_7708_U10_A12(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.IoHwAb_Channel_7708_U10_A12;
}
void  COM_ReceiveSigIoHwAb_Channel_7708_U10_A9(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.IoHwAb_Channel_7708_U10_A9;
}
void  COM_ReceiveSigIoHwAb_Channel_7708_U11_C16(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.IoHwAb_Channel_7708_U11_C16;
}
void  COM_ReceiveSigIoHwAb_Channel_7708_U11_A17(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.IoHwAb_Channel_7708_U11_A17;
}
void  COM_ReceiveSigIoHwAb_Channel_7708_U11_G6(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.IoHwAb_Channel_7708_U11_G6;
}
void  COM_ReceiveSigIoHwAb_Channel_7708_U11_A11(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.IoHwAb_Channel_7708_U11_A11;
}
void  COM_ReceiveSigIoHwAb_Channel_7708_U11_C5(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.IoHwAb_Channel_7708_U11_C5;
}
void  COM_ReceiveSigIoHwAb_Channel_7708_U11_C18(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.IoHwAb_Channel_7708_U11_C18;
}
void  COM_ReceiveSigPTE22_21_20_PTA14_FuelSenser_F20(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.PTE22_21_20_PTA14_FuelSenser_F20;
}
void  COM_ReceiveSigPTE22_PTA14_FuelSenser_F22(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.PTE22_PTA14_FuelSenser_F22;
}
void  COM_ReceiveSigAiIs12vOut_G5(void* SigValue)
{
(*(uint8 *)SigValue) = RxIpduDiag_7708_VND_FuelSenser_2.IpduDiag_7708_VND_FuelSenser_2.AiIs12vOut_G5;
}
/*************************************************************
* table for Receive Signal function
*************************************************************/
#if (COM_RXIPDUNUM>=1)
CONST(Com_ReceiveSignalType, COM_CONFIG_CONST) Com_ReceiveSignalFunTable[COM_RXSIGNUM]={
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y0,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y1,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y2,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y3,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y4,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y5,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y6,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y7,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y8,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y9,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y10,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y11,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y12,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y13,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y14,
  COM_ReceiveSigIoHwAb_Adc_Channel_1HC_Y15,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y0,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y1,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y2,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y3,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y4,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y5,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y6,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y7,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y8,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y9,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y10,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y11,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y12,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y13,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y14,
  COM_ReceiveSigIoHwAb_Adc_Channel_2HC_Y15,
  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y0,
  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y1,
  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y2,
  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y3,
  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y4,
  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y5,
  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y6,
  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y7,
  COM_ReceiveSigIoHwAb_Adc_Channel_3HC_Y8,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y0,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y1,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y2,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y3,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y4,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y5,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y6,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y7,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y8,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y9,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y10,
  COM_ReceiveSigIoHwAb_Adc_Channel_4HC_Y11,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y0,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y1,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y2,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y3,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y4,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y5,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y6,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y7,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y8,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y9,
  COM_ReceiveSigIoHwAb_Adc_Channel_5HC_Y10,
  COM_ReceiveSigIoHwAb_Di_Channel_PTC10_C4_CTR,
  COM_ReceiveSigIoHwAb_Di_Channel_PTC27_F3_CTR,
  COM_ReceiveSigIoHwAb_Di_Channel_PTB1_F6_CTR,
  COM_ReceiveSigIoHwAb_Di_Channel_PTB0_F5_CTR,
  COM_ReceiveSigIoHwAb_Di_Channel_PTC28_G7_CTR,
  COM_ReceiveSigIoHwAb_Di_Channel_PTC9_G9_CTR,
  COM_ReceiveSigIoHwAbl_PTA8_BrakeSwitch_PinF7,
  COM_ReceiveSigIoHwAb_Di_Channel_PTC8_F4_CTR,
  COM_ReceiveSigIoHwAb_Di_Channel_PTC29_G8_CTR,
  COM_ReceiveSigIoHwAb_PTA9_KEY_IN_PinB1,
  COM_ReceiveSigIoHwAb_PTA11_KEY_R_PinB2,
  COM_ReceiveSigIoHwAbl_PTA12_KEY_ON_PinB4,
  COM_ReceiveSigIoHwAb_PTE25_KEY_Add15_PinB5,
  COM_ReceiveSigIoHwAb_PTE24_F8_CTR_PinF8,
  COM_ReceiveSigIoHwAb_PTE23_F9_CTR_PinF9,
  COM_ReceiveSigIoHwAbl_PTA13_HORN_CTR_PinF15,
  COM_ReceiveSigCAN_Lin_Detect_State,
  COM_ReceiveSigSwitch_Detect_Flg,
  COM_ReceiveSigVND_Detect_Flg,
  COM_ReceiveSigHC4067_Detect_Flg,
  COM_ReceiveSigFuelSenser_1_Test_Flg,
  COM_ReceiveSigFuelSenser_2_Test_flg,
  COM_ReceiveSigRL2_ADC_Channel_U12_D6D7,
  COM_ReceiveSigRL2_ADC_Channel_U12_C6,
  COM_ReceiveSigRL2_ADC_Channel_U13_NA,
  COM_ReceiveSigRL2_ADC_Channel_U13_J9,
  COM_ReceiveSigRL2_ADC_Channel_U14_A20,
  COM_ReceiveSigRL2_ADC_Channel_U14_A18,
  COM_ReceiveSigRL2_ADC_Channel_U15_C9,
  COM_ReceiveSigRL2_ADC_Channel_U15_C8,
  COM_ReceiveSigRL3_ADC_Channel_U16_D12,
  COM_ReceiveSigRL2_ADC_Channel_U16_D2,
  COM_ReceiveSigRL3_ADC_Channel_U17_B8,
  COM_ReceiveSigRL3_ADC_Channel_U17_B7,
  COM_ReceiveSigRL3_ADC_Channel_U18_D8,
  COM_ReceiveSigRL3_ADC_Channel_U18_C10,
  COM_ReceiveSigRL4_ADC_Channel_U19_C17,
  COM_ReceiveSigRL4_ADC_Channel_U19_C15,
  COM_ReceiveSigRL4_ADC_Channel_U20_C7,
  COM_ReceiveSigRL4_ADC_Channel_U20_B9,
  COM_ReceiveSigRL5_ADC_Channel_U21_A19,
  COM_ReceiveSigRL4_ADC_Channel_U21_A14,
  COM_ReceiveSigRL5_ADC_Channel_U22_B15,
  COM_ReceiveSigRL5_ADC_Channel_U22_B14,
  COM_ReceiveSigRL5_ADC_Channel_U23_J2,
  COM_ReceiveSigRL5_ADC_Channel_U23_J3,
  COM_ReceiveSigRL6_ADC_Channel_U24_J1,
  COM_ReceiveSigRL6_ADC_Channel_U24_J10,
  COM_ReceiveSigRL6_ADC_Channel_U25_J18,
  COM_ReceiveSigRL6_ADC_Channel_U25_J13,
  COM_ReceiveSigRL7_ADC_Channel_U26_J6,
  COM_ReceiveSigRL6_ADC_Channel_U26_J7,
  COM_ReceiveSigRL7_ADC_Channel_U27_B6,
  COM_ReceiveSigRL7_ADC_Channel_U27_B16,
  COM_ReceiveSigRL7_ADC_Channel_U28_J8,
  COM_ReceiveSigRL7_ADC_Channel_U28_J11,
  COM_ReceiveSigRL8_ADC_Channel_U29_J4,
  COM_ReceiveSigRL8_ADC_Channel_U29_J5,
  COM_ReceiveSigIoHwAb_Channel_7708_U10_A6,
  COM_ReceiveSigIoHwAb_Channel_7708_U10_A12,
  COM_ReceiveSigIoHwAb_Channel_7708_U10_A9,
  COM_ReceiveSigIoHwAb_Channel_7708_U11_C16,
  COM_ReceiveSigIoHwAb_Channel_7708_U11_A17,
  COM_ReceiveSigIoHwAb_Channel_7708_U11_G6,
  COM_ReceiveSigIoHwAb_Channel_7708_U11_A11,
  COM_ReceiveSigIoHwAb_Channel_7708_U11_C5,
  COM_ReceiveSigIoHwAb_Channel_7708_U11_C18,
  COM_ReceiveSigPTE22_21_20_PTA14_FuelSenser_F20,
  COM_ReceiveSigPTE22_PTA14_FuelSenser_F22,
  COM_ReceiveSigAiIs12vOut_G5
};
#endif
