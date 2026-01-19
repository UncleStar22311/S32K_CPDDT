/*
 * IoHwAb_Dio.h
 *
 *  Created on: 2020年9月25日
 *      Author: liangzhixing
 */

#ifndef IOHWAB_DIO_H_
#define IOHWAB_DIO_H_
#include <stdint.h>
#include "ulitity.h"
#include "ArrayStringDisplayTextModule.h"

#define E_OK      0x00
#define E_NOT_OK    0x01
#define NULL   ((void *)0)

typedef unsigned char Std_ReturnType;
typedef unsigned char Test_Io_Steps;
#define ReadLevelResultArray_Num  48U

extern uint8_t ReadLevelResultArray[ReadLevelResultArray_Num];
extern uint8_t ReadLevelResultArray_01[ReadLevelResultArray_Num];
extern uint8_t ReadLevelResultArray_02[ReadLevelResultArray_Num];
extern uint8_t ReadLevelResultArray_03[ReadLevelResultArray_Num];

extern uint8_t ReadLevelAdhesionResultArray[ReadLevelResultArray_Num];
extern uint8_t CurrentTestValue;
extern uint8_t TestReadValue;
extern uint8_t *TransferValueTest;

extern int RxCAN_Ails12vOut;
extern _Bool RxCanSignedTimeOut;

//05/24  FOR循环结束信号
extern int  IO_ReadLowLevelTestFunctions_ResultSingnal;
extern int ID1_Section01;
extern int ID2_Section01;
extern int ID5_Section01;
extern int ID5_Section02;

/**2021.01.29添加**/
#define CPPDT_HighLowTestMax 17u
#define CPPDT_TestOrderMax  16u
#define RxcomVNDOpenCircuitShortCircuitMax  48
#define RxcomRxcomHc4067DiagnoseMax  64
///**高低电平报文信号**/
extern uint8  CPPDT_RxcomSignedHighLowTestSignal[CPPDT_HighLowTestMax];
//高低电平空采回读信号  04/15
extern uint8  CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[CPPDT_HighLowTestMax];
/**测试命令报文信号**/
extern  uint8  CPPDT_TestOrderTestSignal[CPPDT_TestOrderMax];
/**测试VND诊断结果信号**/
extern uint8  CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[RxcomVNDOpenCircuitShortCircuitMax];
/**测试Hc4067诊断结果信号**/
extern uint8  CPPDT_RxcomHc4067DiagnoseSignal[RxcomRxcomHc4067DiagnoseMax];

/**测试VND诊断栈预留  05/14**/
extern uint8  CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[RxcomVNDOpenCircuitShortCircuitMax];
/**测试Hc4067诊断结果信号预留**/
extern uint8  CPPDT_RxcomHc4067DiagnoseSignal_Stack[RxcomRxcomHc4067DiagnoseMax];
/**测试Hc4067诊断空踩信号**/
extern uint8  CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[RxcomRxcomHc4067DiagnoseMax];
/*
*时间：2020.09.26
*功能：函数参数，设置读写的电平类型
*函数名：IoHwAb_LevelType
*/
typedef enum
{
    //Output level mode
     IoHwAb_DOutput_Low=0,
     IoHwAb_DOutput_High,
	 IoHwAb_DOutput_ClearLevel,
	  //Read level mode
	 IoHwAb_DIntput_ReadLevel,
	 IoHwAb_DO_OFF,
	 IoHwAb_DO_ON,

     IoHwAb_DO_Reset,
} IoHwAb_LevelType;


/*
*时间：2020.09.26
*功能：函数参数，设置读写的电平值
*函数名：IoHwAb_LevelValue
*/
typedef enum IoHwAb_LevelValue
{
	 IoHwAb_DIntput_Readvalue=0,
	 IoHwAb_DIntput_ReadLevel_OFF=IoHwAb_DIntput_Readvalue,
	 IoHwAb_DIntput_ReadLevel_ON,

     IoHwAb_Dio_Reset,
}IoHwAb_LevelValue;


 /**定义信号的引脚编号**/
