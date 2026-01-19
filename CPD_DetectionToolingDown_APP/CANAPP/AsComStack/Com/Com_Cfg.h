/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: Com_Cfg.h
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

#ifndef _COM_CFG_H_
#define _COM_CFG_H_
/* Includes */
#include "Com_Types.h"
/*adding underlying layer's head files here if necessary*/ 
#include "CanIf.h"
/**************************************************************************************/
/*Macro define    */
/**************************************************************************************/




#define COM_ENABLE_ACTIVEPORPERTY 
#define COM_CALLBACK_POLLING
#define COM_ENABLE_AUTOSAR_SIGNALACCESSAPI
#define COM_ENABLE_TXCONFIRMATIONFUN
#define COM_ENABLE_TXCONFIRMATIONFLAG
#define COM_ENABLE_TXTOINDFUN
#define COM_ENABLE_TXTOINDFLAG
#define COM_ENABLE_RXINDICATIONFUN
#define COM_ENABLE_RXINDICATIONFLAG
#define COM_ENABLE_RXTOINDFUN
#define COM_ENABLE_RXTOINDFLAG
#define COM_TXMAIN_FUNCTION_PERIOD                      10u 
#define COM_RXMAIN_FUNCTION_PERIOD                      10u 
#define COM_SIGNALROUTINEMAIN_FUNCTION_PERIOD           10u 
#define TOTAL_TXPDUID        1
#define TOTAL_RXPDUID        4
/********************************************************************************/
/* number of Tx object */
/********************************************************************************/
#define COM_TXIPDUNUM	  1u
#define COM_TXIPDUSTARTEDFLAGNUM  (COM_UINT16)((COM_UINT16)((COM_TXIPDUNUM-1)/8) + (COM_UINT16)1)
/********************************************************************************/
/* Handles of send messages */
/********************************************************************************/
#define COM_TXIPDUTEST_REQUEST_ORDER          0u
/********************************************************************************/
/* number of Tx object Signal  */
/********************************************************************************/
#define COM_TXSIGNUM	 10u
/********************************************************************************/
/* Handles of send signals */
/********************************************************************************/
#define  COM_TXSIGCAN_LIN_STATE_TEST_ORDER  0u
#define  COM_TXSIGSWITCH_AND_OTHERS_TEST_ORDER  1u
#define  COM_TXSIGVND_ON_ORDER  2u
#define  COM_TXSIGVND_TEST_ORDER  3u
#define  COM_TXSIGNVC_7708_ON_ORDER  4u
#define  COM_TXSIGNVC_7708_TEST_ORDER  5u
#define  COM_TXSIGHC_4067_TEST_ORDER  6u
#define  COM_TXSIGFUELSENSER_1_TEST_OREDER  7u
#define  COM_TXSIGFUELSENSER_2_TEST_OREDER  8u
#define  COM_TXSIGPOWERON_12V_OUTPUT_OREDER  9u


/********************************************************************************/
/* Send Signal structures*/ 
/********************************************************************************/                         
typedef struct {
  COM_UINT8 Can_Lin_State_Test_Order :   2;
  COM_UINT8 Switch_And_Others_Test_Order :   2;
  COM_UINT8 VND_ON_Order :   2;
  COM_UINT8 VND_Test_Order :   2;
  COM_UINT8 NVC_7708_ON_Order :   2;
  COM_UINT8 NVC_7708_Test_Order :   2;
  COM_UINT8 HC_4067_Test_Order :   2;
  COM_UINT8 Unused0 : 2;
  COM_UINT8 FuelSenser_1_Test_Oreder :   2;
  COM_UINT8 FuelSenser_2_Test_Oreder :   2;
  COM_UINT8 PowerON_12V_Output_Oreder :   2;
  COM_UINT8 Unused1 : 2;
  COM_UINT8 Unused2 : 8;
  COM_UINT8 Unused3 : 8;
  COM_UINT8 Unused4 : 8;
  COM_UINT8 Unused5 : 8;
  COM_UINT8 Unused6 : 8;
}IpduTest_Request_Order_Type;





/********************************************************************************/   
/* Send Message unions */
/********************************************************************************/   
typedef union {
IpduTest_Request_Order_Type IpduTest_Request_Order;
  COM_UINT8 _c[8];
}IpduTest_Request_Order_bufType;
/********************************************************************************/   
/* Databuffer for sended objects */ 
/********************************************************************************/   
extern IpduTest_Request_Order_bufType         TxIpduTest_Request_Order;                         


