/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: Com_Cfg.c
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




#if(COM_TXIPDUNUM>=1)
/*************************************************************/
/* Databuffer for send objects                   */  
/* Name rule: Ipdu+IpduName+_bufType    RxIpdu+IpduName*/
/* a message's name is Test, then it shall be named IpduTest_bufType  RxIpduTest*/       
/*************************************************************/                            
IpduTest_Request_Order_bufType  TxIpduTest_Request_Order;

/*************************************************************/
/* Databuffer for send Message default Value                   */  
/* Name rule: Ipdu+IpduName+_bufType    RxIpdu+IpduNameDefualtValue*/
/* a message's name is Test, then it shall be named IpduTest_bufType  RxIpduTestDefualtValue*/       
/*************************************************************/
COM_CONST IpduTest_Request_Order_bufType        TxIpduTest_Request_OrderDefualtValue=
{
  {
0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0
 }
};

/**************************************************************************************/
/*used for sent Message                                 */
/* Name rule: TxIpdu+IpduName+._c, IpduLength*/
/* a message's name is Test and its length is 8 bytes, then it shall be named TxIpduTest._c, 8*/ 
/**************************************************************************************/
COM_CONST PduInfoType Com_TxIpduInitTable[COM_TXIPDUNUM] = 
{
	{TxIpduTest_Request_Order._c,8u}
};

/**************************************************************************************/
/*Signals number of tx messages           */
/**************************************************************************************/
#ifdef COM_ENABLE_ACTIVEPORPERTY
COM_CONST COM_UINT8 Com_TxIpduSigNum[COM_TXIPDUNUM] = 
{
		10u
};
#endif

/**************************************************************************************/
/*Signal InActive Value, limit to transmitted property is IfActive/IfActiveWithRepetition*/
/**************************************************************************************/

/**************************************************************************************/
/*Sent signal table        */
/**************************************************************************************/
/*Tx*/
CONST(Com_TxSigTableType, COM_CONFIG_CONST) Com_TxSigTypeTable[COM_TXSIGNUM] = 
{

{ 0u,COM_SENDTYPECYCLIC,(Com_SigInActiveType*)0},
{ 0u,COM_SENDTYPECYCLIC,(Com_SigInActiveType*)0},
{ 0u,COM_SENDTYPECYCLIC,(Com_SigInActiveType*)0},
{ 0u,COM_SENDTYPECYCLIC,(Com_SigInActiveType*)0},
{ 0u,COM_SENDTYPECYCLIC,(Com_SigInActiveType*)0},
{ 0u,COM_SENDTYPECYCLIC,(Com_SigInActiveType*)0},
{ 0u,COM_SENDTYPECYCLIC,(Com_SigInActiveType*)0},
{ 0u,COM_SENDTYPECYCLIC,(Com_SigInActiveType*)0},
{ 0u,COM_SENDTYPECYCLIC,(Com_SigInActiveType*)0},
{ 0u,COM_SENDTYPECYCLIC,(Com_SigInActiveType*)0}
};

/**************************************************************************************/
/*Tx Message default value table                                                   */
/**************************************************************************************/	
CONSTP2CONST(uint8,COM_CONFIG_CONST,COM_CONFIG_CONST ) Com_TxIpduDefaultValue[COM_TXIPDUNUM] = 
{                                   
   TxIpduTest_Request_OrderDefualtValue._c
};

/*************************************************************/
/* Message Send type  table: A message's Send Type can*/ 
/* Only choose the following Type                                    */
/*COM_SENDTYPECYCLIC                                                          */
/*COM_NOSENDTYPE                                                */
/*COM_SENDTYPEIFACTIVE: this type used by very few OEMs      */
/*COM_SENDTYPETIMEOUTMONITOR                                 */
/*************************************************************/
COM_CONST COM_UINT8 Com_TxIpduTypeTable[COM_TXIPDUNUM] = 
{
    (COM_SENDTYPECYCLIC | COM_SENDTYPETIMEOUTMONITOR)
};

/*************************************************************/
/* Message cycle timer  table                                 */
/* uint: ms*/
/*************************************************************/
COM_CONST COM_UINT16 Com_TxIpduCycleTable[COM_TXIPDUNUM] = 
{
    10u
};

