/*
 * IoHwAb_Dio.c
 *
 *  Created on: 2020年9月25日
 *      Author: Administrator
 */
#include "IoHwAb_Dio.h"

#include "pins_driver.h"
#include "pin_mux.h"
#include "SEGGER_RTT.h"
#include "SEGGER_RTT_Conf.h"

#include "ulitity.h"
#include "pin_mux_self.h"

#include "IO_ButtonInterrupt.h"
#include "InterfaceID_DisplayBoxIDNumber.h"
#include "hmi_driver.h"

#include "ArrayStringDisplayTextModule.h"
#include "ADC_Self.h"

#include "ArrayStringDisplayTextModule.h"

#include "Com_cfg.h"
/**Read 48 channel low level signal array**/
uint8_t ReadLevelResultArray[ReadLevelResultArray_Num]={3};

uint8_t ReadLevelResultArray_01[ReadLevelResultArray_Num]={3};
uint8_t ReadLevelResultArray_02[ReadLevelResultArray_Num]={3};
uint8_t ReadLevelResultArray_03[ReadLevelResultArray_Num]={3};
uint8_t ReadLevelAdhesionResultArray[ReadLevelResultArray_Num]={4};
uint8_t CurrentTestValue=3;   //此处经典面试题传值问题

uint8_t TestReadValue=3;
uint8_t *TransferValueTest=NULL;


int RxCAN_Ails12vOut=0;
_Bool RxCanSignedTimeOut=false;

//05/24  FOR循环结束信号
int  IO_ReadLowLevelTestFunctions_ResultSingnal=0;

//显示部分,错误数量统计
int ID1_Section01=0;
int ID2_Section01=0;
int ID5_Section01=0;
int ID5_Section02=0;

/**2021.01.29添加**/
///**高低电平报文信号**/
uint8  CPPDT_RxcomSignedHighLowTestSignal[CPPDT_HighLowTestMax]={0};

//高低电平空采回读信号  04/15
uint8  CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[CPPDT_HighLowTestMax]={0};

/**测试命令报文信号**/
 uint8  CPPDT_TestOrderTestSignal[CPPDT_TestOrderMax]={0};
/**测试VND诊断结果信号**/
uint8  CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuitShortCircuitMax]={0};
/**测试Hc4067诊断结果信号**/
uint8  CPPDT_RxcomHc4067DiagnoseSignal[RxcomRxcomHc4067DiagnoseMax]={0};


/**测试VND诊断栈预留**/
uint8  CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[RxcomVNDOpenCircuitShortCircuitMax]={0};
/**测试Hc4067诊断结果信号预留**/
uint8  CPPDT_RxcomHc4067DiagnoseSignal_Stack[RxcomRxcomHc4067DiagnoseMax]={0};
/**测试Hc4067诊断空踩信号**/
uint8  CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[RxcomRxcomHc4067DiagnoseMax]={0};

Read_Write_TestStateMachineSteps_Type MCU_CPD_TestStateMachineSteps=IO_TestStateMachine_IS_State;
Mode_ClearScreenStep Mode_ClearUsart_ScreenStep=ClearScreenStep_Init;
Mode_AllFinallyErrorCountScreenStep Mode_AllFinallyErrorCountUsart_ScreenStep=AllFinallyErrorCountScreenStep_Init;
IoHwAb_Di_ReadLowLevel_Step MCU_IoHwAb_Di_ReadLowLevel_Step=IoHwAb_Di_ReadLowLevel_Init;
/*
*时间：2020.09.26
*功能：读写IO电平
*函数名：IoHwAb_Set_Digital
*/
Std_ReturnType IoHwAb_Set_Digital(IoHwAb_ChannelType SignalId ,IoHwAb_LevelType WriteValueType,uint8_t  **ReadValue) //IoHwAb_LevelType Value
{

      Std_ReturnType result = E_OK;
      //uint8_t CurrentTestValue=3;

      //SEGGER_RTT_printf(0,"IoHwAb_SignalId=%d SignalIdType=%d WriteValueType= %d\n",SignalId,g_pin_mux_InitConfigArr_Self[SignalId].direction,WriteValueType);
//      if((SignalId > IoHwAb_Di_ReadHighLevel_End) || (SignalId < IoHwAb_Do_Low_Channel_Start))
//      {
//          return E_NOT_OK;
//      }
      switch(g_pin_mux_InitConfigArr_Self[SignalId].direction)
      {
          case GPIO_INPUT_DIRECTION:
          {

              	switch(WriteValueType)
              	 {
              	   case IoHwAb_DIntput_ReadLevel:
              	   {

              		   //ReadValue=(uint8)((PINS_DRV_ReadPins(PTA)>>31)&0x01);  //Test is ok
              		   //SEGGER_RTT_printf(0,"IoHwAb_DIntput_ReadLevel\n");

              		    CurrentTestValue=((uint8_t)((PINS_DRV_ReadPins(g_pin_mux_InitConfigArr_Self[SignalId].gpioBase)>>(g_pin_mux_InitConfigArr_Self[SignalId].pinPortIdx))&0x01));

              		    *ReadValue=&CurrentTestValue;
                 	    //SEGGER_RTT_printf(0,"Read_ReadValueReadValue %d\n",CurrentTestValue);

                    }break;

              	   default: break;
          }break;
          case GPIO_OUTPUT_DIRECTION:
          {
             switch(WriteValueType)
             {
               case IoHwAb_DOutput_Low:
               {
            	   //SEGGER_RTT_printf(0,"GPIO_OUTPUT_DIRECTION_PORT_LOW_DRIVE_STRENGTH  %d ,%d!\n\n",SignalId,g_pin_mux_InitConfigArr[SignalId].pinPortIdx);
            	   PINS_DRV_WritePin(g_pin_mux_InitConfigArr_Self[SignalId].gpioBase,
            			   g_pin_mux_InitConfigArr_Self[SignalId].pinPortIdx,PORT_LOW_DRIVE_STRENGTH);

               }break;

               case IoHwAb_DOutput_High:
               {
            	   //SEGGER_RTT_printf(0,"GPIO_OUTPUT_DIRECTION_PORT_HIGH_DRIVE_STRENGTH %d,%d!\n\n",SignalId,g_pin_mux_InitConfigArr[SignalId].pinPortIdx);
            	   PINS_DRV_WritePin(g_pin_mux_InitConfigArr_Self[SignalId].gpioBase,
            			   g_pin_mux_InitConfigArr_Self[SignalId].pinPortIdx,PORT_HIGH_DRIVE_STRENGTH);

               }break;
               case IoHwAb_DOutput_ClearLevel:
               {
                   //SEGGER_RTT_printf(0,"GPIO_OUTPUT_DIRECTION_PORT_HIGH_DRIVE_STRENGTH %d,%d!\n\n",SignalId,g_pin_mux_InitConfigArr[SignalId].pinPortIdx);
            	   PINS_DRV_ClearPins(g_pin_mux_InitConfigArr_Self[SignalId].gpioBase,g_pin_mux_InitConfigArr_Self[SignalId].pinPortIdx);

               }break;
               default: break;
             }

          }
          break;
          }
          default:break;
      }

      return result;
}


/*
*时间：2020.09.26
*功能：关于读写IO测试步骤
*函数名：IO_ReadsAndWriteTestFunctions
*/
////PinState=(PINS_DRV_ReadPins(PTC))>>13&0x01;
//Std_ReturnType IO_ReadsAndWriteTestFunctions()
//{
//	 Test_Io_Steps State=IO_TestStateMachine_IS_State;
//	 Std_ReturnType result = E_OK;
//     switch(State)
//     {
//     	 case TestTooling_Sends_HighLowlevelSignal:
//     	 {
//
//     		//IO_HighLowTestSignalEnableFunctions();
//     		//State=TestTooling_ReadBack_PassCAN_HighLowlevelSignal;
//     	 }break;
////     	case TestTooling_ReadBack_PassCAN_HighLowlevelSignal:
////     	 {
////
////
////     	    State=TestTooling_Send_HighLowlevel_SerialPortScreen_Display;
////     	 }break;
//     	case  TestTooling_Send_HighLowlevel_SerialPortScreen_Display:
//     	 {
//
//
//     	    //State=TestTooling_Sends_LowlevelSignal;
//     	 }
//     	 break;
//
//     	default:break;
//
//      }
//
//	return result;
//}

Std_ReturnType Open_IO_HighLowTestSignalEnableFunctions()
{
	 Std_ReturnType result = E_OK;
	 /**Drive 9 way low efficiency**/
	 for(int i=IoHwAb_Do_HighValid_Start;i<=IoHwAb_Do_HighValid_End;i++)
	 {
		 IoHwAb_Set_Digital(i,IoHwAb_DOutput_Low,NULL);
	 }
	 /**Drive 7-way high efficiency**/
	 for(int i=IoHwAb_Do_LowValid_Start;i<=IoHwAb_Do_LowValid_End;i++)
	 {
		 IoHwAb_Set_Digital(i,IoHwAb_DOutput_High,NULL);
	 }

	 return result;
}

Std_ReturnType Clear_IO_HighLowTestSignalEnableFunctions()
{
	 Std_ReturnType result = E_OK;
	 /**Drive 9 way high efficiency**/
	 for(int i=IoHwAb_Do_HighValid_Start;i<=IoHwAb_Do_HighValid_End;i++)
	 {
		 IoHwAb_Set_Digital(i,IoHwAb_DOutput_High,NULL);
	 }
	 /**Drive 7-way low efficiency**/
	 for(int i=IoHwAb_Do_LowValid_Start;i<=IoHwAb_Do_LowValid_End;i++)
	 {
		 IoHwAb_Set_Digital(i,IoHwAb_DOutput_Low,NULL);
	 }

	 return result;
}