/*************************************************************/
/* Databuffer for Sended Message default Value               */  
/*************************************************************/  
extern COM_CONST IpduTest_Request_Order_bufType         TxIpduTest_Request_OrderDefualtValue;  


#if (COM_TXIPDUNUM>=1)
/**************************************************************************************/
/*-----------used for application:message tx timeout indication flag----------------*/
/**************************************************************************************/
#ifdef COM_ENABLE_TXTOINDFLAG
extern COM_UINT8 Com_TxIpduTimeOutFlag[COM_TXIPDUNUM];
#define COM_TXIPDUTEST_REQUEST_ORDER_TO_FLAG       Com_TxIpduTimeOutFlag[0]
#endif
/**************************************************************************************/
/*-----------used for application:message tx timeout indication Function----------------*/
/**************************************************************************************/
#ifdef COM_ENABLE_TXTOINDFUN
extern void AppIpduTest_Request_Order_TxTOIndication(void);
#endif

/**************************************************************************************/
/*-------------------tx confirmation flag definition------------------*/
/**************************************************************************************/
#ifdef COM_ENABLE_TXCONFIRMATIONFLAG
extern COM_UINT8 Com_TxIdpuConfFlag[COM_TXIPDUNUM];
#define COM_TXIPDUTEST_REQUEST_ORDER_CONF_FLAG    Com_TxIdpuConfFlag[0];
#endif

/**************************************************************************************/
/*-------------------tx confirmation function definition------------------*/
/**************************************************************************************/
#ifdef COM_ENABLE_TXCONFIRMATIONFUN
extern void AppIpduTest_Request_Order_Conf(void);
#endif


#endif /*#if (COM_TXIPDUNUM>=1)*/

/********************************************************************************/
/* number of Rx object Ipdu */
/********************************************************************************/
#define COM_RXIPDUNUM 4u
#define COM_RXIPDUSTARTEDFLAGNUM  (COM_UINT16)((COM_UINT16)1 + (COM_UINT16)((COM_RXIPDUNUM-1)/8))