typedef enum IoHwAb_ChannelType
{
 	 /**高驱输出信号索引**/
	 IoHwAb_Do_HighValid_PTB11_PowerSupply,  //待检测板供电  		30 U1-1、U1-2、U1-3 B+ U8-3、U8-4

 	 IoHwAb_Do_HighValid_Start = 1,
 	 IoHwAb_Do_HighValid_PTA8_BrakeSwitch_KEY=IoHwAb_Do_HighValid_Start,  //F7 U7-3
	 IoHwAb_Do_HighValid_PTA9_KEY_IN,  //B1  U8-14
 	 IoHwAb_Do_HighValid_PTA11_KEY_R,   //B2  U8-13
	 IoHwAb_Do_HighValid_PTA12_KEY_ON,  //B4   U8-7
	 IoHwAb_Do_HighValid_PTE25_KEY_Add15,  //B5 U8-6
	 IoHwAb_Do_HighValid_PTE24_F8_CTR,   //U7-2
	 IoHwAb_Do_LowValid_PTA13_HORN_CTR,   //喇叭低有效使能,驱动高电平  U4-16 0v
	 IoHwAb_Do_HighValid_PTE23_F9_CTR,    //U7-1
	 IoHwAb_Do_HighValid_End=IoHwAb_Do_HighValid_PTE23_F9_CTR,

	 IoHwAb_Do_FusePowerRelayHighValid_PTE6_FUSE1_IO,  //A15 U1-12保险丝供电，除过这两个，还有四个电源继电器上也有分配
	 IoHwAb_Do_FusePowerRelayHighValid_PTE19_FUSE2_IO,  //G10  U3-4

	 IoHwAb_Do_HighValid_Fuel_PTE22_F22_IO,  //油量模拟电阻，F22  U2-14
	 IoHwAb_Do_HighValid_Fuel_PTE21_F22_IO,
	 IoHwAb_Do_HighValid_Fuel_PTA14_F20_IO,   //油量模拟电阻，F20 U2-16
	 IoHwAb_Do_HighValid_Fuel_PTE20_F20_IO,

	 IoHwAb_Do_HighValidRelay_OpenCircuit_DIAGNOSE1_Start,
	 IoHwAb_Do_HighValidRelay_PTB8_DIAGNOSE1_IO=IoHwAb_Do_HighValidRelay_OpenCircuit_DIAGNOSE1_Start, //诊断开路信号
	 IoHwAb_Do_HighValidRelay_PTA1_DIAGNOSE2_IO,
	 IoHwAb_Do_HighValidRelay_PTC7_DIAGNOSE3_IO,
	 IoHwAb_Do_HighValidRelay_PTD29_DIAGNOSE4_IO,
	 IoHwAb_Do_HighValidRelay_PTD28_DIAGNOSE5_IO,
	 IoHwAb_Do_HighValidRelay_PTA16_DIAGNOSE6_IO,
	 IoHwAb_Do_HighValidRelay_PTC6_DIAGNOSE7_IO,
	 IoHwAb_Do_HighValidRelay_OpenCircuit_DIAGNOSE1_End=IoHwAb_Do_HighValidRelay_PTC6_DIAGNOSE7_IO,

	 IoHwAb_Do_HighValidShortCircuit_DIAGNOSE1_Start,
	 IoHwAb_Do_HighValid_PTD30_DIAGNOSE8_IO=IoHwAb_Do_HighValidShortCircuit_DIAGNOSE1_Start,   //诊断8、9为短路信号
	 IoHwAb_Do_HighValid_PTA15_DIAGNOSE9_IO,
	 IoHwAb_Do_HighValidShortCircuit_DIAGNOSE1_End=IoHwAb_Do_HighValid_PTA15_DIAGNOSE9_IO,

	 /**低驱输出信号索引**/
	 IoHwAb_Do_LowValid_PTC30_LED1,
	 IoHwAb_Do_LowValid_PTA7_LED2,

	 IoHwAb_Do_LowValid_Start,
	 IoHwAb_Do_LowValid_PTC10_C4_CTR=IoHwAb_Do_LowValid_Start,   //U8-5
	 IoHwAb_Do_LowValid_PTC27_F3_CTR,   //U7-7 0.27V
	 IoHwAb_Do_LowValid_PTB1_F6_CTR,    //U7-4
	 IoHwAb_Do_LowValid_PTB0_F5_CTR,    //U7-5
	 IoHwAb_Do_LowValid_PTC28_G7_CTR,   //U7-17
	 IoHwAb_Do_LowValid_PTC9_G9_CTR,    //U7-15
	 IoHwAb_Do_LowValid_PTC8_F4_CTR,     //U7-6
	 IoHwAb_Do_LowValid_PTC29_G8_CTR,    //U7-16
	 IoHwAb_Do_LowValid_End=IoHwAb_Do_LowValid_PTC29_G8_CTR,

	 /**读低电平信号索引**/
	 IoHwAb_Di_ReadLowLevelValid_StartButton_PTA6_Start_Check,    //开始检测按钮
	 IoHwAb_Di_ReadLowLevelValidStart,  //35
	 IoHwAb_Di_ReadLowLevelValid_PTE16_A6_IndoorPower_OUT=IoHwAb_Di_ReadLowLevelValidStart,  //U1-19
	 IoHwAb_Di_ReadLowLevelValid_PTE15_A12_TXJ_OUT,  //U1-7
	 IoHwAb_Di_ReadLowLevelValid_PTD1_A9_TPMS_OUT,  //U1-5
	 IoHwAb_Di_ReadLowLevelValid_PTD0_C16_RCU_OUT,   //U6-18
	 IoHwAb_Di_ReadLowLevelValid_PTE11_D2_AfterLight_OUT, //U2-2
	 IoHwAb_Di_ReadLowLevelValid_PTE10_D12_SprayMachine_OUT,  //U2-6
	 IoHwAb_Di_ReadLowLevelValid_PTE13_B7_LeftPositionLamp_OUT,  //U1-22
	 IoHwAb_Di_ReadLowLevelValid_PTA25_B8_RightPositionLamp_OUT,  //U6-1
	 IoHwAb_Di_ReadLowLevelValid_PTA26_J10_GUALeftTurnSignal_OUT,  //U3-15
	 IoHwAb_Di_ReadLowLevelValid_PTE14_J1_GUARightTurnSignal_OUT,  //U8-2
	 IoHwAb_Di_ReadLowLevelValid_PTE3_J13_RightRearTurnSignal_OUT,  //U3-5
	 IoHwAb_Di_ReadLowLevelValid_PTE12_J18_LeftRearTurnSignal_OUT,  //U3-6
	 IoHwAb_Di_ReadLowLevelValid_PTD17_A17_TurnVoice_OUT,  //U1-17
	 IoHwAb_Di_ReadLowLevelValid_PTD16_G6_EPB_OUT,   //之前是PTA29，调换到PTD16 //U7-18
	 IoHwAb_Di_ReadLowLevelValid_PTD15_A11_GW_OUT,  //U1-6
	 IoHwAb_Di_ReadLowLevelValid_PTE9_C5_AMT_OUT,   //U6-20
	 IoHwAb_Di_ReadLowLevelValid_PTB20_C10_AfterPositionLamp_OUT, //U6-11
	 IoHwAb_Di_ReadLowLevelValid_PTB21_D8_BrakeSwitchPower_OUT,   //u2-3
	 IoHwAb_Di_ReadLowLevelValid_PTE8_C15_BrakeLamp_OUT,  //U6-16
	 IoHwAb_Di_ReadLowLevelValid_PTB5_C17_RearFogLamp_OUT, //U6-17
	 IoHwAb_Di_ReadLowLevelValid_PTB4_J7_RightSideTurnSignal_OUT, //U3-18
	 IoHwAb_Di_ReadLowLevelValid_PTD7_J6_LeftSideTurnSignal_OUT, //U3-19
	 IoHwAb_Di_ReadLowLevelValid_PTD6_B16_RightAssistYuanLEDsignal_OUT,  //u6-5
	 IoHwAb_Di_ReadLowLevelValid_PTD5_B6_RightDaytimeRuning_OUT, //u6-6
	 IoHwAb_Di_ReadLowLevelValid_PTC1_C18_ECAS_OUT, //u6-19
	 IoHwAb_Di_ReadLowLevelValid_PTD10_C6_ABS_OUT, //u6-22
	 IoHwAb_Di_ReadLowLevelValid_PTD11_D6_TakePower_OUT,  //u2-1
	 IoHwAb_Di_ReadLowLevelValid_PTD12_J9_Backlight_OUT, //u3-16
	 IoHwAb_Di_ReadLowLevelValid_PTC17_B9_Left_high_beam_OUT,  //2021/01/15新增 u6-2
	 IoHwAb_Di_ReadLowLevelValid_PTD8_C7_LinPower_OUT, //u6-21
	 IoHwAb_Di_ReadLowLevelValid_PTD9_A14_LeftFrontFogLamp_OUT,  //u1-11
     IoHwAb_Di_ReadLowLevelValid_PTC0_A19_LeftAuxiliaryHighBeam_OUT, //u1-14
	 IoHwAb_Di_ReadLowLevelValid_PTB23_J11_HighDrive_OUT, //u3-14
	 IoHwAb_Di_ReadLowLevelValid_PTC15_J8_IndoorLEDSignal_OUT, //u3-17
	 IoHwAb_Di_ReadLowLevelValid_PTB22_J5_ElectroMagneticPowerSignal_OUT, //u3-20
	 IoHwAb_Di_ReadLowLevelValid_PTC16_J4_ElectroMagneticPowerSignalyuliu_OUT,//u3-21
	 IoHwAb_Di_ReadLowLevelValid_PTB27_A18_RightLowbeam_OUT,//u1-13
	 IoHwAb_Di_ReadLowLevelValid_PTB3_A20_LeftLowBeam_OUT, //u1-15
	 IoHwAb_Di_ReadLowLevelValid_PTB25_C8_RightHighBeam_OUT, //u6-9
	 IoHwAb_Di_ReadLowLevelValid_PTC14_C9_BackupLight_OUT, //u6-10
	 IoHwAb_Di_ReadLowLevelValid_PTB28_B14_LeftDaytimeRunningLights_OUT,//u6-3
	 IoHwAb_Di_ReadLowLevelValid_PTB2_B15_RightFrontFogLamp_OUT,//u6-4
	 IoHwAb_Di_ReadLowLevelValid_PTB29_J3_RightTurnSignal_OUT,//u3-22
	 IoHwAb_Di_ReadLowLevelValid_PTC13_J2_LeftTurnSignal_OUT, //u8-1
	 IoHwAb_Di_ReadLowLevelValid_PTC11_F1LC_CHK_OUT,  //u7-9
	 IoHwAb_Di_ReadLowLevelValid_PTC23_F13LB_CHK_OUT, //u7-8
	 IoHwAb_Di_ReadLowLevelValid_PTC19_F1_GEN_OUT,  //u4-10
	 IoHwAb_Di_ReadLowLevelValid_PTC12_D14_FrontledClean_OUT,//u2-8
	 IoHwAb_Di_ReadLowLevelValidEnd=IoHwAb_Di_ReadLowLevelValid_PTC12_D14_FrontledClean_OUT,

 	 /**通讯信号索引，一般不使用**/
	 IoHwAb_Communication_Uart2_Start,
	 IoHwAb_Communication_Uart2_Downloader_Tx_PTA29=IoHwAb_Communication_Uart2_Start,
	 IoHwAb_Communication_Uart2_Downloader_Rx_PTA30,
	 IoHwAb_Communication_Uart2_Downloader_OK_PTA31,
	 IoHwAb_Communication_Uart2_Downloader_NG_PTC2,
	 IoHwAb_Communication_Uart2_Downloader_BUSY_PTC3,
	 IoHwAb_Communication_Uart2_End=IoHwAb_Communication_Uart2_Downloader_BUSY_PTC3,



   	 IoHwAb_Communication_Uart1_Start,
	 IoHwAb_Communication_Uart1_LCD_TX_PTD13=IoHwAb_Communication_Uart1_Start,
	 IoHwAb_Communication_Uart1_LCD_RX_PTD14,
	 IoHwAb_Communication_Uart1_LCD__BUSY_PTB18,
	 IoHwAb_Communication_Uart1_End=IoHwAb_Communication_Uart1_LCD__BUSY_PTB18,

	 IoHwAb_Communication_LIN_Uart0_Start,
	 IoHwAb_Communication_LIN_Uart0_PTA28_LIN_RX=IoHwAb_Communication_LIN_Uart0_Start,
	 IoHwAb_Communication_LIN_Uart0_PTA27_LIN_TX,
	 IoHwAb_Communication_LIN_Uart0_PTE0_LIN_STB_IO,
	 IoHwAb_Communication_LIN_Uart0_End=IoHwAb_Communication_LIN_Uart0_PTE0_LIN_STB_IO,

	 IoHwAb_Communication_CAN0_Start,
	 IoHwAb_Communication_CAN0_PTA0_TJA1043_STB=IoHwAb_Communication_CAN0_Start,
	 IoHwAb_Communication_CAN0_PTE2_TJA1043_EN,
	 IoHwAb_Communication_Di_CAN0_PTE1_TJA1043_ERR,   //错误和开机指示输出
	 IoHwAb_Communication_PTE4_CAN_RX,
	 IoHwAb_Communication_PTE5_CAN_TX,
	 IoHwAb_Communication_CAN0_End=IoHwAb_Communication_PTE5_CAN_TX,

	 IoHwAb_Reserved_PTD24_PWM_OUT_CHK,
	 IoHwAb_PTB9_DEMO_PowerEnable,
	 IoHwAb_Reserved_PTA2_ADC1_Add12V_OUT,    //采集12V输出电压，测得电压为2V  //u7-19

} IoHwAb_ChannelType;