Std_ReturnType FreeMaual_IO_HighLowTestSignalEnableFunctions(int IoHwAb_Do_HighLowValid_Start,int IoHwAb_Do_HighLowValid_End,IoHwAb_LevelType IoHwAb_Do_ValidLeval)
{
	 Std_ReturnType result = E_OK;
	 int IoHwAb_Start=IoHwAb_Do_HighLowValid_Start;
	 int IoHwAb_End=IoHwAb_Do_HighLowValid_End;

	 /**FreeMaual_IO_HighLow efficiency**/
	 for(int i=IoHwAb_Start;i<=IoHwAb_End;i++)
	 {
		 IoHwAb_Set_Digital(i,IoHwAb_Do_ValidLeval,NULL);
	 }
	 return result;
}


Std_ReturnType IO_ReadLowLevelTestFunctions()
{
	 uint8_t *TransferValue=NULL;
	 Std_ReturnType result = E_OK;
	// SEGGER_RTT_printf(0,"/*******34---81*********/\n");
	 /**Read 48 channel level values**/
	 for(int i=IoHwAb_Di_ReadLowLevelValidStart;i<=IoHwAb_Di_ReadLowLevelValidEnd;i++)
	 {
			 IoHwAb_Set_Digital(i,IoHwAb_DIntput_ReadLevel,&TransferValue);

			 //SEGGER_RTT_printf(0,"Read_ValueNum= %d Value=%d\n",i,*TransferValue);
			 /**Puts the values you read into an array of structures**/
			 ReadLevelResultArray[i-IoHwAb_Di_ReadLowLevelValidStart]=*TransferValue;
	 }
	 SEGGER_RTT_printf(0,"\n\n\n");
	 return result;
}

///*
// * 时间：2021/05/19
// * 功能：为解决之前的接触不良，现做三次采集电平，出现有一次读到电平则认为正常
// */
//Std_ReturnType IO_ReadLowLevelTestFunctions()
//{
//	 uint8_t *TransferValue=NULL;
//	 Std_ReturnType result = E_NOT_OK;
//
//	      switch(MCU_IoHwAb_Di_ReadLowLevel_Step)
//	      {
//	      	 case IoHwAb_Di_ReadLowLevel_01:
//	      	 {
//	      		 /**Read 48 channel level values**/
//	      		 for(int i=IoHwAb_Di_ReadLowLevelValidStart;i<=IoHwAb_Di_ReadLowLevelValidEnd;i++)
//	      		 {
//	      				 IoHwAb_Set_Digital(i,IoHwAb_DIntput_ReadLevel,&TransferValue);
//
//	      				 /**Puts the values you read into an array of structures**/
//	      				ReadLevelResultArray_01[i-IoHwAb_Di_ReadLowLevelValidStart]=*TransferValue;
//
//	      				IO_ReadLowLevelTestFunctions_ResultSingnal=i;
//	      		 }
//
//                if(IO_ReadLowLevelTestFunctions_ResultSingnal>=IoHwAb_Di_ReadLowLevelValidEnd)
//                {
//                	MCU_IoHwAb_Di_ReadLowLevel_Step=IoHwAb_Di_ReadLowLevel_02;
//	      			IO_ReadLowLevelTestFunctions_ResultSingnal=0;
//                }
//
//	      	 }break;
//	      	 case IoHwAb_Di_ReadLowLevel_02:
//	      	 {
//	      		 /**Read 48 channel level values**/
//	      		 for(int i=IoHwAb_Di_ReadLowLevelValidStart;i<=IoHwAb_Di_ReadLowLevelValidEnd;i++)
//	      		 {
//	      				 IoHwAb_Set_Digital(i,IoHwAb_DIntput_ReadLevel,&TransferValue);
//
//	      				 /**Puts the values you read into an array of structures**/
//	      				ReadLevelResultArray_02[i-IoHwAb_Di_ReadLowLevelValidStart]=*TransferValue;
//
//	      				IO_ReadLowLevelTestFunctions_ResultSingnal=i;
//	      		 }
//	             if(IO_ReadLowLevelTestFunctions_ResultSingnal>=IoHwAb_Di_ReadLowLevelValidEnd)
//	             {
//	                MCU_IoHwAb_Di_ReadLowLevel_Step=IoHwAb_Di_ReadLowLevel_03;
//		      		IO_ReadLowLevelTestFunctions_ResultSingnal=0;
//	             }
//
//	      	 }break;
//	      	 case IoHwAb_Di_ReadLowLevel_03:
//	      	 {
//	      		 /**Read 48 channel level values**/
//	      		 for(int i=IoHwAb_Di_ReadLowLevelValidStart;i<=IoHwAb_Di_ReadLowLevelValidEnd;i++)
//	      		 {
//	      				IoHwAb_Set_Digital(i,IoHwAb_DIntput_ReadLevel,&TransferValue);
//
//	      				/**Puts the values you read into an array of structures**/
//	      				ReadLevelResultArray_03[i-IoHwAb_Di_ReadLowLevelValidStart]=*TransferValue;
//
//	      				IO_ReadLowLevelTestFunctions_ResultSingnal=i;
//	      		 }
//	             if(IO_ReadLowLevelTestFunctions_ResultSingnal>=IoHwAb_Di_ReadLowLevelValidEnd)
//	             {
//	            	 MCU_IoHwAb_Di_ReadLowLevel_Step=IoHwAb_Di_ReadLowLevel_statistical;;
//		      		 IO_ReadLowLevelTestFunctions_ResultSingnal=0;
//	             }
//
//	      	 }break;
//	      	 case IoHwAb_Di_ReadLowLevel_statistical:
//	      	 {
//	      		 /**Read 48 channel level values**/
//	      		 for(int i=IoHwAb_Di_ReadLowLevelValidStart;i<=IoHwAb_Di_ReadLowLevelValidEnd;i++)
//	      		 {
//	      			if(ReadLevelResultArray_03[i-IoHwAb_Di_ReadLowLevelValidStart]==0||ReadLevelResultArray_02[i-IoHwAb_Di_ReadLowLevelValidStart]==0||ReadLevelResultArray_01[i-IoHwAb_Di_ReadLowLevelValidStart]==0)
//	      			{
//	      				/**Puts the values you read into an array of structures**/
//	      				ReadLevelResultArray[i-IoHwAb_Di_ReadLowLevelValidStart]=0;
//	      			}
//	      			else if(ReadLevelResultArray_03[i-IoHwAb_Di_ReadLowLevelValidStart]!=0&&ReadLevelResultArray_02[i-IoHwAb_Di_ReadLowLevelValidStart]!=0&&ReadLevelResultArray_01[i-IoHwAb_Di_ReadLowLevelValidStart]!=0)
//	      			{
//	      				ReadLevelResultArray[i-IoHwAb_Di_ReadLowLevelValidStart]=1;
//	      			}
//	      		 }
//
//	      		result = E_OK;   //05 24
//	      	 }
//	      	 break;
//	      	 default:break;
//	      }
//	 return result;
//}

/**
 * 时间：2021:0224
 * 读继电器粘连函数，空读电平
 * **/
Std_ReturnType IO_ReadLowLevelTestAdhesionFunctions()
{
	 uint8_t *TransferValue=NULL;
	 Std_ReturnType result = E_OK;
	// SEGGER_RTT_printf(0,"/*******34---81*********/\n");
	 /**Read 48 channel level values**/
	 for(int i=IoHwAb_Di_ReadLowLevelValidStart;i<=IoHwAb_Di_ReadLowLevelValidEnd;i++)
	 {
			 IoHwAb_Set_Digital(i,IoHwAb_DIntput_ReadLevel,&TransferValue);

			 //SEGGER_RTT_printf(0,"Read_ValueNum= %d Value=%d\n",i,*TransferValue);
			 /**Puts the values you read into an array of structures**/
			 ReadLevelAdhesionResultArray[i-IoHwAb_Di_ReadLowLevelValidStart]=*TransferValue+2;
			 /**
			  * 之前读电平0:低电平1:高电平
			  * 空读电平加2:低电平3:高电平     03:对电源粘连
			  * **/
	 }
	 SEGGER_RTT_printf(0,"\n\n\n");
	 return result;
}



/**
 *时间：2021.01.21
 *内容：将读到的电平信号显示到串口屏
 * ****/