/********************************************************************************/
/* Handles of receive messages */
/********************************************************************************/
#define COM_RXIPDUHC_4067_DIAG                    0u
#define COM_RXIPDUTEST_CAN_LIN_SWITCH_OTHERS_STATE                    1u
#define COM_RXIPDUVND_DIAG_1                    2u
#define COM_RXIPDUDIAG_7708_VND_FUELSENSER_2                    3u
/********************************************************************************/
/*the buffer size of Message received */
/********************************************************************************/
#define COM_RXIPDUHC_4067_DIAG_BUFFER_SIZE                	8u
#define COM_RXIPDUTEST_CAN_LIN_SWITCH_OTHERS_STATE_BUFFER_SIZE                	8u
#define COM_RXIPDUVND_DIAG_1_BUFFER_SIZE                	8u
#define COM_RXIPDUDIAG_7708_VND_FUELSENSER_2_BUFFER_SIZE                	8u
/********************************************************************************/
/* number of Rx object Signal */
/********************************************************************************/
#define COM_RXSIGNUM	 134u
/********************************************************************************/
/* Handles of receive signals */
/********************************************************************************/
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y0  0u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y1  1u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y2  2u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y3  3u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y4  4u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y5  5u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y6  6u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y7  7u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y8  8u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y9  9u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y10  10u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y11  11u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y12  12u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y13  13u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y14  14u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_1HC_Y15  15u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y0  16u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y1  17u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y2  18u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y3  19u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y4  20u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y5  21u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y6  22u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y7  23u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y8  24u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y9  25u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y10  26u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y11  27u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y12  28u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y13  29u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y14  30u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_2HC_Y15  31u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_3HC_Y0  32u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_3HC_Y1  33u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_3HC_Y2  34u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_3HC_Y3  35u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_3HC_Y4  36u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_3HC_Y5  37u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_3HC_Y6  38u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_3HC_Y7  39u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_3HC_Y8  40u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y0  41u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y1  42u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y2  43u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y3  44u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y4  45u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y5  46u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y6  47u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y7  48u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y8  49u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y9  50u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y10  51u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_4HC_Y11  52u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y0  53u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y1  54u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y2  55u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y3  56u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y4  57u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y5  58u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y6  59u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y7  60u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y8  61u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y9  62u
#define  COM_RXSIGIOHWAB_ADC_CHANNEL_5HC_Y10  63u
#define  COM_RXSIGIOHWAB_DI_CHANNEL_PTC10_C4_CTR  64u
#define  COM_RXSIGIOHWAB_DI_CHANNEL_PTC27_F3_CTR  65u
#define  COM_RXSIGIOHWAB_DI_CHANNEL_PTB1_F6_CTR  66u
#define  COM_RXSIGIOHWAB_DI_CHANNEL_PTB0_F5_CTR  67u
#define  COM_RXSIGIOHWAB_DI_CHANNEL_PTC28_G7_CTR  68u
#define  COM_RXSIGIOHWAB_DI_CHANNEL_PTC9_G9_CTR  69u
#define  COM_RXSIGIOHWABL_PTA8_BRAKESWITCH_PINF7  70u
#define  COM_RXSIGIOHWAB_DI_CHANNEL_PTC8_F4_CTR  71u
#define  COM_RXSIGIOHWAB_DI_CHANNEL_PTC29_G8_CTR  72u
#define  COM_RXSIGIOHWAB_PTA9_KEY_IN_PINB1  73u
#define  COM_RXSIGIOHWAB_PTA11_KEY_R_PINB2  74u
#define  COM_RXSIGIOHWABL_PTA12_KEY_ON_PINB4  75u
#define  COM_RXSIGIOHWAB_PTE25_KEY_ADD15_PINB5  76u
#define  COM_RXSIGIOHWAB_PTE24_F8_CTR_PINF8  77u
#define  COM_RXSIGIOHWAB_PTE23_F9_CTR_PINF9  78u
#define  COM_RXSIGIOHWABL_PTA13_HORN_CTR_PINF15  79u
#define  COM_RXSIGCAN_LIN_DETECT_STATE  80u
#define  COM_RXSIGSWITCH_DETECT_FLG  81u
#define  COM_RXSIGVND_DETECT_FLG  82u
#define  COM_RXSIGHC4067_DETECT_FLG  83u
#define  COM_RXSIGFUELSENSER_1_TEST_FLG  84u
#define  COM_RXSIGFUELSENSER_2_TEST_FLG  85u
#define  COM_RXSIGRL2_ADC_CHANNEL_U12_D6D7  86u
#define  COM_RXSIGRL2_ADC_CHANNEL_U12_C6  87u
#define  COM_RXSIGRL2_ADC_CHANNEL_U13_NA  88u
#define  COM_RXSIGRL2_ADC_CHANNEL_U13_J9  89u
#define  COM_RXSIGRL2_ADC_CHANNEL_U14_A20  90u
#define  COM_RXSIGRL2_ADC_CHANNEL_U14_A18  91u
#define  COM_RXSIGRL2_ADC_CHANNEL_U15_C9  92u
#define  COM_RXSIGRL2_ADC_CHANNEL_U15_C8  93u
#define  COM_RXSIGRL3_ADC_CHANNEL_U16_D12  94u
#define  COM_RXSIGRL2_ADC_CHANNEL_U16_D2  95u
#define  COM_RXSIGRL3_ADC_CHANNEL_U17_B8  96u
#define  COM_RXSIGRL3_ADC_CHANNEL_U17_B7  97u
#define  COM_RXSIGRL3_ADC_CHANNEL_U18_D8  98u
#define  COM_RXSIGRL3_ADC_CHANNEL_U18_C10  99u
#define  COM_RXSIGRL4_ADC_CHANNEL_U19_C17  100u
#define  COM_RXSIGRL4_ADC_CHANNEL_U19_C15  101u
#define  COM_RXSIGRL4_ADC_CHANNEL_U20_C7  102u
#define  COM_RXSIGRL4_ADC_CHANNEL_U20_B9  103u
#define  COM_RXSIGRL5_ADC_CHANNEL_U21_A19  104u
#define  COM_RXSIGRL4_ADC_CHANNEL_U21_A14  105u
#define  COM_RXSIGRL5_ADC_CHANNEL_U22_B15  106u
#define  COM_RXSIGRL5_ADC_CHANNEL_U22_B14  107u
#define  COM_RXSIGRL5_ADC_CHANNEL_U23_J2  108u
#define  COM_RXSIGRL5_ADC_CHANNEL_U23_J3  109u
#define  COM_RXSIGRL6_ADC_CHANNEL_U24_J1  110u
#define  COM_RXSIGRL6_ADC_CHANNEL_U24_J10  111u
#define  COM_RXSIGRL6_ADC_CHANNEL_U25_J18  112u
#define  COM_RXSIGRL6_ADC_CHANNEL_U25_J13  113u
#define  COM_RXSIGRL7_ADC_CHANNEL_U26_J6  114u
#define  COM_RXSIGRL6_ADC_CHANNEL_U26_J7  115u
#define  COM_RXSIGRL7_ADC_CHANNEL_U27_B6  116u
#define  COM_RXSIGRL7_ADC_CHANNEL_U27_B16  117u
#define  COM_RXSIGRL7_ADC_CHANNEL_U28_J8  118u
#define  COM_RXSIGRL7_ADC_CHANNEL_U28_J11  119u
#define  COM_RXSIGRL8_ADC_CHANNEL_U29_J4  120u
#define  COM_RXSIGRL8_ADC_CHANNEL_U29_J5  121u
#define  COM_RXSIGIOHWAB_CHANNEL_7708_U10_A6  122u
#define  COM_RXSIGIOHWAB_CHANNEL_7708_U10_A12  123u
#define  COM_RXSIGIOHWAB_CHANNEL_7708_U10_A9  124u
#define  COM_RXSIGIOHWAB_CHANNEL_7708_U11_C16  125u
#define  COM_RXSIGIOHWAB_CHANNEL_7708_U11_A17  126u
#define  COM_RXSIGIOHWAB_CHANNEL_7708_U11_G6  127u
#define  COM_RXSIGIOHWAB_CHANNEL_7708_U11_A11  128u
#define  COM_RXSIGIOHWAB_CHANNEL_7708_U11_C5  129u
#define  COM_RXSIGIOHWAB_CHANNEL_7708_U11_C18  130u
#define  COM_RXSIGPTE22_21_20_PTA14_FUELSENSER_F20  131u
#define  COM_RXSIGPTE22_PTA14_FUELSENSER_F22  132u
#define  COM_RXSIGAIIS12VOUT_G5  133u