/*************************************************************/
/* Message fast cycle timer  table   used for   IfActive        */
/* uint: ms*/
/*************************************************************/
#ifdef COM_ENABLE_ACTIVEPORPERTY  
COM_CONST COM_UINT16 Com_TxIpduFastCycleTable[COM_TXIPDUNUM] = 
{
    0u	
};

/*************************************************************/
/* Tx Message offset,the table is correspond to  ILTxSigConFunPtr      */
/*the member is the table descrip the Start position of a message's sigal in COM_TxSigTable*/
/*************************************************************/
/*The offset is COM_TxIpduOffsetInTxSigTable to ILTxSigConFunPtr,the offset is equal to signal num*/
COM_CONST COM_UINT16 Com_TxSigOffsetTable[COM_TXIPDUNUM] = 
{
		0u		
};
#endif
/*************************************************************/
/* Delay time between message which has the same CAN ID        */
/* uint: ms*/
/*************************************************************/
/*Tx Message Delay counter*/
COM_CONST COM_UINT16 Com_TxIpduTdelayTable[COM_TXIPDUNUM] =  
{
		0 		
};
/*************************************************************/
/* time between repetitions, if a message repetition is        */
/*cased by IfActive then this time is equal to fast cycle*/
/* uint: ms*/
/*************************************************************/
COM_CONST COM_UINT16 Com_IpduRepetitionCycleTable[COM_TXIPDUNUM] = 
{
0
};
/*************************************************************/
/*Number of repetitions                                       */
/*************************************************************/
COM_CONST COM_UINT16 Com_TxIpduRepNumTable[COM_TXIPDUNUM] = 
{
1
};
/*************************************************************/
/*Tx timeout timer table                                     */
/* uint: ms*/
/*************************************************************/
COM_CONST COM_UINT16 Com_TxIpduTimeOutTable[COM_TXIPDUNUM] = 
{
0
};   
/*************************************************************/
/*Start offset of periodic messages for burst                   */
/* uint: ms*/
/*only cycle Ipdu need offset*/
/*************************************************************/
COM_CONST COM_UINT16 Com_TxIpduOffsetTimerTable[COM_TXIPDUNUM] = 
{ 
0
};

/**************************************************************************************/
/*-----------used for application:message tx timeout indication Function----------------*/
/*Named Rule: AppIpdu+IpduName+_TxTOIndication*/
/*a received message's name is Test: then it shall be named AppIpduTest_TxTOIndication*/
/**************************************************************************************/
#ifdef COM_ENABLE_TXTOINDFUN
CONST(Com_TOIndicationType, COM_CONFIG_CONST) Com_TxIpduTOIndicationTable[COM_TXIPDUNUM] = 
{
	AppIpduTest_Request_Order_TxTOIndication 
};
#endif

/*************************************************************/
/*Signal Tx confirmation COM_IpduTxConfirmFunPtr                   */
/*************************************************************/
#ifdef COM_ENABLE_TXCONFIRMATIONFUN
CONST(Com_TxConfirmationType, COM_CONFIG_CONST) Com_TxIpduConfirmTable[COM_TXIPDUNUM] = 
{
&AppIpduTest_Request_Order_Conf 
};
#endif

/*************************************************************/
/*Handle from Com to underlying layer                   */
/*************************************************************/
CONST(PduIdType, COM_CONFIG_CONST) Com_TxIpduIdMapTable[COM_TXIPDUNUM]= 
{
 0u 
};

#endif /*#if(COM_TXIPDUNUM>=1)*/

#if(COM_RXIPDUNUM>=1)
/*************************************************************/
/* Databuffer for receive objects               */  
/* Name rule: Ipdu+MessageName+_bufType    RxIpdu+MessageName*/
/* a message's name is Test1, then it shall be named IpduTest1_buf  RxIpduTest1*/           
/*************************************************************/
/*************************************************************/
/* Databuffer for send objects                   */  
/* Name rule: Ipdu+IpduName+_bufType    RxIpdu+IpduName*/
/* a message's name is Test, then it shall be named IpduTest_bufType  RxIpduTest*/       
/*************************************************************/                            
IpduHC_4067_Diag_bufType  RxIpduHC_4067_Diag;
IpduTest_Can_Lin_Switch_Others_State_bufType  RxIpduTest_Can_Lin_Switch_Others_State;
IpduVND_Diag_1_bufType  RxIpduVND_Diag_1;
IpduDiag_7708_VND_FuelSenser_2_bufType  RxIpduDiag_7708_VND_FuelSenser_2;