Std_ReturnType IO_ReadLowLevelToDisplay_Screen_Display()
{
	Std_ReturnType result = E_OK;
	int i,j=0;
	for(i=0,ErrorCountDigitItem[9]=0,ErrorCountDigitItem[1]=0,ErrorCountDigitItem[2]=0,ErrorCountDigitItem[3]=0,ErrorCountDigitItem[4]=0;i<=(IoHwAb_Di_ReadLowLevelValidEnd-IoHwAb_Di_ReadLowLevelValidStart);i++)
	{
		//第一YE显示ID=3,ControlID=4,有11个
		//第二YE显示ID=4,ControlID=1,有14个
		//第三YE显示ID=5,ControlID=1,有14个
		//第四YE显示ID=6,ControlID=1,有9个
		/**2021.02.06修改**/
		//第一YE显示ID=3,ControlID=5,有10个
		//第二YE显示ID=4,ControlID=1,有14个
		//第三YE显示ID=5,ControlID=1,有14个
		//第四YE显示ID=6,ControlID=1,有10个
		//if(true==LPTMR0_DELAY_10MS(100))
		HardwaareDelay(1000);    //第一行经常会显示不出来数字
			if(i>=0&&i<10)
			{
				/*检测到电平为0，装置版高驱使能有效，打印合格*/
				/*ReadLevelAdhesionResultArray第一次读电平为3:未读到电平 第二次读0:读到电平显示合格***/
				if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==3)
				{
					Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,Second_TestResultsSerial_05+i,Display_Qualified);
				}
				/*检测到电平为1，装置版高驱使能无效，打印不合格*/
				/*ReadLevelAdhesionResultArray第一次读电平为3:未读到电平 第二次读1:未读到电平显示不合格***/
				else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==3)
				{
					ErrorCountDigitItem[1]++;
					Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,Second_TestResultsSerial_05+i,Display_DisQualification);
				}
				/*ReadLevelAdhesionResultArray第一次读电平为2:读到电平 第二次读0:读到电平显示高粘连***/
				else if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==2)
				{
					ErrorCountDigitItem[1]++;
					Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,Second_TestResultsSerial_05+i,Display_DisQualification_HighAdhesion);
				}
				/*ReadLevelAdhesionResultArray第一次读电平为2:读到电平 第二次读1:未读到电平显示低粘连***/
				else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==2)
				{
					ErrorCountDigitItem[1]++;
					Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,Second_TestResultsSerial_05+i,Display_DisQualification_LowAdhesion);
				}


				//SetScreen(InterfaceID_Second_TestResults);
			}
			else if(i>=10&&i<24)
			{
				/*检测到电平为0，装置版高驱使能有效，打印合格*/
				if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==3)
				{
					Self_SetTextValueControlBackColor(InterfaceID_Third_TestResults,i-9,Display_Qualified);
				}
				/*检测到电平为1，装置版高驱使能无效，打印不合格*/
				else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==3)
				{
					ErrorCountDigitItem[2]++;
					Self_SetTextValueControlBackColor(InterfaceID_Third_TestResults,i-9,Display_DisQualification);
				}
				else if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==2)
				{
					ErrorCountDigitItem[2]++;
					Self_SetTextValueControlBackColor(InterfaceID_Third_TestResults,i-9,Display_DisQualification_HighAdhesion);
				}
				else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==2)
				{
					ErrorCountDigitItem[2]++;
					Self_SetTextValueControlBackColor(InterfaceID_Third_TestResults,i-9,Display_DisQualification_LowAdhesion);
				}
				//SetScreen(InterfaceID_Third_TestResults);
			}
			else if(i>=24&&i<38)
			{
				/*检测到电平为0，装置版高驱使能有效，打印合格*/
				if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==3)
				{
					Self_SetTextValueControlBackColor(InterfaceID_Fourth_TestResults,i-23,Display_Qualified);
				}
				/*检测到电平为1，装置版高驱使能无效，打印不合格*/
				else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==3)
				{
					ErrorCountDigitItem[3]++;
					Self_SetTextValueControlBackColor(InterfaceID_Fourth_TestResults,i-23,Display_DisQualification);
				}
				else if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==2)
				{
					ErrorCountDigitItem[3]++;
					Self_SetTextValueControlBackColor(InterfaceID_Fourth_TestResults,i-23,Display_DisQualification_HighAdhesion);
				}
				else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==2)
				{
					ErrorCountDigitItem[3]++;
					Self_SetTextValueControlBackColor(InterfaceID_Fourth_TestResults,i-23,Display_DisQualification_LowAdhesion);
				}
				//SetScreen(InterfaceID_Fourth_TestResults);
			}
			else if(i>=38&&i<44)
			{
				/*检测到电平为0，装置版高驱使能有效，打印合格*/
				if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==3)
				{
					Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_Qualified);
				}
				/*检测到电平为1，装置版高驱使能无效，打印不合格*/
				else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==3)
				{
					ErrorCountDigitItem[4]++;
					Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_DisQualification);
				}
				else if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==2)
				{
					ErrorCountDigitItem[4]++;
					Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_DisQualification_HighAdhesion);
				}
				else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==2)
				{
					ErrorCountDigitItem[4]++;
					Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_DisQualification_LowAdhesion);
				}
				//SetScreen(InterfaceID_Fifth_TestResults);
			}
			/***2021/02/25 由于F1LC_CHK导通为底有效，弥补硬件，单独显示类型***/
			else if(i==44)
			{
				/*检测到电平为0，装置版高驱使能有效，打印合格*/
				/**第一次空检为高3:检测到高电平 第二次输出为低0:检测到高电平   打印合格**/
				//04/13检测到CAN通讯正常，按照检测结果显示，检测不到显示失败
				if(CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==1||CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==2)
				{
					if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==3)
					{
						Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_Qualified);
					}
					/**第一次空检为高3:检测到高电平 第二次输出为高1:检测到低电平   打印不合格**/
					else if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==3)
					{
						ErrorCountDigitItem[4]++;
						Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_DisQualification);
					}
					else if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==2)
					{
						ErrorCountDigitItem[4]++;
						Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_Qualified);//03/05改，不判断粘连
					}
					else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==2)
					{
						ErrorCountDigitItem[4]++;
						Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_DisQualification_LowAdhesion);
					}
				}
				else if(CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]!=1&&CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]!=2)
				{
					ErrorCountDigitItem[4]++;
					Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_DisQualification);
				}
			}
			else if(i>=45&&i<49)
			{
				/*检测到电平为0，装置版高驱使能有效，打印合格*/
				if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==3)
				{
						Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_Qualified);
				}
				/*检测到电平为1，装置版高驱使能无效，打印不合格*/
				else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==3)
				{
						ErrorCountDigitItem[4]++;
						Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_DisQualification);
				}
				else if(ReadLevelResultArray[i]==0&&ReadLevelAdhesionResultArray[i]==2)
				{
						ErrorCountDigitItem[4]++;
						Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_DisQualification_HighAdhesion);
				}
				else if(ReadLevelResultArray[i]==1&&ReadLevelAdhesionResultArray[i]==2)
				{
						ErrorCountDigitItem[4]++;
						Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,i-37,Display_DisQualification_LowAdhesion);
				}

			}


	}

	/**由于喇叭检测失败，将喇叭放到全驱检测**/
	{
		if(CPPDT_RxcomSignedHighLowTestSignal[7]==1)
		{
			Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,9,Display_Qualified);
		}
		else if(CPPDT_RxcomSignedHighLowTestSignal[7]!=1)
		{
			Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,9,Display_DisQualification);  //不合格
			ErrorCountDigitItem[9]++;
		}
	}
	return result;
}

/****************************************jiazhexietingdiao********************************************************/
/**2021.02.01****/
/**
 *时间：2021.01.25
 *内容：将从总线上解析的16路高低有效信号显示到串口屏
 * ****/
Std_ReturnType IO_RxHighLowlevelToDisplay_Screen_Display()
{
	Std_ReturnType result = E_OK;
	int i=1;
	/**高低电平信号总共15路需要手动调写**/
	for(i=1,ErrorCountDigitItem[0]=0,ID2_Section01=0;i<17;i++)
	{
		//if(true==LPTMR0_DELAY_10MS(20))
		{
			if(i<=6&&i>=0)
			{
				if(CPPDT_RxcomSignedHighLowTestSignal[i]==1&&CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]==0)
				{
					Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,i+2,Display_Qualified);
				}
				else if(CPPDT_RxcomSignedHighLowTestSignal[i]!=1||CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]!=0)
				{
					Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,i+2,Display_DisQualification);  //不合格
					ErrorCountDigitItem[0]++;
				}
			}
			else if(i>7&&i<9)
			{
				if(CPPDT_RxcomSignedHighLowTestSignal[i]==1&&CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]==0)
				{
					Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,i+2,Display_Qualified);
				}
				else if(CPPDT_RxcomSignedHighLowTestSignal[i]!=1||CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]!=0)
				{
					Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,i+2,Display_DisQualification);  //不合格
					ErrorCountDigitItem[0]++;
				}
			}
			else if(i>=9&&i<13)
			{
				if(CPPDT_RxcomSignedHighLowTestSignal[i]==1&&CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]==0)
				{
					Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,i+2,Display_Qualified);
				}
				else if(CPPDT_RxcomSignedHighLowTestSignal[i]!=1||CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]!=0)
				{
					Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,i+2,Display_DisQualification);  //不合格
					ErrorCountDigitItem[0]++;
				}
			}
			else if(i>13&&i!=15)
			{
				/**2021.01.25切换到第二页**/
				SetScreen(InterfaceID_Second_TestResults);

				if(CPPDT_RxcomSignedHighLowTestSignal[i]==1&&CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]==0)
				{
					Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,i-12,Display_Qualified);
				}
				else if(CPPDT_RxcomSignedHighLowTestSignal[i]!=1||CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]!=0)
				{
					Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,i-12,Display_DisQualification);
					ID2_Section01++;
				}
			}
			else if(i==13)     //预留F8，接口留给离合，只检测低电平有效
			{
				if(CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==1||CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==2)  //0425，按照can通讯判断
				{
					if(CPPDT_RxcomSignedHighLowTestSignal[i]==0&&CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]==0)
					{
						Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,i-12,Display_Qualified);
					}
					else if(CPPDT_RxcomSignedHighLowTestSignal[i]!=0||CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]!=0)
					{
						Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,i-12,Display_DisQualification);
						ID2_Section01++;
					}
				}
				else if(CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]!=1||CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]!=2)
				{
					Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,i-12,Display_DisQualification);
					ID2_Section01++;
				}

			}
			else if(i==15)  //04/15离合比较，给高电平时测试不合格；给低电平（不给本身下拉）是测试合格
			{
				/**2021.04.15切换到第二页**/
				//SetScreen(InterfaceID_Second_TestResults);
				//04/25 离合比较重要；把离合F4放到F8;第一次拉高测得发送0,第二次测得低发送1
				if(CPPDT_RxcomSignedHighLowTestSignal[i]==0&&CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]==1)
				{
					Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,i-12,Display_Qualified);
				}
				else if(CPPDT_RxcomSignedHighLowTestSignal[i]!=0||CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]!=1)
				{
					Self_SetTextValueControlBackColor(InterfaceID_Second_TestResults,i-12,Display_DisQualification);
					ID2_Section01++;
				}
		    }

		}
	}

	return result;
}