/********************************************************************************/
/* Receive Signal structures*/ 
/********************************************************************************/                         
typedef struct {
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y0 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y1 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y2 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y3 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y4 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y5 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y6 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y7 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y8 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y9 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y10 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y11 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y12 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y13 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y14 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_1HC_Y15 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y0 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y1 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y2 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y3 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y4 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y5 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y6 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y7 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y8 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y9 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y10 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y11 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y12 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y13 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y14 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_2HC_Y15 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_3HC_Y0 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_3HC_Y1 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_3HC_Y2 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_3HC_Y3 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_3HC_Y4 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_3HC_Y5 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_3HC_Y6 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_3HC_Y7 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_3HC_Y8 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y0 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y1 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y2 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y3 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y4 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y5 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y6 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y7 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y8 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y9 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y10 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_4HC_Y11 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y0 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y1 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y2 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y3 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y4 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y5 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y6 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y7 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y8 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y9 :   1;
  COM_UINT8 IoHwAb_Adc_Channel_5HC_Y10 :   1;
}IpduHC_4067_Diag_Type;

typedef struct {
  COM_UINT8 IoHwAb_Di_Channel_PTC10_C4_CTR :   1;
  COM_UINT8 IoHwAb_Di_Channel_PTC27_F3_CTR :   1;
  COM_UINT8 IoHwAb_Di_Channel_PTB1_F6_CTR :   1;
  COM_UINT8 IoHwAb_Di_Channel_PTB0_F5_CTR :   1;
  COM_UINT8 IoHwAb_Di_Channel_PTC28_G7_CTR :   1;
  COM_UINT8 IoHwAb_Di_Channel_PTC9_G9_CTR :   1;
  COM_UINT8 IoHwAbl_PTA8_BrakeSwitch_PinF7 :   1;
  COM_UINT8 IoHwAb_Di_Channel_PTC8_F4_CTR :   1;
  COM_UINT8 IoHwAb_Di_Channel_PTC29_G8_CTR :   1;
  COM_UINT8 IoHwAb_PTA9_KEY_IN_PinB1 :   1;
  COM_UINT8 IoHwAb_PTA11_KEY_R_PinB2 :   1;
  COM_UINT8 IoHwAbl_PTA12_KEY_ON_PinB4 :   1;
  COM_UINT8 IoHwAb_PTE25_KEY_Add15_PinB5 :   1;
  COM_UINT8 IoHwAb_PTE24_F8_CTR_PinF8 :   1;
  COM_UINT8 IoHwAb_PTE23_F9_CTR_PinF9 :   1;
  COM_UINT8 IoHwAbl_PTA13_HORN_CTR_PinF15 :   1;
  COM_UINT8 CAN_Lin_Detect_State :   2;
  COM_UINT8 Switch_Detect_Flg :   2;
  COM_UINT8 VND_Detect_Flg :   2;
  COM_UINT8 HC4067_Detect_Flg :   2;
  COM_UINT8 FuelSenser_1_Test_Flg :   2;
  COM_UINT8 FuelSenser_2_Test_flg :   2;
  COM_UINT8 Unused0 : 4;
  COM_UINT8 Unused1 : 8;
  COM_UINT8 Unused2 : 8;
  COM_UINT8 Unused3 : 8;
  COM_UINT8 Unused4 : 8;
}IpduTest_Can_Lin_Switch_Others_State_Type;