/*************************************************************/
/* Databuffer for receive Message default Value               */  
/* Name rule: Ipdu+MessageName+_bufType    RxIpdu+MessageNameDefualtValue*/
/* a message's name is Test1, then it shall be named IpduTest1_buf  RxIpduTest1DefualtValue*/           
/*************************************************************/
COM_CONST IpduHC_4067_Diag_bufType        RxIpduHC_4067_DiagDefualtValue=
{
  {
0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0
 }
};

COM_CONST IpduTest_Can_Lin_Switch_Others_State_bufType        RxIpduTest_Can_Lin_Switch_Others_StateDefualtValue=
{
  {
0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0
 }
};

COM_CONST IpduVND_Diag_1_bufType        RxIpduVND_Diag_1DefualtValue=
{
  {
0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0
 }
};

COM_CONST IpduDiag_7708_VND_FuelSenser_2_bufType        RxIpduDiag_7708_VND_FuelSenser_2DefualtValue=
{
  {
0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0
 }
};

/**************************************************************************************/
/*used for ReceivedMessage                                 */
/* Name rule: RxIpdu+MessageName+._c*/
/* a message's name is Test1 and its length is 8 bytes, then it shall be named RxIpduTest1._c*/ 
/**************************************************************************************/
CONST(PduInfoType, COM_CONFIG_CONST) Com_RxIpduInitTable [COM_RXIPDUNUM] = 
{		
	{RxIpduHC_4067_Diag._c,8u},
	{RxIpduTest_Can_Lin_Switch_Others_State._c,8u},
	{RxIpduVND_Diag_1._c,8u},
	{RxIpduDiag_7708_VND_FuelSenser_2._c,8u},
};

COM_CONST COM_UINT8 Com_TxPduIdCanToComTable[TOTAL_TXPDUID] = 
{		
0,
};

COM_CONST COM_UINT8 Com_RxPduIdCanToComTable[TOTAL_RXPDUID] = 
{		
0,1,2,3,
};

/**************************************************************************************/
/*Rx Message default value table                                                   */
/**************************************************************************************/
CONSTP2CONST(uint8,COM_CONFIG_CONST,COM_CONFIG_CONST ) Com_RxIpduDefaultValue[COM_RXIPDUNUM] = 
{                      
   RxIpduHC_4067_DiagDefualtValue._c,
   RxIpduTest_Can_Lin_Switch_Others_StateDefualtValue._c,
   RxIpduVND_Diag_1DefualtValue._c,
   RxIpduDiag_7708_VND_FuelSenser_2DefualtValue._c,
};

/**************************************************************************************/
/*used for ReceivedMessage                                 */
/* Name rule: COM_RXIPDU+IPDUNAME+_BUFFER_SIZE*/
/* a message's name is Test1, then it shall be named COM_RXIPDUTEST1_BUFFER_SIZE*/ 
/**************************************************************************************/
CONST(PduLengthType, COM_CONFIG_CONST) Com_RxIpduBufferSize[COM_RXIPDUNUM]=
{
  COM_RXIPDUHC_4067_DIAG_BUFFER_SIZE,
  COM_RXIPDUTEST_CAN_LIN_SWITCH_OTHERS_STATE_BUFFER_SIZE,
  COM_RXIPDUVND_DIAG_1_BUFFER_SIZE,
  COM_RXIPDUDIAG_7708_VND_FUELSENSER_2_BUFFER_SIZE,
};

/**************************************************************************************/
/*Signals number of received messages          */
/**************************************************************************************/
#ifdef COM_ENABLE_RXEXTEND
CONST(uint8, COM_CONFIG_CONST) Com_RxIpduSigNum[COM_RXIPDUNUM] = 
{
		64u,
		22u,
		32u,
		16u,
};

/*************************************************************/
/* Rx Message offset,the table is correspond to        */
/*************************************************************/            
COM_CONST COM_UINT16 Com_RxSigOffsetTable[COM_RXIPDUNUM] = 
{
		0u,		
		64u,		
		86u,		
		118u		
};