/**
 *时间：2021.01.25
 *内容：将屏幕上的所有显示结果清除掉
 *内容：2021.02.24 处理清屏指令清不干净，指令发太快，串口屏阻塞  //cunzaiweiti
 * ****/
Std_ReturnType IO_ClearCMD_Screen_Display()
{
	Std_ReturnType result = E_OK;
	//Mode_ClearUsart_ScreenStep=ClearScreenStep_Init;
	switch(Mode_ClearUsart_ScreenStep)
	{
		case ClearScreenStep_01:
			                   {
									//SEGGER_RTT_printf(0,"ClearScreenStep_02222 \n");
										for(int i=0;i<15;i++)
										{
												/**2021.01.25清屏指令2、3、4、5、6页**/
												SetTextValue(InterfaceID_First_TestResults,i,ScreenDisplayCleanCMD);
												SetControlBackColor(InterfaceID_First_TestResults,i,0xFFFF);
												SetTextValue(InterfaceID_Second_TestResults,i,ScreenDisplayCleanCMD);
												SetControlBackColor(InterfaceID_Second_TestResults,i,0xFFFF);
										}
										if(true==LPTMR0_DELAY_10MS(40)) //可以做延时等待100ms
										{
											Mode_ClearUsart_ScreenStep=ClearScreenStep_02;
											SEGGER_RTT_printf(0,"ClearScreenStep_02 \n");
										}
								}break;
		case ClearScreenStep_02:
								{
									//SEGGER_RTT_printf(0,"ClearScreenStep_0333 \n");
									for(int i=0;i<15;i++)
									{
										SetTextValue(InterfaceID_Third_TestResults,i,ScreenDisplayCleanCMD);
										SetControlBackColor(InterfaceID_Third_TestResults,i,0xFFFF);

										SetTextValue(InterfaceID_Fourth_TestResults,i,ScreenDisplayCleanCMD);
										SetControlBackColor(InterfaceID_Fourth_TestResults,i,0xFFFF);
									}
									if(true==LPTMR0_DELAY_10MS(600)) //可以做延时等待600
									{
										 Mode_ClearUsart_ScreenStep=ClearScreenStep_03;
										 SEGGER_RTT_printf(0,"ClearScreenStep_03 \n");
									}
								}break;
		case ClearScreenStep_03:
								{
									for(int i=0;i<15;i++)
									{
										SetTextValue(InterfaceID_Fifth_TestResults,i,ScreenDisplayCleanCMD);
										SetControlBackColor(InterfaceID_Fifth_TestResults,i,0xFFFF);

										SetTextValue(InterfaceID_AllFinally_TestResults,i,ScreenDisplayCleanCMD);
										SetControlBackColor(InterfaceID_AllFinally_TestResults,i,0xFFFF);
									}
									if(true==LPTMR0_DELAY_10MS(40)) //可以做延时等待100ms
									{
										 Mode_ClearUsart_ScreenStep=ClearScreenStep_04;
										 SEGGER_RTT_printf(0,"ClearScreenStep_04 \n");
									}
								}break;
		case ClearScreenStep_04:
								{
									for(int i=1;i<49;i++)
									{

											SetTextValue(InterfaceID_Sixth_TestResults,i,ScreenDisplayCleanCMD);
											SetControlBackColor(InterfaceID_Sixth_TestResults,i,0xFFFF);

									}
									if(true==LPTMR0_DELAY_10MS(60)) //可以做延时等待100ms
									{
										Mode_ClearUsart_ScreenStep=ClearScreenStep_05;
										SEGGER_RTT_printf(0,"ClearScreenStep_05 \n");
									}
								}break;
		case ClearScreenStep_05:
								{
									for(int i=1;i<65;i++)
									{

											SetTextValue(InterfaceID_Seventh_TestResults,i,ScreenDisplayCleanCMD);
											SetControlBackColor(InterfaceID_Seventh_TestResults,i,0xFFFF);
									}
									if(true==LPTMR0_DELAY_10MS(100)) //可以做延时等待200,等LIN发出信号
									{
										Mode_ClearUsart_ScreenStep=ClearScreenStep_06;
										MCU_CPD_TestStateMachineSteps=TestTooling_RequestSends_CANLIN_ComStateSignal;
										SEGGER_RTT_printf(0,"break_06 \n");
										break;
									}
								}break;

		default://SEGGER_RTT_printf(0,"break_07 \n");
				break;

	}
	//SEGGER_RTT_printf(0,"break_08 \n");
	//SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayCleanCMD);
	return result;
}

/**拆分百分数并按ASCLL存入结构体数组中**/
ExtractDigits ExtractDigitsDis(uint8 Value)
{
	uint8 count=Value;
	ExtractDigits Init;
	Init.BAIWEI=0x30+count/100%10;
	Init.SHIWEI=0x30+count/10%10;
	Init.GEWEI=0x30+count%10;
	SEGGER_RTT_printf(0,"Init.BAIWEI Init.SHIWEILs Init.GEWEI %d  %d %d!\n\n",Init.BAIWEI,Init.SHIWEI,Init.GEWEI);

	return Init;
}


/**2021.02.01显示最后一页的错误项数**/
Std_ReturnType IO_AllFinallyErrorCount_Screen_Display()
{
	Std_ReturnType result = E_OK;
	for(int i=0;i<8;i++)
	{
		if(i==0)  //04/13 i==0增加喇叭的错误统计   //05/15  i==5增加雨刮高速档统计
		{
		    AllFinallyErrorCountDisNum[i][2]=ExtractDigitsDis(ErrorCountDigitItem[i]+ErrorCountDigitItem[9]).GEWEI;
			AllFinallyErrorCountDisNum[i][1]=ExtractDigitsDis(ErrorCountDigitItem[i]+ErrorCountDigitItem[9]).SHIWEI;
			AllFinallyErrorCountDisNum[i][0]=ExtractDigitsDis(ErrorCountDigitItem[i]+ErrorCountDigitItem[9]).BAIWEI;
		}
		if(i==4)  //04/13 i==0增加喇叭的错误统计   //05/15  i==5增加雨刮高速档统计
		{
		    AllFinallyErrorCountDisNum[i][2]=ExtractDigitsDis(ErrorCountDigitItem[i]+ErrorCountDigitItem[10]).GEWEI;
			AllFinallyErrorCountDisNum[i][1]=ExtractDigitsDis(ErrorCountDigitItem[i]+ErrorCountDigitItem[10]).SHIWEI;
			AllFinallyErrorCountDisNum[i][0]=ExtractDigitsDis(ErrorCountDigitItem[i]+ErrorCountDigitItem[10]).BAIWEI;
		}
		else if(i!=0&&i!=4)
		{
			AllFinallyErrorCountDisNum[i][2]=ExtractDigitsDis(ErrorCountDigitItem[i]).GEWEI;
			AllFinallyErrorCountDisNum[i][1]=ExtractDigitsDis(ErrorCountDigitItem[i]).SHIWEI;
			AllFinallyErrorCountDisNum[i][0]=ExtractDigitsDis(ErrorCountDigitItem[i]).BAIWEI;
		}

	}
	switch(Mode_AllFinallyErrorCountUsart_ScreenStep)
	{
	    case AllFinallyErrorCountScreenStep_00:
		     {

								{
							    	        uint8 Cmd[5]={48,48,48,48,0};   //显示奇数会乱码
							    			for(int j=0;j<3;j++)
							    			{
							    				Cmd[j+1]=AllFinallyErrorCountDisNum[Mode_AllFinallyErrorCountUsart_ScreenStep][j];
							    			}
							    			SetTextValue(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,Cmd);
							    			if(Cmd[1]>48||Cmd[2]>48||Cmd[3]>48)  //错误项大于0
							    			{
							    				SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0xF800);  //red
							    			}
							    			else if(Cmd[1]==48&&Cmd[2]==48&&Cmd[3]==48)
							    			{
							    				SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0x0400);  //green、、
							    			}

								}
								if(true==LPTMR0_DELAY_10MS(100)) //可以做延时等待100ms
								{
									Mode_AllFinallyErrorCountUsart_ScreenStep=AllFinallyErrorCountScreenStep_01;

								}
		      }break;
	    case AllFinallyErrorCountScreenStep_01:
		     {
					            {
									uint8 Cmd[5]={48,48,48,48,0};   //显示奇数会乱码
									for(int j=0;j<3;j++)
									{
										Cmd[j+1]=AllFinallyErrorCountDisNum[Mode_AllFinallyErrorCountUsart_ScreenStep][j];
									}
									SetTextValue(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,Cmd);
									if(Cmd[1]>48||Cmd[2]>48||Cmd[3]>48)  //错误项大于0
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0xF800);  //red
									}
									else if(Cmd[1]==48&&Cmd[2]==48&&Cmd[3]==48)
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0x0400);  //green、、
									}
					            }
								if(true==LPTMR0_DELAY_10MS(40)) //可以做延时等待100ms
								{
									Mode_AllFinallyErrorCountUsart_ScreenStep=AllFinallyErrorCountScreenStep_02;

								}
		      }break;
	    case AllFinallyErrorCountScreenStep_02:
		     {
					            {
									uint8 Cmd[5]={48,48,48,48,0};   //显示奇数会乱码
									for(int j=0;j<3;j++)
									{
										Cmd[j+1]=AllFinallyErrorCountDisNum[Mode_AllFinallyErrorCountUsart_ScreenStep][j];
									}
									SetTextValue(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,Cmd);
									if(Cmd[1]>48||Cmd[2]>48||Cmd[3]>48)  //错误项大于0
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0xF800);  //red
									}
									else if(Cmd[1]==48&&Cmd[2]==48&&Cmd[3]==48)
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0x0400);  //green、、
									}
					            }
								if(true==LPTMR0_DELAY_10MS(40)) //可以做延时等待100ms
								{
									Mode_AllFinallyErrorCountUsart_ScreenStep=AllFinallyErrorCountScreenStep_03;

								}
		      }break;
	    case AllFinallyErrorCountScreenStep_03:
		     {
					            {
									uint8 Cmd[5]={48,48,48,48,0};   //显示奇数会乱码
									for(int j=0;j<3;j++)
									{
										Cmd[j+1]=AllFinallyErrorCountDisNum[Mode_AllFinallyErrorCountUsart_ScreenStep][j];
									}
									SetTextValue(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,Cmd);
									if(Cmd[1]>48||Cmd[2]>48||Cmd[3]>48)  //错误项大于0
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0xF800);  //red
									}
									else if(Cmd[1]==48&&Cmd[2]==48&&Cmd[3]==48)
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0x0400);  //green、、
									}
					            }
								if(true==LPTMR0_DELAY_10MS(40)) //可以做延时等待100ms
								{
									Mode_AllFinallyErrorCountUsart_ScreenStep=AllFinallyErrorCountScreenStep_04;

								}
		      }break;
	    case AllFinallyErrorCountScreenStep_04:
		     {
					            {
									uint8 Cmd[5]={48,48,48,48,0};   //显示奇数会乱码
									for(int j=0;j<3;j++)
									{
										Cmd[j+1]=AllFinallyErrorCountDisNum[Mode_AllFinallyErrorCountUsart_ScreenStep][j];
									}
									SetTextValue(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,Cmd);
									if(Cmd[1]>48||Cmd[2]>48||Cmd[3]>48)  //错误项大于0
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0xF800);  //red
									}
									else if(Cmd[1]==48&&Cmd[2]==48&&Cmd[3]==48)
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0x0400);  //green、、
									}
					            }
								if(true==LPTMR0_DELAY_10MS(40)) //可以做延时等待100ms
								{
									Mode_AllFinallyErrorCountUsart_ScreenStep=AllFinallyErrorCountScreenStep_05;

								}
		      }break;
	    case AllFinallyErrorCountScreenStep_05:
		     {
					            {
									uint8 Cmd[5]={48,48,48,48,0};   //显示奇数会乱码
									for(int j=0;j<3;j++)
									{
										Cmd[j+1]=AllFinallyErrorCountDisNum[Mode_AllFinallyErrorCountUsart_ScreenStep][j];
									}
									SetTextValue(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,Cmd);
									if(Cmd[1]>48||Cmd[2]>48||Cmd[3]>48)  //错误项大于0
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0xF800);  //red
									}
									else if(Cmd[1]==48&&Cmd[2]==48&&Cmd[3]==48)
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0x0400);  //green、、
									}
					            }
								if(true==LPTMR0_DELAY_10MS(40)) //可以做延时等待100ms
								{
									Mode_AllFinallyErrorCountUsart_ScreenStep=AllFinallyErrorCountScreenStep_06;

								}
		      }break;
	    case AllFinallyErrorCountScreenStep_06:
		     {
					            {
									uint8 Cmd[5]={48,48,48,48,0};   //显示奇数会乱码
									for(int j=0;j<3;j++)
									{
										Cmd[j+1]=AllFinallyErrorCountDisNum[Mode_AllFinallyErrorCountUsart_ScreenStep][j];
									}
									SetTextValue(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,Cmd);
									if(Cmd[1]>48||Cmd[2]>48||Cmd[3]>48)  //错误项大于0
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0xF800);  //red
									}
									else if(Cmd[1]==48&&Cmd[2]==48&&Cmd[3]==48)
									{
										SetControlBackColor(InterfaceID_AllFinally_TestResults,Mode_AllFinallyErrorCountUsart_ScreenStep+1,0x0400);  //green、、
									}
					            }
								if(true==LPTMR0_DELAY_10MS(40)) //可以做延时等待100ms
								{
									//Mode_AllFinallyErrorCountUsart_ScreenStep=AllFinallyErrorCountScreenStep_07;
									MCU_CPD_TestStateMachineSteps=TestStateMachine_IS_End;
								}
		      }break;
		default:break;

	}
	return result;
}