typedef enum Read_Write_TestStateMachineSteps
{


	IO_TestStateMachine_IS_Init=-1,
   	IO_TestStateMachine_IS_State=0,
	/**2021.01.21空负载自检**/
//	TestTooling_SelfCheck,
//	TestTooling_SelfCheckResult_SerialPortScreen_Display,
	TestTooling_IO_ClearCMD=IO_TestStateMachine_IS_State,
	/**2021.01.19检测通讯状态信号***/
	TestTooling_RequestSends_CANLIN_ComStateSignal,
	TestTooling_CANLIN_ComStateSignal_SerialPortScreen_Display,

	/**首先检测硬线的低驱和高驱信号，通过CAN回传**/
   	TestTooling_Sends_HighLowlevelSignal,
   	//TestTooling_ReadBack_PassCAN_HighLowlevelSignal,
   	TestTooling_Send_HighLowlevel_SerialPortScreen_Display,

	/**通过CAN发送配电使能信号，通过读电平回传**/
//   	TestTooling_Sends_PassCAN_EnableOutputPowerDistribution_Signal,
//   	//TestTooling_ReadBack_PassIoPin_EnableOutputPowerDistribution_LowlevelSignal,
//   	TestTooling_Send_EnableOutputPowerDistribution_SerialPortScreen_Display,




	TestTooling_Sends_PassCAN_AllDriveNoEnablement_Signal,
	/**通过CAN发送所有驱动输出使能信号，通过读电平回传**/
	TestTooling_Sends_PassCAN_AllDriveEnablement_Signal,
//	//TestTooling_ReadBack_PassIoPin_AllDriveEnablement_LowlevelSignal,
	TestTooling_Send_AllDriveEnablement_SerialPortScreen_Display,

	/**0205串口屏显示加延时***/
	TestTooling__SerialPortScreen_Display_03,
	TestTooling__SerialPortScreen_Display_04,
	TestTooling__SerialPortScreen_Display_05,



	/**打开诊断开路，通过CAN发送所有驱动输出使能信号，通过CAN回传诊断状态**/
	TestTooling_Sends_PassCAN_DiagnoseOpenCircuit_AllDriveEnablement_Signal,
	//TestTooling_ReadBack_PassIoPin_DiagnoseOpenCircuit_AllDriveEnablement_LowlevelSignal,
	TestTooling_Send_DiagnoseOpenCircuit_AllDriveEnablement_SerialPortScreen_Display,

	/**打开诊断短路路，通过CAN发送所有驱动输出使能信号，通过CAN回传诊断状态**/
	TestTooling_Sends_PassCAN_DiagnoseShortCircuit_AllDriveEnablement_Signal,
	//TestTooling_ReadBack_PassIoPin_DiagnoseShortCircuit_AllDriveEnablement_LowlevelSignal,
	TestTooling_Send_DiagnoseShortCircuit_AllDriveEnablement_SerialPortScreen_Display,

	/**油量传感器诊断状态**/
	TestTooling_Sends_OilMeasurementSensorSignal,
	//TestTooling_ReadBack_PassCAN_OilMeasurementSensorSignal,
	TestTooling_Send_OilMeasurementSensor_SerialPortScreen_Display,

	/**12V电源输出采集状态**/
	TestTooling_Sends_Collect_Power12VOutSignal,
	TestTooling_Send_Collect_Power12VOut_SerialPortScreen_Display,


	/**打开Hc4067的所有电源，请求诊断**/
	TestTooling_Sends_PassCAN_Hc4067_PowerDiagnose__Signal,
	TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_EmptyCollection_Signal,
	TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_EmptyCollection_Result,
	TestTooling_Send_PassCAN_Hc4067_PowerDiagnose_SerialPortScreen_Display,
	TestTooling_IO_AllFinallyErrorCount_Screen_Display,
   	TestStateMachine_IS_End,

}Read_Write_TestStateMachineSteps_Type;