typedef struct {
  COM_UINT8 RL2_ADC_Channel_U12_D6D7 :   2;
  COM_UINT8 RL2_ADC_Channel_U12_C6 :   2;
  COM_UINT8 RL2_ADC_Channel_U13_NA :   2;
  COM_UINT8 RL2_ADC_Channel_U13_J9 :   2;
  COM_UINT8 RL2_ADC_Channel_U14_A20 :   2;
  COM_UINT8 RL2_ADC_Channel_U14_A18 :   2;
  COM_UINT8 RL2_ADC_Channel_U15_C9 :   2;
  COM_UINT8 RL2_ADC_Channel_U15_C8 :   2;
  COM_UINT8 RL3_ADC_Channel_U16_D12 :   2;
  COM_UINT8 RL2_ADC_Channel_U16_D2 :   2;
  COM_UINT8 RL3_ADC_Channel_U17_B8 :   2;
  COM_UINT8 RL3_ADC_Channel_U17_B7 :   2;
  COM_UINT8 RL3_ADC_Channel_U18_D8 :   2;
  COM_UINT8 RL3_ADC_Channel_U18_C10 :   2;
  COM_UINT8 RL4_ADC_Channel_U19_C17 :   2;
  COM_UINT8 RL4_ADC_Channel_U19_C15 :   2;
  COM_UINT8 RL4_ADC_Channel_U20_C7 :   2;
  COM_UINT8 RL4_ADC_Channel_U20_B9 :   2;
  COM_UINT8 RL5_ADC_Channel_U21_A19 :   2;
  COM_UINT8 RL4_ADC_Channel_U21_A14 :   2;
  COM_UINT8 RL5_ADC_Channel_U22_B15 :   2;
  COM_UINT8 RL5_ADC_Channel_U22_B14 :   2;
  COM_UINT8 RL5_ADC_Channel_U23_J2 :   2;
  COM_UINT8 RL5_ADC_Channel_U23_J3 :   2;
  COM_UINT8 RL6_ADC_Channel_U24_J1 :   2;
  COM_UINT8 RL6_ADC_Channel_U24_J10 :   2;
  COM_UINT8 RL6_ADC_Channel_U25_J18 :   2;
  COM_UINT8 RL6_ADC_Channel_U25_J13 :   2;
  COM_UINT8 RL7_ADC_Channel_U26_J6 :   2;
  COM_UINT8 RL6_ADC_Channel_U26_J7 :   2;
  COM_UINT8 RL7_ADC_Channel_U27_B6 :   2;
  COM_UINT8 RL7_ADC_Channel_U27_B16 :   2;
}IpduVND_Diag_1_Type;

typedef struct {
  COM_UINT8 RL7_ADC_Channel_U28_J8 :   2;
  COM_UINT8 RL7_ADC_Channel_U28_J11 :   2;
  COM_UINT8 RL8_ADC_Channel_U29_J4 :   2;
  COM_UINT8 RL8_ADC_Channel_U29_J5 :   2;
  COM_UINT8 Unused0 : 2;
  COM_UINT8 IoHwAb_Channel_7708_U10_A6 :   2;
  COM_UINT8 Unused1 : 2;
  COM_UINT8 IoHwAb_Channel_7708_U10_A12 :   2;
  COM_UINT8 Unused2 : 2;
  COM_UINT8 IoHwAb_Channel_7708_U10_A9 :   2;
  COM_UINT8 Unused3 : 4;
  COM_UINT8 Unused4 : 8;
  COM_UINT8 Unused5 : 2;
  COM_UINT8 IoHwAb_Channel_7708_U11_C16 :   2;
  COM_UINT8 Unused6 : 2;
  COM_UINT8 IoHwAb_Channel_7708_U11_A17 :   2;
  COM_UINT8 Unused7 : 2;
  COM_UINT8 IoHwAb_Channel_7708_U11_G6 :   2;
  COM_UINT8 Unused8 : 2;
  COM_UINT8 IoHwAb_Channel_7708_U11_A11 :   2;
  COM_UINT8 Unused9 : 2;
  COM_UINT8 IoHwAb_Channel_7708_U11_C5 :   2;
  COM_UINT8 Unused10 : 2;
  COM_UINT8 IoHwAb_Channel_7708_U11_C18 :   2;
  COM_UINT8 PTE22_21_20_PTA14_FuelSenser_F20 :   2;
  COM_UINT8 PTE22_PTA14_FuelSenser_F22 :   2;
  COM_UINT8 AiIs12vOut_G5 :   1;
  COM_UINT8 Unused11 : 3;
}IpduDiag_7708_VND_FuelSenser_2_Type;