/**
 *时间：2021.01.25
 *内容：将从总线上解析的CAN和LIN信号显示到串口屏
 * ****/
Std_ReturnType IO_RxCAN_LINToDisplay_Screen_Display()
{
	Std_ReturnType result = E_OK;
	ID1_Section01=0;  //第一页第一部分，错误项统计  //LIN:2 合格  1不合格
	/*CAN_LIN检测状态，报文超时CAN不通。*/
	if((CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==1||RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.CAN_Lin_Detect_State==1)&&(RxCanSignedTimeOut==false))//&&RxCanSignedTimeOut==false
	{
		ID1_Section01+=1;
		SEGGER_RTT_printf(0,"CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State] = %d !\n\n\n\n",CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]);
		/*显示CAN通讯正常*/
		Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,First_TestResultsSerial_01,Display_Qualified);
		/*显示LIN通讯不正常*/
		Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,First_TestResultsSerial_02,Display_DisQualification);
	}
	else if((CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==2||RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.CAN_Lin_Detect_State==2)&&(RxCanSignedTimeOut==false))
	{
		ID1_Section01=0;
		SEGGER_RTT_printf(0,"CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State] = %d !\n\n\n\n",CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]);
		/*显示CAN通讯正常*/
		Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,First_TestResultsSerial_01,Display_Qualified);
		/*显示LIN通讯正常*/
		Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,First_TestResultsSerial_02,Display_Qualified);
	}
	else if(RxCanSignedTimeOut==true)
	{
		ID1_Section01+=2;
		/*显示CAN通讯不正常*/
		Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,First_TestResultsSerial_01,Display_DisQualification);
		/*显示LIN通讯不正常*/
		Self_SetTextValueControlBackColor(InterfaceID_First_TestResults,First_TestResultsSerial_02,Display_DisQualification);

//		SetScreen(InterfaceID_Second_TestResults);
//
//		CurrentMode_CPDDTCurrentTest=Mode_CPDDT_OVER;  //检测通讯都不正常，退出
//		MCU_CPD_TestStateMachineSteps=TestTooling_IO_AllFinallyErrorCount_Screen_Display;
	}

	return result;
}

/**
 *时间：2021.01.26
 *内容：将从总线上解析的开路短路诊断信号显示到串口屏
 * ****/
Std_ReturnType IO_RxCAN_OpenCircuitShortCircuit_Screen_Display()
{
	Std_ReturnType result = E_OK;
	int i=1;
	/**需要在枚举中正常排序，对应屏幕相应的显示界面**/
	/*时间： 1:开路
	 *      2:过载
	 *      3:对地短路
	 * */
	for(i=0,ErrorCountDigitItem[5]=0;i<=RxcomVNDOpenCircuit_LsEnd;i++)
	{
		//if(true==LPTMR0_DELAY_10MS(100))
		{
			if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]==1||CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]==2)  //测的开路信号
			{
					/*显示测试合格*/
					Self_SetTextValueControlBackColor(InterfaceID_Sixth_TestResults,i+1,Display_Qualified);

			}
			else if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]!=1&&CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]!=2) //未测的开路信号
			{
				   ErrorCountDigitItem[5]++;
				   /*显示测试不合格*/
				   Self_SetTextValueControlBackColor(InterfaceID_Sixth_TestResults,i+1,Display_DisQualification);

			}
		}
	}

	for(int i=Rxcom7708ShortCircuit_isStart;i<=RxcomVNDShortCircuit_LsEnd;i++)
	{
		//if(true==LPTMR0_DELAY_10MS(100))

		//优化04/13  CAN通讯正常就显示合格  ；04/14 不能检测的先不显示
		if(CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==1||CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==2)
		{
			if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]==0)  //测的短路信号03/06:未做：检测正常为0
			{
					/*显示测试合格*/
					Self_SetTextValueControlBackColor(InterfaceID_Sixth_TestResults,i+1,Display_Qualified);

			}
			else if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]!=0) //未测的正常信号，短路时显示不合格
			{
				   ErrorCountDigitItem[5]++;
				   /*显示测试不合格*/
				   Self_SetTextValueControlBackColor(InterfaceID_Sixth_TestResults,i+1,Display_DisQualification);

			}
		}
		//****************
		else if(CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]!=1&&CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]!=2)
		{
			if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]!=0)      //非正常信号
			{
			     ErrorCountDigitItem[5]++;
				  /*显示测试不合格*/
				 Self_SetTextValueControlBackColor(InterfaceID_Sixth_TestResults,i+1,Display_DisQualification);
			}
		}
		//****************
	}
	for(int i=RxcomVNDShortCircuit_RL9_U12_C6;i<=RxcomVNDShortCircuit_RL9_U12_D6D7;i++)
	{
		//if(true==LPTMR0_DELAY_10MS(100))
		{
			if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]==1)  //测的短路信号
			{
					/*显示测试合格*/
					Self_SetTextValueControlBackColor(InterfaceID_Sixth_TestResults,i+1,Display_Qualified);

			}
			else if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]!=1) //未测的短路信号
			{
				   ErrorCountDigitItem[5]++;
				   /*显示测试不合格*/
				   Self_SetTextValueControlBackColor(InterfaceID_Sixth_TestResults,i+1,Display_DisQualification);

			}
		}
	}
	return result;
}

/**
 *时间：2021.01.21
 *内容：将读到的油量采集信号显示到串口屏
 * ****/
Std_ReturnType IO_RxCAN_OilMeasurementSensorToDisplay_Screen_Display()
{
	Std_ReturnType result = E_OK;
	ID5_Section01=0;
	/**2:采集正常，3:采集不正常**/
	if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom_PTE22_21_20_PTA14_FuelSenser_F20]==1)
	{
		Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,12,Display_Qualified);
	}
	else if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom_PTE22_21_20_PTA14_FuelSenser_F20]!=1)
	{
		ID5_Section01+=1;
		Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,12,Display_DisQualification);
	}

	if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom_PTE22_PTA14_FuelSenser_F22]==1)
	{
		Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,11,Display_Qualified);
	}
	else if(CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[Rxcom_PTE22_PTA14_FuelSenser_F22]!=1)
	{
		ID5_Section01+=1;
		Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,11,Display_DisQualification);
	}

	return result;
}