#endif/**************************************************************************************/
/*received signal table        */
/**************************************************************************************/
/*Rx*/
CONST(Com_RxSigTableType, COM_CONFIG_CONST) Com_RxSigTable[COM_RXSIGNUM] = 
{
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{0u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{1u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{2u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
	{3u,0u},	 
};

/**************************************************************************************/
/*receive messages timeout timer table                                               */
/* uint: ms*/
/**************************************************************************************/
CONST(Com_RxIpduTableType, COM_CONFIG_CONST) Com_RxIpduTable[COM_RXIPDUNUM] = 
{
	{COM_RXTIMEOUTMONITOR_YES,0u},
	{COM_RXTIMEOUTMONITOR_YES,0u},
	{COM_RXTIMEOUTMONITOR_YES,0u},
	{COM_RXTIMEOUTMONITOR_YES,0u}
};


/**************************************************************************************/
/*receive timeout messages indication function table                                 */
/* Name rule: ApplRxIpdu+MessageName+_TimeOutInd*/
/* a message's name is Test1, then it shall be named AppIpduTest1_Ind*/ 
/**************************************************************************************/
#ifdef COM_ENABLE_RXINDICATIONFUN
COM_CONST Com_RxIndicationType Com_RxIpduIndicationTable[COM_RXIPDUNUM] = 
{
&AppIpduHC_4067_Diag_Ind,
&AppIpduTest_Can_Lin_Switch_Others_State_Ind,
&AppIpduVND_Diag_1_Ind,
&AppIpduDiag_7708_VND_FuelSenser_2_Ind
};
#endif

/**************************************************************************************/
/*receive timeout messages indication function table                                 */
/* Name rule: ApplRxIpdu+MessageName+_TimeOutInd*/
/* a message's name is Test1, then it shall be named ApplRxIpduTest1_TimeOutInd*/ 
/**************************************************************************************/
#ifdef COM_ENABLE_RXTOINDFUN
CONST(Com_TOIndicationType, COM_CONFIG_CONST) Com_RxIpduTOIndicationTable[COM_RXIPDUNUM] = 
{
	AppRxIpduHC_4067_Diag_TimeOutInd,
	AppRxIpduTest_Can_Lin_Switch_Others_State_TimeOutInd,
	AppRxIpduVND_Diag_1_TimeOutInd,
	AppRxIpduDiag_7708_VND_FuelSenser_2_TimeOutInd
};
#endif


#endif /*#if(COM_RXIPDUNUM>=1)*/

/*************************************************************/
/*For Signal gateway                   */
/*************************************************************/
#ifdef COM_ENABLE_ROUTESIGNAL
#if((COM_TXIPDUNUM>=1) && (COM_RXIPDUNUM>=1) && (COM_GWIPDUNUM>=1) && (COM_GWSIGNUM>=1))
/*************************************************************/
/*Signal route table                 */
/*************************************************************/
CONST(Com_SignalGatewayTableType, COM_CONFIG_CONST) Com_SignalGatewayTable[COM_GWSIGNUM]=
{
};

/*************************************************************/
/*Ipdu Information with Signal gateway                   */
/*************************************************************/
CONST(Com_SignalGatewayIpduTableType, COM_CONFIG_CONST) Com_SignalGatewayIpduTable[COM_GWIPDUNUM]=
{
};
#endif/*#if((COM_TXIPDUNUM>=1) && (COM_RXIPDUNUM>=1) && (COM_GWIPDUNUM>=1) && (COM_GWSIGNUM>=1))*/
#endif/*#ifdef COM_ENABLE_ROUTESIGNAL6*/

#if(COM_GROUPIPDUNUM>=1)
/*************************************************************/
/*group IPDU Information                 */
/*************************************************************/
CONST(Com_GroupIpduTableType, COM_CONFIG_CONST) Com_GroupIpduTable[COM_GROUPIPDUNUM]=
{
  {0,COM_DIRECTION_TX},
  {0,COM_DIRECTION_RX},
  {1,COM_DIRECTION_RX},
  {2,COM_DIRECTION_RX},
  {3,COM_DIRECTION_RX}
};
/*************************************************************/
/*IPDU group Information                */
/*************************************************************/
CONST(Com_IpduGroupTableType, COM_CONFIG_CONST) Com_IpduGroupTable[COM_IPDUGROUPNUM]=
{
  {0,1},
  {1,4}
};
#endif