/*时间：2021.01.18
 * 当前测试模式类型
 * 每次程序只能存在一种模式
 * */

typedef enum CurrentTestMode
{
	Mode_CPDDT_Init=0,
	Mode_CPDDT_Flash_PROGRAMER,
	Mode_CPDDT_TEST_PROGRAMER,
	Mode_CPDDT_OVER,
	Mode_CPDDT_ERROR,
	Mode_CPDDT_INIT,

}Mode_CPDDTCurrentTest_Type;

/*时间：2021.02.24
 * 当前清屏步骤，解决指令过多，串口屏阻塞
 *
 * */
typedef enum ClearScreenStep
{
	ClearScreenStep_Init=0,
	ClearScreenStep_01=ClearScreenStep_Init,
	ClearScreenStep_02,
	ClearScreenStep_03,
	ClearScreenStep_04,
	ClearScreenStep_05,
	ClearScreenStep_06,

}Mode_ClearScreenStep;



/*时间：2021.05.19
 * 当前清屏步骤，解决指令过多，串口屏阻塞
 *
 * */
typedef enum IoHwAb_Di_ReadLowLevel_Step
{
	IoHwAb_Di_ReadLowLevel_Init=0,
	IoHwAb_Di_ReadLowLevel_01=IoHwAb_Di_ReadLowLevel_Init,
	IoHwAb_Di_ReadLowLevel_02,
	IoHwAb_Di_ReadLowLevel_03,
	IoHwAb_Di_ReadLowLevel_statistical,


}IoHwAb_Di_ReadLowLevel_Step;