/********************************************************************************/   
/* Receive Message unions */
/********************************************************************************/   
typedef union {
IpduHC_4067_Diag_Type IpduHC_4067_Diag;
  COM_UINT8 _c[8];
}IpduHC_4067_Diag_bufType;
typedef union {
IpduTest_Can_Lin_Switch_Others_State_Type IpduTest_Can_Lin_Switch_Others_State;
  COM_UINT8 _c[8];
}IpduTest_Can_Lin_Switch_Others_State_bufType;
typedef union {
IpduVND_Diag_1_Type IpduVND_Diag_1;
  COM_UINT8 _c[8];
}IpduVND_Diag_1_bufType;
typedef union {
IpduDiag_7708_VND_FuelSenser_2_Type IpduDiag_7708_VND_FuelSenser_2;
  COM_UINT8 _c[8];
}IpduDiag_7708_VND_FuelSenser_2_bufType;
/********************************************************************************/   
/* Databuffer for receive objects */ 
/********************************************************************************/   
extern IpduHC_4067_Diag_bufType         RxIpduHC_4067_Diag;                         
extern IpduTest_Can_Lin_Switch_Others_State_bufType         RxIpduTest_Can_Lin_Switch_Others_State;                         
extern IpduVND_Diag_1_bufType         RxIpduVND_Diag_1;                         
extern IpduDiag_7708_VND_FuelSenser_2_bufType         RxIpduDiag_7708_VND_FuelSenser_2;                         


/*************************************************************/
/* DefualtValue Databuffer for receive objects               */  
/*************************************************************/  
extern COM_CONST IpduHC_4067_Diag_bufType         RxIpduHC_4067_DiagDefualtValue;  
extern COM_CONST IpduTest_Can_Lin_Switch_Others_State_bufType         RxIpduTest_Can_Lin_Switch_Others_StateDefualtValue;  
extern COM_CONST IpduVND_Diag_1_bufType         RxIpduVND_Diag_1DefualtValue;  
extern COM_CONST IpduDiag_7708_VND_FuelSenser_2_bufType         RxIpduDiag_7708_VND_FuelSenser_2DefualtValue;  


#if (COM_RXIPDUNUM>=1)
/**************************************************************************************/
/*----------used for application:signal indication flag------------------*/
/**************************************************************************************/
#ifdef COM_ENABLE_RXINDICATIONFLAG
extern COM_UINT8 Com_RxIpduIndicationFlag[COM_RXIPDUNUM];
#define COM_RXIPDUHC_4067_DIAG_INDICATIONFLAG                      Com_RxIpduIndicationFlag[0]
#define COM_RXIPDUTEST_CAN_LIN_SWITCH_OTHERS_STATE_INDICATIONFLAG                      Com_RxIpduIndicationFlag[1]
#define COM_RXIPDUVND_DIAG_1_INDICATIONFLAG                      Com_RxIpduIndicationFlag[2]
#define COM_RXIPDUDIAG_7708_VND_FUELSENSER_2_INDICATIONFLAG                      Com_RxIpduIndicationFlag[3]


#endif

/**************************************************************************************/
/*-------------------Rx indication function definition------------------*/
/**************************************************************************************/
#ifdef COM_ENABLE_RXINDICATIONFUN
extern void AppIpduHC_4067_Diag_Ind(void); 
extern void AppIpduTest_Can_Lin_Switch_Others_State_Ind(void); 
extern void AppIpduVND_Diag_1_Ind(void); 
extern void AppIpduDiag_7708_VND_FuelSenser_2_Ind(void); 


#endif

/**************************************************************************************/
/*--------------rx Ipdu timeout indication flag definition--------------*/
/**************************************************************************************/
#ifdef COM_ENABLE_RXTOINDFLAG
extern COM_UINT8 Com_RxIpduTimeOutFlag[COM_RXIPDUNUM];
#define COM_RXIPDUHC_4067_DIAG_TIMEOUTFLAG      Com_RxIpduTimeOutFlag[0]
#define COM_RXIPDUTEST_CAN_LIN_SWITCH_OTHERS_STATE_TIMEOUTFLAG      Com_RxIpduTimeOutFlag[1]
#define COM_RXIPDUVND_DIAG_1_TIMEOUTFLAG      Com_RxIpduTimeOutFlag[2]
#define COM_RXIPDUDIAG_7708_VND_FUELSENSER_2_TIMEOUTFLAG      Com_RxIpduTimeOutFlag[3]
#endif