/**
 *时间：2021.01.26
 *内容：将12V信号结果显示到串口屏
 * ****/
Std_ReturnType IO_RxCAN_Ails12vOut_G5ToDisplay_Screen_Display()
{
	Std_ReturnType result = E_OK;
	ID5_Section02=0;
	if(RxCAN_Ails12vOut>1800)
	{
		Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,13,Display_Qualified);
	}
	if(RxCAN_Ails12vOut<1800)
	{
		ID5_Section02+=1;
		Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,13,Display_DisQualification);
	}

	return result;
}

/**
 *时间：2021.01.26
 *内容：将4067诊断结果显示到串口屏
 * ****/
Std_ReturnType IO_RxCAN_RxcomHc4067ToDisplay_Screen_Display()
{
	Std_ReturnType result = E_OK;
	int i=0;
	for(i=RxcomHc4067DiagnoseSignalStart,ErrorCountDigitItem[6]=0,ErrorCountDigitItem[10]=0;i<RxcomHc4067DiagnoseSignalIsEnd;i++)
	{
		if(i!=60&&i!=56&&i!=61)
		{
			/**2021.01.26**/
			//1:诊断合格 0:诊断不合格
			if(CPPDT_RxcomHc4067DiagnoseSignal_Stack[i]==1&&CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[i]==0)  //&&CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[i]==0
			{
				Self_SetTextValueControlBackColor(InterfaceID_Seventh_TestResults,i+1,Display_Qualified);
			}
			else if(CPPDT_RxcomHc4067DiagnoseSignal_Stack[i]!=1||CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[i]!=0)  //||CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[i]!=0
			{
				ErrorCountDigitItem[6]++;
				Self_SetTextValueControlBackColor(InterfaceID_Seventh_TestResults,i+1,Display_DisQualification);
			}
		}
		else if(i==60||i==56||i==61)    //04/14 ：不能检测的先不显示
		{
//			if(CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==1||CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==2)
//			{
//				Self_SetTextValueControlBackColor(InterfaceID_Seventh_TestResults,i+1,Display_Qualified);
//			}
//			else if(CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]!=1&&CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]!=2)
//			{
//				ErrorCountDigitItem[6]++;
//				Self_SetTextValueControlBackColor(InterfaceID_Seventh_TestResults,i+1,Display_DisQualification);
//			}
		}
	}
	if(CPPDT_RxcomHc4067DiagnoseSignal_Stack[59]==1&&CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[59]==0)   //&&CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[59]==0
	{
		ErrorCountDigitItem[10]=0;
		Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,14,Display_Qualified);
	}
	else if(CPPDT_RxcomHc4067DiagnoseSignal_Stack[59]!=1||CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[59]!=0)   //||CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[59]!=0
	{
		ErrorCountDigitItem[10]=1;
		Self_SetTextValueControlBackColor(InterfaceID_Fifth_TestResults,14,Display_DisQualification);
	}



	return result;
}