/*时间：2021.02.24
 * 当前最后一步显示检测结果步骤，解决指令过多，串口屏阻塞
 *
 * */
typedef enum AllFinallyErrorCountStep
{
	AllFinallyErrorCountScreenStep_Init=0,
	AllFinallyErrorCountScreenStep_00=AllFinallyErrorCountScreenStep_Init,
	AllFinallyErrorCountScreenStep_01,
	AllFinallyErrorCountScreenStep_02,
	AllFinallyErrorCountScreenStep_03,
	AllFinallyErrorCountScreenStep_04,
	AllFinallyErrorCountScreenStep_05,
	AllFinallyErrorCountScreenStep_06,
	AllFinallyErrorCountScreenStep_07,

}Mode_AllFinallyErrorCountScreenStep;


/**
 * 时间：2021.01.19
 * 内容：当前测试命令接收外发步骤，大致内容取自通讯矩阵
 * ****/

typedef enum CurrentTestOrederStep
{
	CPDDT_TX_Can_Lin_State_Test_Order=0,      //CAN_LIN通讯状态请求命令
	CPDDT_RX_CAN_Lin_Detect_State,            //CAN LIN 通讯诊断结果
	CPDDT_TX_Switch_And_Others_Test_Order,    //开关状态诊断请求命令
	CPDDT_RX_Switch_Detect_Flg,               //完成开关状态诊断
	CPDDT_TX_VND_ON_Order,                    //打开VND输出请求命令
	CPDDT_TX_VND_Test_Order,                  //打开VND状态诊断请求命令
	CPDDT_RX_VND_Detect_Flg,                  //完成VND负载诊断
	CPDDT_TX_NVC_7708_ON_Order,               //打开7708输出请求命令
	CPDDT_TX_NVC_7708_Test_Order,             //7708状态诊断请求命令

	CPDDT_TX_HC_4067_Test_Order,              //4067状态诊断请求命令
	CPDDT_RX_HC4067_Detect_Flg,               //完成4067诊断
	CPDDT_TX_FuelSenser_1_Test_Oreder,        //打开第一组燃油继电器
	CPDDT_RX_FuelSenser_1_Test_Flg,           //完成第一组燃油值采集
	CPDDT_TX_FuelSenser_2_Test_Oreder,        //打开第二组燃油继电器
	CPDDT_RX_FuelSenser_2_Test_flg,           //完成第二组燃油值采集
	CPDDT_TX_PowerON_12V_Output_Oreder,       //12V电源输出打开命令（预留）装置板会自采
	//CPDDT_TX_PowerOff_12V_Output_Oreder,      //12V电源输出关闭命令（预留）装置板会自采

}CurrentTestOrederStep_Type;