/**************************************************************************************/
/*--------------rx Ipdu timeout indication function definition--------------*/
/**************************************************************************************/
#ifdef COM_ENABLE_RXTOINDFUN
extern void AppRxIpduHC_4067_Diag_TimeOutInd(void);
extern void AppRxIpduTest_Can_Lin_Switch_Others_State_TimeOutInd(void);
extern void AppRxIpduVND_Diag_1_TimeOutInd(void);
extern void AppRxIpduDiag_7708_VND_FuelSenser_2_TimeOutInd(void);
#endif


#endif /*#if (COM_RXIPDUNUM>=1)*/



#if((COM_TXIPDUNUM>=1) || (COM_RXIPDUNUM>=1))
#define COM_IPDUGROUPNUM    2u
#define COM_IPDUGROUP1   0x00000001
#define COM_IPDUGROUP2   0x00000002
#define COM_GROUPIPDUNUM         (5u)
#endif


/**********************************************************************************************
data definitions
***********************************************************************************************/
extern void Com_TxIpduCallout(PduIdType PduId, uint8 *DataPtr);
extern void Com_RxIpduCallout(PduIdType PduId, uint8 *DataPtr);
#if(COM_TXIPDUNUM>=1)
extern VAR(PduInfoType, COM_APPL_DATA) Com_TxIpdu[COM_TXIPDUNUM];
extern CONST(PduInfoType, COM_CONFIG_CONST)  Com_TxIpduInitTable[COM_TXIPDUNUM]; 
extern CONST(Com_TxSigTableType, COM_CONFIG_CONST)  Com_TxSigTypeTable[COM_TXSIGNUM];
extern CONSTP2CONST(uint8,COM_CONFIG_CONST,COM_CONFIG_CONST) Com_TxIpduDefaultValue [COM_TXIPDUNUM];
#ifdef COM_ENABLE_TXCONFIRMATIONFUN
extern CONST(Com_TxConfirmationType, COM_CONFIG_CONST)  Com_TxIpduConfirmTable [COM_TXIPDUNUM];
#endif

#ifdef COM_ENABLE_TXTOINDFUN
extern CONST(Com_TOIndicationType, COM_CONFIG_CONST)  Com_TxIpduTOIndicationTable [COM_TXIPDUNUM];
#endif

#ifdef COM_ENABLE_LPDUTXERRINDFUN
extern CONST(Com_ErrIndicationType, COM_CONFIG_CONST) Com_LpduTxErrIndicationTable[COM_TXIPDUNUM];
#endif

extern CONST(uint8, COM_CONFIG_CONST)  Com_TxIpduTypeTable[COM_TXIPDUNUM];
#ifndef COM_ENABLE_NONSENDTYPEONLY
#ifdef COM_ENABLE_ACTIVEPORPERTY
extern CONST(uint16, COM_CONFIG_CONST) Com_TxIpduFastCycleTable [COM_TXIPDUNUM];
extern CONST(uint8, COM_CONFIG_CONST) Com_TxIpduSigNum[COM_TXIPDUNUM];
extern FUNC(void, COM_PUBLIC_CODE) Com_ActiveSig(Com_SignalIdType SignalId);
extern FUNC(void, COM_PUBLIC_CODE) Com_DisactiveSig(Com_SignalIdType SignalId);
extern CONST(Com_SignalIdType, COM_CONFIG_CONST)  Com_TxSigOffsetTable[COM_TXIPDUNUM]; 
#endif
extern CONST(uint16, COM_CONFIG_CONST) Com_TxIpduTdelayTable[COM_TXIPDUNUM];
extern CONST(uint16, COM_CONFIG_CONST) Com_TxIpduRepNumTable[COM_TXIPDUNUM];
extern CONST(uint16, COM_CONFIG_CONST) Com_IpduRepetitionCycleTable[COM_TXIPDUNUM];
#endif /*#ifndef COM_ENABLE_NONSENDTYPEONLY*/ 
extern CONST(uint16, COM_CONFIG_CONST) Com_TxIpduCycleTable[COM_TXIPDUNUM]; 
extern CONST(uint16, COM_CONFIG_CONST) Com_TxIpduTimeOutTable[COM_TXIPDUNUM];
extern CONST(uint16, COM_CONFIG_CONST)Com_TxIpduOffsetTimerTable[COM_TXIPDUNUM];
#endif /*#if(COM_TXIPDUNUM>=1)*/