///**总的测试函数**/
Std_ReturnType CPDToolingDown_Test()
{
	Std_ReturnType result = E_OK;

	//此处不应该再设置  MCU_CPD_TestStateMachineSteps//2021.01.20
	switch(MCU_CPD_TestStateMachineSteps)
	{
	    case TestTooling_IO_ClearCMD:
			 {

		    	 FreeMaual_IO_HighLowTestSignalEnableFunctions(IoHwAb_Do_FusePowerRelayHighValid_PTE6_FUSE1_IO,
		    	 				 IoHwAb_Do_FusePowerRelayHighValid_PTE19_FUSE2_IO,IoHwAb_DOutput_High);        //给保险丝供电  0524


				 IO_ClearCMD_Screen_Display();  //清屏 2021.02.24测试合适   ，清屏同时延时，等LIN发出信号

			 }break;
	    case TestTooling_RequestSends_CANLIN_ComStateSignal:
		     {

		    	 CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=1;
		    	 CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=0;
		    	 CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=0;
		    	 CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=0;
		    	 CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=0;
		    	 CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=0;
		    	 CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=0;

		    	 CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=0;
		    	 CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
		    	 CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=0;

		    	 /**04/15没有打开高低有效电平，空采判断高低电平有效信号**/
		    	 for(int i=0;i<CPPDT_HighLowTestMax;i++)
		    	 {
		    		 CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]=CPPDT_RxcomSignedHighLowTestSignal[i];
		    	 }
		    	 //SEGGER_RTT_printf(0,"TestTooling_RequestSends_CANLIN_ComStateSignal d% \n\n",CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]);
		    	 //if(CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==1||CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==0)
		    	 if((CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==2)||(CPPDT_TestOrderTestSignal[CPDDT_RX_CAN_Lin_Detect_State]==1)
		    			 ||RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.CAN_Lin_Detect_State==2
						 ||RxIpduTest_Can_Lin_Switch_Others_State.IpduTest_Can_Lin_Switch_Others_State.CAN_Lin_Detect_State==1)  //报文六秒超时,测试合适  ||
		    	 {
		    		 RxCanSignedTimeOut=false;      //未超时
		    		 MCU_CPD_TestStateMachineSteps=TestTooling_CANLIN_ComStateSignal_SerialPortScreen_Display;
		    		 SetScreen(InterfaceID_First_TestResults);
		    	 }
		    	 else if(true==LPTMR0_DELAY_10MS(1600))  //报文超时5秒  //0425改3秒
		    	 {
		    		 RxCanSignedTimeOut=true;  //报文超时
		    		 MCU_CPD_TestStateMachineSteps=TestTooling_CANLIN_ComStateSignal_SerialPortScreen_Display;
		    		 SetScreen(InterfaceID_First_TestResults);
		    	 }

		     }break;
		case TestTooling_CANLIN_ComStateSignal_SerialPortScreen_Display:
	     	 {

	     		IO_RxCAN_LINToDisplay_Screen_Display();

	     		if(true==LPTMR0_DELAY_10MS(200)) //可以做延时等待  //0425改100M秒
	     		{
	     			//SEGGER_RTT_printf(0,"TestTooling_CANLIN_ComStateSignal_SerialPortScreen_Display \n");
	     			MCU_CPD_TestStateMachineSteps=TestTooling_Sends_HighLowlevelSignal;
	     		}
	     	 }break;
		case TestTooling_Sends_HighLowlevelSignal:
			 {
				RxCanSignedTimeOut=false;

				Open_IO_HighLowTestSignalEnableFunctions();  //2021.01.19测试合适

		    	CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=0;
		    	CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=1;
		    	CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=0;
		    	CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=0;
		    	CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=0;
		    	CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=0;
		    	CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=0;

		    	CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=0;
		    	CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
		    	CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=0;

		    	if(CPPDT_TestOrderTestSignal[CPDDT_RX_Switch_Detect_Flg]==1||true==LPTMR0_DELAY_10MS(400))   //接收到开关诊断完的标志//0425/800//
		    	//if(CPPDT_TestOrderTestSignal[CPDDT_RX_Switch_Detect_Flg]==1)
		    	//if(true==LPTMR0_DELAY_10MS(800))    //0425
		    	{
		    		//SEGGER_RTT_printf(0,"TestTooling_Sends_HighLowlevelSignal \n");
		    		MCU_CPD_TestStateMachineSteps=\
		    				TestTooling_Send_HighLowlevel_SerialPortScreen_Display;
		    	}
			 }break;
		case TestTooling_Send_HighLowlevel_SerialPortScreen_Display:
			 {

				IO_RxHighLowlevelToDisplay_Screen_Display();

				//if(true==LPTMR0_DELAY_10MS(800)) //可以做延时等待
				if(true==LPTMR0_DELAY_10MS(400))  //0425,做延时处理
				{
					ErrorCountDigitItem[0]+=ID1_Section01;

				    MCU_CPD_TestStateMachineSteps=\
				    		TestTooling_Sends_PassCAN_AllDriveNoEnablement_Signal;
				}
			 }break;
		case TestTooling_Sends_PassCAN_AllDriveNoEnablement_Signal:
			 {
				 IO_ReadLowLevelTestAdhesionFunctions();      //2021.02.24  空采判断粘连

				  Clear_IO_HighLowTestSignalEnableFunctions();  //2021.01.19测试合适
				  CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=0;
				  CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=1;
				  CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=0;       //不知道是否打开
				  CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=0;
				  CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=0;   //不知道是否打开
				  CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=0;
				  CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=0;

				  CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=0;
				  CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
				  CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=0;

				  if(true==LPTMR0_DELAY_10MS(400))   //VND检测诊断完成,有瑕疵   05/17  空踩没有返回标志
				  //if(CPPDT_TestOrderTestSignal[CPDDT_RX_VND_Detect_Flg]==1)   //VND检测诊断完成,有瑕疵
				  {

				    //SEGGER_RTT_printf(0,"TestTooling_Sends_PassCAN_AllDriveNoEnablement_Signal \n");
				    MCU_CPD_TestStateMachineSteps=TestTooling_Sends_PassCAN_AllDriveEnablement_Signal;
				  }
			 }break;
		case TestTooling_Sends_PassCAN_AllDriveEnablement_Signal:
		    {
		       IO_ReadLowLevelTestFunctions();      //2021.01.19测试合适 a20
		      // Clear_IO_HighLowTestSignalEnableFunctions();  //2021.01.19测试合适

		       CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=0;
		       CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=0;
		       CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=1;       //不知道是否打开
		       CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=1;
		       CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=1;   //不知道是否打开
		       CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=1;
		       CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=0;

		       CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=0;
		       CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
		       CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=0;

		       if((CPPDT_TestOrderTestSignal[CPDDT_RX_VND_Detect_Flg]==1&&E_OK==IO_ReadLowLevelTestFunctions())||true==LPTMR0_DELAY_10MS(800))   //VND检测诊断完成,有瑕疵 2021/02/26等待时间400有点短
		       //if(CPPDT_TestOrderTestSignal[CPDDT_RX_VND_Detect_Flg]==1)   //VND检测诊断完成,有瑕疵
		       {

		    	   //SEGGER_RTT_printf(0,"TestTooling_Sends_PassCAN_AllDriveEnablement_Signal \n");
		    	   MCU_CPD_TestStateMachineSteps=TestTooling_Send_AllDriveEnablement_SerialPortScreen_Display;
		       }
			}break;

		case TestTooling_Send_AllDriveEnablement_SerialPortScreen_Display:
			{

				IO_ReadLowLevelToDisplay_Screen_Display();

               //if(true==LPTMR0_DELAY_10MS(200))//可以做延迟
			   if(true==LPTMR0_DELAY_10MS(100))//可以做延迟
               {
            	   //SEGGER_RTT_printf(0,"TestTooling__SerialPortScreen_Display_03 \n");
            	   MCU_CPD_TestStateMachineSteps=TestTooling__SerialPortScreen_Display_03;
            	   SetScreen(InterfaceID_Second_TestResults);
               }
			}break;
		case TestTooling__SerialPortScreen_Display_03:
		     {
	            //if(true==LPTMR0_DELAY_10MS(200))//可以做延迟
	            if(true==LPTMR0_DELAY_10MS(100))//可以做延迟
	            {
	            	  //SEGGER_RTT_printf(0,"TestTooling__SerialPortScreen_Display_04 \n");
	            	  MCU_CPD_TestStateMachineSteps=TestTooling__SerialPortScreen_Display_04;
	            	  SetScreen(InterfaceID_Third_TestResults);
	            }
		     }break;
		case TestTooling__SerialPortScreen_Display_04:
		     {

	              //if(true==LPTMR0_DELAY_10MS(200))//可以做延迟
		    	  if(true==LPTMR0_DELAY_10MS(100))//可以做延迟
	              {
	            	  //SEGGER_RTT_printf(0,"TestTooling_Send_AllDriveEnablement_SerialPortScreen_Display \n");
	            	  MCU_CPD_TestStateMachineSteps=TestTooling__SerialPortScreen_Display_05;
	            	  SetScreen(InterfaceID_Fourth_TestResults);
	              }
		     }break;
		case TestTooling__SerialPortScreen_Display_05:
		     {

	              //if(true==LPTMR0_DELAY_10MS(200))//可以做延迟
		    	  if(true==LPTMR0_DELAY_10MS(200))//可以做延迟
	              {
	            	  ErrorCountDigitItem[1]+=ID2_Section01;  //第二页的总错误数需要添加
	            	  //SEGGER_RTT_printf(0,"TestTooling_Send_AllDriveEnablement_SerialPortScreen_Display \n");
	            	  MCU_CPD_TestStateMachineSteps=TestTooling_Sends_OilMeasurementSensorSignal;
	            	  SetScreen(InterfaceID_Fifth_TestResults);
	              }
		     }break;
		case TestTooling_Sends_OilMeasurementSensorSignal:
			 {
                   /**F22和F20的油量全打开**/
//				   IoHwAb_Set_Digital(IoHwAb_Do_HighValid_Fuel_PTE21_F22_IO,IoHwAb_DOutput_High,NULL);
//				   IoHwAb_Set_Digital(IoHwAb_Do_HighValid_Fuel_PTE20_F20_IO,IoHwAb_DOutput_High,NULL);
//				   IoHwAb_Set_Digital(IoHwAb_Do_HighValid_Fuel_PTE22_F22_IO,IoHwAb_DOutput_High,NULL);
//				   IoHwAb_Set_Digital(IoHwAb_Do_HighValid_Fuel_PTA14_F20_IO,IoHwAb_DOutput_High,NULL);

				   CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=0;
				   CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=0;
				   CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=1;
				   CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=1;     //开始VND开路诊断
				   CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=1;
				   CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=1;   //开始7708短路诊断
				   CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=0;

				   CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=1;
				   CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
				   CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=0;


				   //2021.01.19测试合适 单开电阻值107，双开67
				   if(CPPDT_TestOrderTestSignal[CPDDT_RX_FuelSenser_1_Test_Flg]==1||true==LPTMR0_DELAY_10MS(200))//||LPTMR0_10ms_Count%2==0
				   //if(CPPDT_TestOrderTestSignal[CPDDT_RX_FuelSenser_1_Test_Flg]==1)
				   {
					 //SEGGER_RTT_printf(0,"TestTooling_Sends_OilMeasurementSensorSignal \n");
					 MCU_CPD_TestStateMachineSteps=TestTooling_Send_OilMeasurementSensor_SerialPortScreen_Display;
					 SetScreen(InterfaceID_Fifth_TestResults);
				   }

			 }break;
	    case TestTooling_Send_OilMeasurementSensor_SerialPortScreen_Display:
			 {

				 IO_RxCAN_OilMeasurementSensorToDisplay_Screen_Display();
				// if(true==LPTMR0_DELAY_10MS(200))
				 if(true==LPTMR0_DELAY_10MS(100))
				 {
					 //SEGGER_RTT_printf(0,"TestTooling_Send_OilMeasurementSensor_SerialPortScreen_Display \n");
					 MCU_CPD_TestStateMachineSteps=TestTooling_Sends_Collect_Power12VOutSignal;
				 }
			 }break;
		case TestTooling_Sends_Collect_Power12VOutSignal:
			 {
				 convertAdcChan(2);
				 while(adc_complete()==0){}
				 RxCAN_Ails12vOut = read_adc_chx();
				 SEGGER_RTT_printf(0,"RxCAN_Ails12vOut! %d \n\n",RxCAN_Ails12vOut);  //空采集1.2 12V采集1.8左右 24采集 2.5

				 CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=1;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=1;     //开始VND开路诊断
				 CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=1;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=1;   //开始7708短路诊断
				 CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=0;

				 CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=1;


				 if(RxCAN_Ails12vOut>1800)  //电压大于1.8v，持续2秒
				 {
					 SEGGER_RTT_printf(0,"TestTooling_Sends_Collect_Power12VOutSignal>1800 \n");
					 MCU_CPD_TestStateMachineSteps=TestTooling_Send_Collect_Power12VOut_SerialPortScreen_Display;
				 }
				 //else if(RxCAN_Ails12vOut<1800&&true==LPTMR0_DELAY_10MS(200))
				 else if(RxCAN_Ails12vOut<1800&&true==LPTMR0_DELAY_10MS(50))
				 {
					 SEGGER_RTT_printf(0,"TestTooling_Sends_Collect_Power12VOutSignal<1800 \n");
					 MCU_CPD_TestStateMachineSteps=TestTooling_Send_Collect_Power12VOut_SerialPortScreen_Display;
				 }
			 }
			 break;
		case TestTooling_Send_Collect_Power12VOut_SerialPortScreen_Display:
			 {

				  IO_RxCAN_Ails12vOut_G5ToDisplay_Screen_Display();
				  //if(true==LPTMR0_DELAY_10MS(200))
				  if(true==LPTMR0_DELAY_10MS(100))  //0425
				  {
					  ErrorCountDigitItem[4]=ID5_Section02+ID5_Section01+ErrorCountDigitItem[4];  //第五页错误项需要相加

					  //SetScreen(InterfaceID_Sixth_TestResults); //2021.02.03屏蔽
					  SEGGER_RTT_printf(0,"TestTooling_Send_Collect_Power12VOut_SerialPortScreen_Display \n");
					  MCU_CPD_TestStateMachineSteps=TestTooling_Sends_PassCAN_DiagnoseOpenCircuit_AllDriveEnablement_Signal;

					 //MCU_CPD_TestStateMachineSteps=TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_SerialPortScreen_Display;
				  }
			 }
			 break;
		case TestTooling_Sends_PassCAN_DiagnoseOpenCircuit_AllDriveEnablement_Signal:
		    {
//		          FreeMaual_IO_HighLowTestSignalEnableFunctions(IoHwAb_Do_HighValidRelay_OpenCircuit_DIAGNOSE1_Start,
//		        		  IoHwAb_Do_HighValidRelay_PTC7_DIAGNOSE3_IO,IoHwAb_DOutput_High);    //给开路继电器，打开七路负载

		          CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=0;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=0;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=1;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=1;     //开始VND开路诊断
		          CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=1;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=1;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=0;

		          CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=0;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=0;


		          //if(true==LPTMR0_DELAY_10MS(200))
		          if(true==LPTMR0_DELAY_10MS(100))  //0425
		          {
		        	  SEGGER_RTT_printf(0,"TestTooling_Sends_PassCAN_DiagnoseOpenCircuit_AllDriveEnablement_Signal \n");
		        	  MCU_CPD_TestStateMachineSteps=TestTooling_Send_DiagnoseOpenCircuit_AllDriveEnablement_SerialPortScreen_Display;
		          }
		    }break;
		case TestTooling_Send_DiagnoseOpenCircuit_AllDriveEnablement_SerialPortScreen_Display:
	        {
                 /**2021.01.26预留开路诊断和短路诊断一块显示**/
	        	  SEGGER_RTT_printf(0,"TestTooling_Send_DiagnoseOpenCircuit_AllDriveEnablement_SerialPortScreen_Display \n");
			 	  MCU_CPD_TestStateMachineSteps=TestTooling_Sends_PassCAN_DiagnoseShortCircuit_AllDriveEnablement_Signal;
			 }break;

		case TestTooling_Sends_PassCAN_DiagnoseShortCircuit_AllDriveEnablement_Signal:
		     {
//		    	  FreeMaual_IO_HighLowTestSignalEnableFunctions(IoHwAb_Do_HighValidShortCircuit_DIAGNOSE1_Start,
//		    			    		  IoHwAb_Do_HighValidShortCircuit_DIAGNOSE1_End,IoHwAb_DOutput_High);        //给短路继电器
		          CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=0;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=0;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=1;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=1;     //开始VND开路诊断
		          CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=1;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=1;   //开始7708短路诊断
		          CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=0;

		          CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=0;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
		          CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=0;


		    	 //if(CPPDT_TestOrderTestSignal[CPDDT_RX_VND_Detect_Flg]==1||true==LPTMR0_DELAY_10MS(500))
		         if((CPPDT_TestOrderTestSignal[CPDDT_RX_VND_Detect_Flg]==1||true==LPTMR0_DELAY_10MS(400))&&LPTMR0_SPE_DELAY_10MS(200)) //0514 最少等待1S
		         {
		    		 SEGGER_RTT_printf(0,"TestTooling_Sends_PassCAN_DiagnoseShortCircuit_AllDriveEnablement_Signal \n");
		    		 MCU_CPD_TestStateMachineSteps=TestTooling_Send_DiagnoseShortCircuit_AllDriveEnablement_SerialPortScreen_Display;

		    		 for(int i=0;i<RxcomVNDOpenCircuitShortCircuitMax;i++)  //预留存放
		    		 {
		    			 CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]=CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[i];
		    		 }

		    		 SetScreen(InterfaceID_Sixth_TestResults);
		    	 }
			 }break;
		case TestTooling_Send_DiagnoseShortCircuit_AllDriveEnablement_SerialPortScreen_Display:
		     {

                 /**2021.01.26**/
		    	 IO_RxCAN_OpenCircuitShortCircuit_Screen_Display();
		    	 //if(true==LPTMR0_DELAY_10MS(600))
		    	 if(true==LPTMR0_DELAY_10MS(200)&&(E_OK==IO_RxCAN_OpenCircuitShortCircuit_Screen_Display()))//      05/17
		    	 {

			         SEGGER_RTT_printf(0,"TestTooling_Send_DiagnoseShortCircuit_AllDriveEnablement_SerialPortScreen_Display \n");
					 MCU_CPD_TestStateMachineSteps=TestTooling_Sends_PassCAN_Hc4067_PowerDiagnose__Signal;
					 SetScreen(InterfaceID_Sixth_TestResults);

		    	 }
			 }break;
		case TestTooling_Sends_PassCAN_Hc4067_PowerDiagnose__Signal:
			 {

				 CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=1;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=1;     //开始VND开路诊断
				 CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=1;
			     CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=1;   //开始7708短路诊断
				 CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=1;

				 CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=0;

				//if(CPPDT_TestOrderTestSignal[CPDDT_RX_HC4067_Detect_Flg]==1||true==LPTMR0_DELAY_10MS(600))
				 if((CPPDT_TestOrderTestSignal[CPDDT_RX_HC4067_Detect_Flg]==1&&true==LPTMR0_DELAY_10MS(200))||LPTMR0_SPE_DELAY_10MS(600))
				 //if(CPPDT_TestOrderTestSignal[CPDDT_RX_VND_Detect_Flg]==1)
				 {
				   //SetScreen(InterfaceID_Seventh_TestResults);
				   SEGGER_RTT_printf(0,"TestTooling_Sends_PassCAN_Hc4067_PowerDiagnose__Signal \n");
				   MCU_CPD_TestStateMachineSteps=TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_EmptyCollection_Signal;
				   //SetScreen(InterfaceID_Seventh_TestResults);

				   for(int i=0;i<RxcomRxcomHc4067DiagnoseMax;i++)
				   {
					   CPPDT_RxcomHc4067DiagnoseSignal_Stack[i]=CPPDT_RxcomHc4067DiagnoseSignal[i];
				   }
				 }

			 }break;
		case TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_EmptyCollection_Signal:
			 {

				FreeMaual_IO_HighLowTestSignalEnableFunctions(IoHwAb_Do_FusePowerRelayHighValid_PTE6_FUSE1_IO,
				 	IoHwAb_Do_FusePowerRelayHighValid_PTE19_FUSE2_IO,IoHwAb_DOutput_Low);        //给保险丝断电，关闭全驱

				 CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=0;     //开始VND开路诊断
				 CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=0;
			     CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=0;   //开始7708短路诊断
				 CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=0;

				 CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=0;


				 if(true==LPTMR0_DELAY_10MS(200))
				 {
				   //SetScreen(InterfaceID_Seventh_TestResults);
				   SEGGER_RTT_printf(0,"TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_EmptyCollection_Signal \n");
				   MCU_CPD_TestStateMachineSteps=TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_EmptyCollection_Result;
				   //SetScreen(InterfaceID_Seventh_TestResults);
				 }

			 }break;
		case TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_EmptyCollection_Result:
			 {


				 CPPDT_TestOrderTestSignal[CPDDT_TX_Can_Lin_State_Test_Order]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_Switch_And_Others_Test_Order]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_VND_ON_Order]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_VND_Test_Order]=1;     //开始VND开路诊断
				 CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_ON_Order]=0;
			     CPPDT_TestOrderTestSignal[CPDDT_TX_NVC_7708_Test_Order]=1;   //开始7708短路诊断   0524 实际测试需要打开的
				 CPPDT_TestOrderTestSignal[CPDDT_TX_HC_4067_Test_Order]=1;

				 CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_1_Test_Oreder]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_FuelSenser_2_Test_Oreder]=0;
				 CPPDT_TestOrderTestSignal[CPDDT_TX_PowerON_12V_Output_Oreder]=0;


				 if((CPPDT_TestOrderTestSignal[CPDDT_RX_HC4067_Detect_Flg]==1&&true==LPTMR0_DELAY_10MS(200))||LPTMR0_SPE_DELAY_10MS(600))
				 {

				   SetScreen(InterfaceID_Seventh_TestResults);
				   SEGGER_RTT_printf(0,"TestTooling_Sends_PassCAN_Hc4067_PowerDiagnose__Signal \n");
				   MCU_CPD_TestStateMachineSteps=TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_SerialPortScreen_Display;
				   SetScreen(InterfaceID_Seventh_TestResults);

				   for(int i=0;i<RxcomRxcomHc4067DiagnoseMax;i++)
				   {
					   CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[i]=CPPDT_RxcomHc4067DiagnoseSignal[i];
				   }
				 }

			 }break;
		case TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_SerialPortScreen_Display:
			 {
				  IO_RxCAN_RxcomHc4067ToDisplay_Screen_Display();  //2021.02.03屏蔽

				 // if(true==LPTMR0_DELAY_10MS(500))
				  if(true==LPTMR0_DELAY_10MS(500)&&E_OK==IO_RxCAN_RxcomHc4067ToDisplay_Screen_Display())    //0517
				  {
					  SetScreen(InterfaceID_AllFinally_TestResults);
				      SEGGER_RTT_printf(0,"TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_SerialPortScreen_Display \n");

				      IoHwAb_Set_Digital(IoHwAb_Do_HighValid_PTB11_PowerSupply,IoHwAb_DOutput_Low,NULL);  //给装置板下30和B+电

				      FreeMaual_IO_HighLowTestSignalEnableFunctions(IoHwAb_Do_FusePowerRelayHighValid_PTE6_FUSE1_IO,
				      				 	IoHwAb_Do_FusePowerRelayHighValid_PTE19_FUSE2_IO,IoHwAb_DOutput_Low);        //给保险丝下电
				      MCU_CPD_TestStateMachineSteps=TestTooling_IO_AllFinallyErrorCount_Screen_Display;

//				      FreeMaual_IO_HighLowTestSignalEnableFunctions(IoHwAb_Do_HighValidShortCircuit_DIAGNOSE1_Start,
//				      		    		IoHwAb_Do_HighValidShortCircuit_DIAGNOSE1_End,IoHwAb_DOutput_Low);        //给短路继电器下电

				  }

			 }break;
		case TestTooling_IO_AllFinallyErrorCount_Screen_Display:
		     {
		    	    IO_AllFinallyErrorCount_Screen_Display();
		     }
		case TestStateMachine_IS_End:
			 {

				 //if(true==LPTMR0_DELAY_10MS(300))
				 if(true==LPTMR0_DELAY_10MS(100))  //0425
				 {
					  SEGGER_RTT_printf(0,"TestStateMachine_IS_End \n");
					  if(ErrorCountDigitItem[0]==0&&ErrorCountDigitItem[1]==0&&ErrorCountDigitItem[2]==0&&ErrorCountDigitItem[3]==0&&\
							  ErrorCountDigitItem[4]==0&&ErrorCountDigitItem[5]==0&&ErrorCountDigitItem[6]==0)
					  {
						  CurrentMode_CPDDTCurrentTest=Mode_CPDDT_OVER;
						  Mode_ClearUsart_ScreenStep=ClearScreenStep_Init;  //清屏
						  MCU_IoHwAb_Di_ReadLowLevel_Step=IoHwAb_Di_ReadLowLevel_Init; //多次采集电平
						  Mode_AllFinallyErrorCountUsart_ScreenStep=AllFinallyErrorCountScreenStep_Init;


					  }
					  else
					  {
						  CurrentMode_CPDDTCurrentTest=Mode_CPDDT_ERROR;
						  Mode_ClearUsart_ScreenStep=ClearScreenStep_Init;  //清屏
						  MCU_IoHwAb_Di_ReadLowLevel_Step=IoHwAb_Di_ReadLowLevel_Init;  //多次采集电平
						  Mode_AllFinallyErrorCountUsart_ScreenStep=AllFinallyErrorCountScreenStep_Init;
					  }

				 }

			 }break;

		default:break;
	}

	return result;
}