/**2021.01.24**/
typedef enum CurrentHighLowTestSignal
{
	RxComHighLowTestSigned_Start=1,

	RxComLowValid_PTC10_C4_CTR=RxComHighLowTestSigned_Start,   //U8-5
	RxComLowValid_PTC27_F3_CTR,   //U7-7 0.27V
	RxComLowValid_PTB1_F6_CTR,    //U7-4
	RxComLowValid_PTB0_F5_CTR,    //U7-5
	RxComLowValid_PTC28_G7_CTR,   //U7-17
	RxComLowValid_PTC9_G9_CTR,    //U7-15
//	RxComLowValid_PTC8_F4_CTR,     //U7-6
//	RxComLowValid_PTC29_G8_CTR,    //U7-16
//	RxComLowValid_PTA13_HORN_CTR,   //喇叭低有效使能,驱动高电平  U4-16 0v
//	RxComHighValid_PTA8_BrakeSwitch_KEY,  //F7 U7-3
//	RxComHighValid_PTA9_KEY_IN,  //B1  U8-14
//	RxComHighValid_PTA11_KEY_R,   //B2  U8-13
//	RxComHighValid_PTA12_KEY_ON,  //B4   U8-7
//	RxComHighValid_PTE25_KEY_Add15,  //B5 U8-6
//	RxComHighValid_PTE24_F8_CTR,   //U7-2
//	RxComHighValid_PTE23_F9_CTR,    //U7-1
	RxComLowValid_PTA13_HORN_CTR,   //喇叭低有效使能,驱动高电平  U4-16 0v
    RxComLowValid_PTC29_G8_CTR,    //U7-16
	RxComHighValid_PTA9_KEY_IN,  //B1  U8-14
	RxComHighValid_PTA11_KEY_R,   //B2  U8-13
	RxComHighValid_PTA12_KEY_ON,  //B4   U8-7
	RxComHighValid_PTE25_KEY_Add15,  //B5 U8-6
	RxComHighValid_PTE24_F8_CTR,   //U7-2
	RxComHighValid_PTE23_F9_CTR,    //U7-1
	RxComLowValid_PTC8_F4_CTR,     //U7-6

	RxComHighValid_PTA8_BrakeSwitch_KEY,  //F7 U7-3

}RxComCurrentHighLowTestSignal;

/**2021.01.26**/
typedef enum RxcomVNDOpenCircuitShortCircuitSignal
{
	RxcomVNDOpenCircuitShortCircuitSignal_Start=0,
	//RxcomVNDOpenCircuit
	/**2021.01.26测试报文18F00121**/
	//2
	RxcomVNDOpenCircuit_RL2_U14_A18=RxcomVNDOpenCircuitShortCircuitSignal_Start,
	RxcomVNDOpenCircuit_RL2_U14_A20,
	RxcomVNDOpenCircuit_RL2_U15_C8,
	RxcomVNDOpenCircuit_RL2_U15_C9,

	//3
	RxcomVNDOpenCircuit_RL2_U16_D2,
	RxcomVNDOpenCircuit_RL3_U16_D12,
	RxcomVNDOpenCircuit_RL3_U17_B7,
	RxcomVNDOpenCircuit_RL3_U17_B8,

	//4
	RxcomVNDOpenCircuit_RL3_U18_C10,
	RxcomVNDOpenCircuit_RL3_U18_D8,
	RxcomVNDOpenCircuit_RL4_U19_C15,
	RxcomVNDOpenCircuit_RL4_U19_C17,

	//5
	RxcomVNDOpenCircuit_RL4_U20_B9,
	RxcomVNDOpenCircuit_RL4_U20_C7,
	RxcomVNDOpenCircuit_RL4_U21_A14,
	RxcomVNDOpenCircuit_RL5_U21_A19,

	//6
	RxcomVNDOpenCircuit_RL5_U22_B14,
	RxcomVNDOpenCircuit_RL5_U22_B15,
	RxcomVNDOpenCircuit_RL5_U23_J3,
	RxcomVNDOpenCircuit_RL5_U23_J2,

	//7
	RxcomVNDOpenCircuit_RL6_U24_J10,
	RxcomVNDOpenCircuit_RL6_U24_J1,
	RxcomVNDOpenCircuit_RL6_U25_J13,
	RxcomVNDOpenCircuit_RL6_U25_J18,

	//8
	RxcomVNDOpenCircuit_RL6_U26_J7,
	RxcomVNDOpenCircuit_RL7_U26_J6,
	RxcomVNDOpenCircuit_RL7_U27_B16,
	RxcomVNDOpenCircuit_RL7_U27_B6,


	/**2021.01.26测试报文18FE4F08**/
	//1 第一字节缺失
	RxcomVNDOpenCircuit_RL7_U28_J11,
	RxcomVNDOpenCircuit_RL7_U28_J8,
	RxcomVNDOpenCircuit_RL8_U29_J5,
	RxcomVNDOpenCircuit_RL8_U29_J4,

	/**2021.01.26测试报文18F00121**/
	//1
	RxcomVNDOpenCircuit_RL8_U13_NA,   //此位没用
	RxcomVNDOpenCircuit_RL8_U13_J9,   //开路信号

	RxcomVNDOpenCircuit_LsEnd=RxcomVNDOpenCircuit_RL8_U13_J9,
	/**2021.01.26测试报文18FE4F08**/
	//2
	Rxcom7708ShortCircuit_isStart,
	Rxcom7708ShortCircuit_RL10_U10_A6=Rxcom7708ShortCircuit_isStart,
	Rxcom7708ShortCircuit_RL10_U10_A12,
	//3
	Rxcom7708ShortCircuit_RL10_U10_A9,
	//4
	//5
	Rxcom7708ShortCircuit_RL10_U11_C16,
	Rxcom7708ShortCircuit_RL10_U11_A17,
	//6
	Rxcom7708ShortCircuit_RL10_U11_G6,
	Rxcom7708ShortCircuit_RL10_U11_A11,
	//7
	Rxcom7708ShortCircuit_RL10_U11_C5,
	Rxcom7708ShortCircuit_RL10_U11_C18,
	RxcomVNDShortCircuit_LsEnd=Rxcom7708ShortCircuit_RL10_U11_C18,

	RxcomVNDShortCircuit_RL9_U12_C6, //缺失
	RxcomVNDShortCircuit_RL9_U12_D6D7,  //缺失
	/**诊断完，44路诊断信号**/
	//8
	Rxcom_PTE22_21_20_PTA14_FuelSenser_F20,
	Rxcom_PTE22_PTA14_FuelSenser_F22,
	Rxcom_Ails12vOut_G5,

}RxcomVNDOpenCircuitShortCircuitSignal;