#if(COM_RXIPDUNUM>=1)
#ifdef COM_ENABLE_RXEXTEND
extern CONST(uint8, COM_CONFIG_CONST) Com_RxIpduSigNum[COM_RXIPDUNUM];
extern CONST(Com_SignalIdType, COM_CONFIG_CONST) Com_RxSigOffsetTable[COM_RXIPDUNUM];
#endif
extern CONST(PduInfoType, COM_CONFIG_CONST) Com_RxIpduInitTable[COM_RXIPDUNUM];
extern COM_CONST COM_UINT8 Com_TxPduIdCanToComTable[TOTAL_TXPDUID];
extern COM_CONST COM_UINT8 Com_RxPduIdCanToComTable[TOTAL_RXPDUID];
extern CONST(Com_RxSigTableType, COM_CONFIG_CONST) Com_RxSigTable[COM_RXSIGNUM];
extern CONST(Com_RxIpduTableType, COM_CONFIG_CONST) Com_RxIpduTable[COM_RXIPDUNUM];
extern CONSTP2CONST(uint8,COM_CONFIG_CONST,COM_CONFIG_CONST) Com_RxIpduDefaultValue[COM_RXIPDUNUM];

#ifdef COM_ENABLE_RXINDICATIONFUN
extern CONST(Com_RxIndicationType, COM_CONFIG_CONST) Com_RxIpduIndicationTable[COM_RXIPDUNUM]; 
#endif

#ifdef COM_ENABLE_RXTOINDFUN 
extern CONST(Com_TOIndicationType, COM_CONFIG_CONST) Com_RxIpduTOIndicationTable [COM_RXIPDUNUM];
#endif

#ifdef COM_ENABLE_LPDURXERRINDFUN
extern CONST(Com_ErrIndicationType, COM_CONFIG_CONST) Com_LpduRxErrIndicationTable [COM_RXIPDUNUM];
#endif

#ifdef COM_ENABLE_LPDURXSTARTINDIFUN
extern CONST(Com_LpduRxStartIndicationType, COM_CONFIG_CONST)  Com_LpduRxStartIndicationTable [COM_RXIPDUNUM];
#endif

#ifdef COM_ENABLE_RXTIMEOUTVALUE
extern CONSTP2CONST(uint8,COM_CONFIG_CONST,COM_CONFIG_CONST) Com_RxIpduTimeoutValue [COM_RXIPDUNUM];
#endif

extern CONST(PduLengthType, COM_CONFIG_CONST)  Com_RxIpduBufferSize[COM_RXIPDUNUM];

#endif /*#if(COM_RXIPDUNUM>=1)*/

#if(COM_TXIPDUNUM>=1)
extern CONST(Com_SendSignalType, COM_CONFIG_CONST)  Com_SendSignalFunTable[COM_TXSIGNUM];
#endif
#if(COM_RXIPDUNUM>=1)
extern CONST(Com_ReceiveSignalType, COM_CONFIG_CONST)   Com_ReceiveSignalFunTable[COM_RXSIGNUM];
#endif
#ifdef COM_ENABLE_ROUTESIGNAL
#if(COM_GWSIGNUM >= 1u)
extern CONST(Com_SignalGatewayIpduTableType, COM_CONFIG_CONST)  Com_SignalGatewayIpduTable [COM_GWIPDUNUM];
extern CONST(Com_SignalGatewayTableType, COM_CONFIG_CONST)  Com_SignalGatewayTable[COM_GWSIGNUM];
#endif /*#if((COM_TXIPDUNUM>=1) && (COM_RXIPDUNUM>=1))*/
#endif /*#ifdef COM_ENABLE_ROUTESIGNAL*/

#if(COM_IPDUGROUPNUM >= 1u)
extern CONST(Com_GroupIpduTableType, COM_CONFIG_CONST)  Com_GroupIpduTable[COM_GROUPIPDUNUM];
extern CONST(Com_IpduGroupTableType, COM_CONFIG_CONST)  Com_IpduGroupTable[COM_IPDUGROUPNUM];
#endif

#if(COM_TXIPDUNUM>=1)
extern CONST(PduIdType, COM_CONFIG_CONST) Com_TxIpduIdMapTable[COM_TXIPDUNUM];
#define Com_TransmitLPDU(ComTxPduId,PduInfoPtr)     CanIf_Transmit(Com_TxIpduIdMapTable[ComTxPduId],PduInfoPtr) 
#define Com_Transmit(ComTxPduId,PduInfoPtr)	        CanIf_Transmit(Com_TxIpduIdMapTable[ComTxPduId],PduInfoPtr)
#endif

#endif