/**2021.01.26**/
typedef enum RxcomHc4067DiagnoseSignal
{
	RxcomHc4067DiagnoseSignalStart=0,
	//1
	RxcomHc4067Diagnose_1HC_Y0=RxcomHc4067DiagnoseSignalStart,
	RxcomHc4067Diagnose_1HC_Y1,
	RxcomHc4067Diagnose_1HC_Y2,
	RxcomHc4067Diagnose_1HC_Y3,
	RxcomHc4067Diagnose_1HC_Y4,
	RxcomHc4067Diagnose_1HC_Y5,
	RxcomHc4067Diagnose_1HC_Y6,
	RxcomHc4067Diagnose_1HC_Y7,
	RxcomHc4067Diagnose_1HC_Y8,
	RxcomHc4067Diagnose_1HC_Y9,
	RxcomHc4067Diagnose_1HC_Y10,
	RxcomHc4067Diagnose_1HC_Y11,
	RxcomHc4067Diagnose_1HC_Y12,
	RxcomHc4067Diagnose_1HC_Y13,
	RxcomHc4067Diagnose_1HC_Y14,
	RxcomHc4067Diagnose_1HC_Y15,
	//2
	RxcomHc4067Diagnose_2HC_Y0,
	RxcomHc4067Diagnose_2HC_Y1,
	RxcomHc4067Diagnose_2HC_Y2,
	RxcomHc4067Diagnose_2HC_Y3,
	RxcomHc4067Diagnose_2HC_Y4,
	RxcomHc4067Diagnose_2HC_Y5,
	RxcomHc4067Diagnose_2HC_Y6,
	RxcomHc4067Diagnose_2HC_Y7,
	RxcomHc4067Diagnose_2HC_Y8,
	RxcomHc4067Diagnose_2HC_Y9,
	RxcomHc4067Diagnose_2HC_Y10,
	RxcomHc4067Diagnose_2HC_Y11,
	RxcomHc4067Diagnose_2HC_Y12,
	RxcomHc4067Diagnose_2HC_Y13,
	RxcomHc4067Diagnose_2HC_Y14,
	RxcomHc4067Diagnose_2HC_Y15,
	//3
	RxcomHc4067Diagnose_3HC_Y0,
	RxcomHc4067Diagnose_3HC_Y1,
	RxcomHc4067Diagnose_3HC_Y2,
	RxcomHc4067Diagnose_3HC_Y3,
	RxcomHc4067Diagnose_3HC_Y4,
	RxcomHc4067Diagnose_3HC_Y5,
	RxcomHc4067Diagnose_3HC_Y6,
	RxcomHc4067Diagnose_3HC_Y7,
	RxcomHc4067Diagnose_3HC_Y8,
	//4
	RxcomHc4067Diagnose_4HC_Y0,
	RxcomHc4067Diagnose_4HC_Y1,
	RxcomHc4067Diagnose_4HC_Y2,
	RxcomHc4067Diagnose_4HC_Y3,
	RxcomHc4067Diagnose_4HC_Y4,
	RxcomHc4067Diagnose_4HC_Y5,
	RxcomHc4067Diagnose_4HC_Y6,
	RxcomHc4067Diagnose_4HC_Y7,
	RxcomHc4067Diagnose_4HC_Y8,
	RxcomHc4067Diagnose_4HC_Y9,
	RxcomHc4067Diagnose_4HC_Y10,
	RxcomHc4067Diagnose_4HC_Y11,
	//5
	RxcomHc4067Diagnose_5HC_Y0,
	RxcomHc4067Diagnose_5HC_Y1,
	RxcomHc4067Diagnose_5HC_Y2,
	RxcomHc4067Diagnose_5HC_Y3,
	RxcomHc4067Diagnose_5HC_Y4,
	RxcomHc4067Diagnose_5HC_Y5,
	RxcomHc4067Diagnose_5HC_Y6,
	RxcomHc4067Diagnose_5HC_Y7,
	RxcomHc4067Diagnose_5HC_Y8,
	RxcomHc4067Diagnose_5HC_Y9,
	RxcomHc4067Diagnose_5HC_Y10,
	RxcomHc4067DiagnoseSignalIsEnd,
}RxcomHc4067DiagnoseSignal;

///**
// * 时间：2021.01.19
// * 内容：当前测试命令接收外发步骤，大致内容取自通讯矩阵
// * ****/
//
//typedef enum CurrentTestOrederStep
//{
//	CPDDT_TX_Can_Lin_State_Test_Order=0,      //CAN_LIN通讯状态请求命令
//	CPDDT_RX_CAN_Lin_Detect_State,            //CAN LIN 通讯诊断结果
//	CPDDT_TX_Switch_And_Others_Test_Order,    //开关状态诊断请求命令
//	CPDDT_RX_Switch_Detect_Flg,               //完成开关状态诊断
//	CPDDT_TX_VND_ON_Order,                    //打开VND输出请求命令
//	CPDDT_TX_VND_Test_Order,                  //打开VND状态诊断请求命令
//	CPDDT_RX_VND_Detect_Flg,                  //完成VND负载诊断
//	CPDDT_TX_NVC_7708_ON_Order,               //打开7708输出请求命令
//	CPDDT_TX_NVC_7708_Test_Order,             //7708状态诊断请求命令
//
//	CPDDT_TX_HC_4067_Test_Order,              //4067状态诊断请求命令
//	CPDDT_RX_HC4067_Detect_Flg,               //完成4067诊断
//	CPDDT_TX_FuelSenser_1_Test_Oreder,        //打开第一组燃油继电器
//	CPDDT_RX_FuelSenser_1_Test_Flg,           //完成第一组燃油值采集
//	CPDDT_TX_FuelSenser_2_Test_Oreder,        //打开第二组燃油继电器
//	CPDDT_RX_FuelSenser_2_Test_flg,           //完成第二组燃油值采集
//	CPDDT_TX_PowerON_12V_Output_Oreder,       //12V电源输出打开命令（预留）装置板会自采
//	CPDDT_TX_PowerOff_12V_Output_Oreder,      //12V电源输出关闭命令（预留）装置板会自采
//
//}CurrentTestOrederStep_Type;




//2021.01.19
extern Read_Write_TestStateMachineSteps_Type MCU_CPD_TestStateMachineSteps;
extern Mode_ClearScreenStep Mode_ClearUsart_ScreenStep;
extern Mode_AllFinallyErrorCountScreenStep Mode_AllFinallyErrorCountUsart_ScreenStep;
extern IoHwAb_Di_ReadLowLevel_Step MCU_IoHwAb_Di_ReadLowLevel_Step;

/*
*时间：2020.09.26
*功能：读写IO电平
*函数名：IoHwAb_Set_Digital
*/
Std_ReturnType IoHwAb_Set_Digital(IoHwAb_ChannelType SignalId ,IoHwAb_LevelType WriteValueType,uint8_t **ReadValue);

/*
*时间：2020.09.26
*功能：关于读写IO测试步骤
*函数名：IO_ReadsAndWriteTestFunctions
*/
//Std_ReturnType IO_ReadsAndWriteTestFunctions();
Std_ReturnType IO_HighLowTestSignalEnableFunctions();
Std_ReturnType Open_IO_ReadLowLevelTestFunctions();
Std_ReturnType Clear_IO_HighLowTestSignalEnableFunctions();

Std_ReturnType IO_ReadLowLevelTestFunctions();
Std_ReturnType IO_ReadLowLevelTestAdhesionFunctions();

Std_ReturnType IO_ReadLowLevelToDisplay_Screen_Display();
Std_ReturnType IO_RxHighLowlevelToDisplay_Screen_Display();
Std_ReturnType IO_ClearCMD_Screen_Display();
Std_ReturnType IO_RxCAN_LINToDisplay_Screen_Display();
Std_ReturnType IO_RxCAN_OpenCircuitShortCircuit_Screen_Display();
Std_ReturnType IO_RxCAN_OilMeasurementSensorToDisplay_Screen_Display();
Std_ReturnType IO_RxCAN_Ails12vOut_G5ToDisplay_Screen_Display();
Std_ReturnType IO_RxCAN_RxcomHc4067ToDisplay_Screen_Display();
ExtractDigits ExtractDigitsDis(uint8 Value);
Std_ReturnType IO_AllFinallyErrorCount_Screen_Display();
/*
*时间：2020.11.13
*功能：关于任意连续写IO测试步骤
*函数名：FreeMaual_IO_HighLowTestSignalEnableFunctions
*/
Std_ReturnType FreeMaual_IO_HighLowTestSignalEnableFunctions(int IoHwAb_Do_HighLowValid_Start,int IoHwAb_Do_HighLowValid_End,IoHwAb_LevelType IoHwAb_Do_ValidLeval);

/*2021.01.19
 * 测试整体
 * */
Std_ReturnType CPDToolingDown_Test();

Std_ReturnType IO_ReadLowLevelToDisplay_Screen_Display();

#endif /* IOHWAB_DIO_H_ */
