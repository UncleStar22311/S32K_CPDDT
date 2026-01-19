/*
 * IO_ButtonInterrupt.c
 *
 *  Created on: 2020年9月27日
 *      Author: $liangzhixing
 */
#include "IO_ButtonInterrupt.h"
#include "S32K148.h"
#include "pins_driver.h"


#include "SEGGER_RTT.h"
#include "SEGGER_RTT_Conf.h"

#include "interrupt_manager.h"
#include "lptmr_driver.h"
#include "lpTmr1.h"

#include "Downloader_hmi_cmd_driver.h"

#include "InterfaceID_DisplayBoxIDNumber.h"
#include "ArrayStringDisplayTextModule.h"
#include "hmi_driver.h"
#include "hmi_user_uart.h"

#include "cmd_process.h"
#include "Downloader_hmi_cmd_queue.h"
#include "cmd_queue.h"

#include "ArrayCharacterComparison.h"

#include "IoHwAb_Dio.h"

/**时间：2021/03/10**用来选择是否使用离线下载器****/
_Bool Use_OnLine=false;
_Bool NUse_OnLine=true;    //默认不使用离线刷写器;首次刷写程序的时候

/**Extern Standard usage**/
int LPTMR0_10ms_Count=0;
_Bool Lptmr0_10ms_EnableToCanapp=false;

uint8_t ButtonState;
_Bool ButtonInterrupt_PTA6_State=false;
_Bool ButtonInterrupt_PTA6_Exit=false;

qsize  OfflinePramgerSize = 0;
ReturnCommandMsg ALLOfflineMsg={0};
uint8_t  Downloader_Offline_cmd_buffer[Downloader_Offline_CMD_MAX_SIZE];

int LPTMR0_DELAYCOUNT_20MS=0;//做延时函数里的自增函数
int LPTMR0_SPE_DELAYCOUNT_20MS=0;  //special 专门使用的定时器计数

_Bool LPTMR0_DELAY_20MS_ONCENABLE=false;
_Bool LPTMR0_SPE_DELAY_20MS_ONCENABLE=false;

int LPTMR0_FOR_DELAYCOUNT_20MS=0;
_Bool LPTMR0_FOR_DELAY_20MS_ONCENABLE=false;
//2021.01,18
Mode_CPDDTCurrentTest_Type CurrentMode_CPDDTCurrentTest=Mode_CPDDT_Init;
_Bool FlashPromgramerEnableToState=false;
/****/
void ButtonInterrupt_PTA6_Handle()
{
	//Configure key detection as Interrupt on rising edge
    PINS_DRV_SetPinIntSel(PORTA,ButtonInterrupt_PTA_6,PORT_INT_RISING_EDGE);

    /**Register interrupt function**/
    INT_SYS_InstallHandler(PORTA_IRQn,&ButtonInterrupt_Handle_Function, (isr_t *)0);
    /**Set interrupt enablement**/
    INT_SYS_EnableIRQ(PORTA_IRQn);
    /*Set interrupt priority*/
    INT_SYS_SetPriority(PORTA_IRQn,0x09);

}


/****/
void LPTMR0_TimerInterrupt_Handle()
{
	/**Initialize the timer**/
	LPTMR_DRV_Init(INST_LPTMR1, &lpTmr1_config0,false);

	/**Register the timer interrupt**/
	INT_SYS_InstallHandler(LPTMR0_IRQn, &LPTMR0_TimerInterrupt_Handle_Function, (isr_t *)0);
	/**Enable timer interrupt**/
	INT_SYS_EnableIRQ(LPTMR0_IRQn);
	/**Start timer interrupt counter**/
	LPTMR_DRV_StartCounter(INST_LPTMR1);
}

/**Reset the key(touch screen)state in 20 milliseconds**/
void ButtonInterruptShakeEliminationProcessing()
{

if(true==Use_OnLine)  //确定使用离线刷写器
{
	if(true==TouchscreenBeganDetectState&&NoAuto_FlashCurrentState!=FlashingSuccess&&true==FlashPromgramerEnableToState)  //true==ButtonInterrupt_PTA6_State||
	{
		Downloader_SetTextCMD(Downloader_ConfirmFlashing_Program);
		IoHwAb_Set_Digital(IoHwAb_Do_HighValid_PTB11_PowerSupply,IoHwAb_DOutput_High,NULL); //上电，刷程序
		TouchscreenBeganDetectState=false;

		SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFlashingComfirmFlash);
		TouchscreenBeganDetectState_10Diaodan=true;  //10S掉电计时 ;设计的初衷是因为怕串口屏没有返回指令，掉电再重刷程序
		//FlashPromgramerEnableToState=false;
	}
	else if(true==TouchscreenConfirmFlashState)  //手动刷写界面，确认刷写
	{
		TouchscreenConfirmFlashState=false;

		TouchscreenBeganDetectState_10Diaodan=true;  //10S掉电计时
		//清屏
		//SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayCleanCMD);
		SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingComfirmFlash);
		Downloader_SetTextCMD(Downloader_ConfirmFlashing_Program);  //向下载器发送

		IoHwAb_Set_Digital(IoHwAb_Do_HighValid_PTB11_PowerSupply,IoHwAb_DOutput_High,NULL);
	}
	else if(true==TouchscreenNextProgramState)
	{
		TouchscreenNextProgramState=false;
		SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingNext);
		Downloader_SetTextCMD(Downloader_Next_Program);
	}
	else if(true==TouchscreenPreviousProgramState)
	{
		FlashPromgramerEnable=true;
		TouchscreenPreviousProgramState=false;
		SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingLast);
		//Downloader_SetTextCMD(MCURequestCurrentProgramName);
	}


	/**离线烧写器读取当前程序应急硬件检测**/
	if(true==FlashPromgramerEnable&&current_screen_id==(uint16)InterfaceID_ManualFlashProgram&&Mode_CPDDT_Flash_PROGRAMER==CurrentMode_CPDDTCurrentTest)// 04/14增加当前测试装填
	{
		 Downloader_SetTextCMD(MCURequestCurrentProgramName);
		 SEGGER_RTT_printf(0,"MCURequestCurrentProgramName Has Send %d!\n\n",0);
		 FlashPromgramerEnable=false;
		 FlashPromgramerEnableToState=true;  //防止未确认程序，开始检测刷错
		// ButtonInterrupt_PTA6_State==false;
	}
    /**离线烧写器第一页手动刷写程序，检测手动刷写成功同样掉电 04/06**/
    if((NoAuto_FlashCurrentState==FlashingSuccess&&current_screen_id!=(uint16)InterfaceID_StartDetect)||NoAuto_FlashCurrentState==FlashingFailed||NoAuto_FlashCurrentState==lnitErrorFailed||(TouchscreenBeganDetectState_10Diaodan==true&&true==LPTMR0_SPE_DELAY_10MS(2000)))  //10秒自动掉电、默认为阻塞
      {
    	IoHwAb_Set_Digital(IoHwAb_Do_HighValid_PTB11_PowerSupply,IoHwAb_DOutput_Low,NULL); //下电，重新刷程序

    	SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayCleanCMD);  //清屏
    	SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayCleanCMD); //清屏
    	if(NoAuto_FlashCurrentState==FlashingSuccess&&current_screen_id!=(uint16)InterfaceID_StartDetect)  //手动刷写界面，刷写成功；
		{
        	SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingSuccess);
        	SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFlashingSuccess);
        	TouchscreenBeganDetectState_10Diaodan=false;
    		NoAuto_FlashCurrentState=CMD_Error;
		}
    	else if(TouchscreenBeganDetectState_10Diaodan==true||NoAuto_FlashCurrentState==FlashingFailed||NoAuto_FlashCurrentState==lnitErrorFailed)   //手动刷写界面、刷写失败；
    	{
        	SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingFailed);
        	SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFlashingFailed);
    		NoAuto_FlashCurrentState=CMD_Error;
    		TouchscreenBeganDetectState_10Diaodan=false;
    	}
    }

	if(NoAuto_FlashCurrentState==FlashingSuccess&&current_screen_id==(uint16)InterfaceID_StartDetect)   //检测到串口屏开始检测信号；当在第二页开始检测刷写成功信号时，掉30电
	{
		IoHwAb_Set_Digital(IoHwAb_Do_HighValid_PTB11_PowerSupply,IoHwAb_DOutput_Low,NULL);  //掉电重启
		SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayStateTest);  //显示开始检测
		//Mode_ClearUsart_ScreenStep=ClearScreenStep_Init;
		//if(true==LPTMR0_DELAY_10MS(600))  //延时；等通讯稳定
		if(true==LPTMR0_DELAY_10MS(200))  //延时；等通讯稳定
		{

			SEGGER_RTT_printf(0,"CurrentMode_CPDDTCurrentTest=Mode_CPDDT_TEST_PROGRAMER %d!\n\n",0);
			TouchscreenBeganDetectState=false;
			ButtonInterrupt_PTA6_State=false;


			//0414
			//ButtonInterrupt_PTA6_Exit=false;

			NoAuto_FlashCurrentState=CMD_Error;
			CurrentMode_CPDDTCurrentTest=Mode_CPDDT_TEST_PROGRAMER;
			MCU_CPD_TestStateMachineSteps=IO_TestStateMachine_IS_State;

			Mode_ClearUsart_ScreenStep=Mode_CPDDT_Init;       //清屏指令初始化  05/17
			MCU_IoHwAb_Di_ReadLowLevel_Step=IoHwAb_Di_ReadLowLevel_Init;
			//IO_ClearCMD_Screen_Display();
			TouchscreenBeganDetectState_10Diaodan=false;  //10S计时归零
			/**CAN通讯测试命令**/
			for(int i=0;i<(int)CPPDT_TestOrderMax;i++)
			{
			    CPPDT_TestOrderTestSignal[i]=0;
			}
			/*CAN通讯接收开路短路信号*/
			for(int i=0;i<RxcomVNDOpenCircuitShortCircuitMax;i++)
			{
				CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[i]=5;
				CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]=5;  //栈预留空间  05/17
			}
			for(int i=0;i<RxcomRxcomHc4067DiagnoseMax;i++)
			{
				CPPDT_RxcomHc4067DiagnoseSignal[i]=5;
				CPPDT_RxcomHc4067DiagnoseSignal_Stack[i]=5;   //栈预留空间
			}
			for(int i=0;i<(int)CPPDT_HighLowTestMax;i++)
			{
				CPPDT_RxcomSignedHighLowTestSignal[i]=5;
				CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]=5;
			}

			/**2021.02.02给错误项统计清零**/
			for(int i=0;i<11;i++)
			{
				ErrorCountDigitItem[i]=0;
			}
			for(int i=0;i<48;i++)
			{
				ReadLevelResultArray[i]=5;  //清除读电平值
				ReadLevelAdhesionResultArray[i]=5;
			}
		}
	}
}



if(true==NUse_OnLine)  //确定不使用离线刷写器
{
	    if(true==TouchscreenBeganDetectState||true==ButtonInterrupt_PTA6_State)   //检测到开始检测信号
		{
				IoHwAb_Set_Digital(IoHwAb_Do_HighValid_PTB11_PowerSupply,IoHwAb_DOutput_Low,NULL);  //掉电重启
				SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayStateTest);
				//Mode_ClearUsart_ScreenStep=ClearScreenStep_Init;
				if(true==LPTMR0_DELAY_10MS(200))
				{
					SEGGER_RTT_printf(0,"CurrentMode_CPDDTCurrentTest=Mode_CPDDT_TEST_PROGRAMER %d!\n\n",0);
					TouchscreenBeganDetectState=false;
					ButtonInterrupt_PTA6_State=false;

					//0414
					//ButtonInterrupt_PTA6_Exit=false;
					NoAuto_FlashCurrentState=CMD_Error;
					CurrentMode_CPDDTCurrentTest=Mode_CPDDT_TEST_PROGRAMER;
					MCU_CPD_TestStateMachineSteps=IO_TestStateMachine_IS_State;

					Mode_ClearUsart_ScreenStep=Mode_CPDDT_Init;       //清屏指令初始化  05/17
					MCU_IoHwAb_Di_ReadLowLevel_Step=IoHwAb_Di_ReadLowLevel_Init;
					//TouchscreenBeganDetectState_10Diaodan=false;  //10S计时归零

					/**CAN通讯测试命令**/
					for(int i=0;i<(int)CPPDT_TestOrderMax;i++)
					{
					    CPPDT_TestOrderTestSignal[i]=0;
					}
					/*CAN通讯接收开路短路信号*/
					for(int i=0;i<RxcomVNDOpenCircuitShortCircuitMax;i++)
					{
						CPPDT_RxcomVNDOpenCircuitShortCircuitSignal[i]=5;
						CPPDT_RxcomVNDOpenCircuitShortCircuitSignal_Stack[i]=5;  //栈预留空间  05/17
					}
					for(int i=0;i<RxcomRxcomHc4067DiagnoseMax;i++)
					{
						CPPDT_RxcomHc4067DiagnoseSignal[i]=5;
						CPPDT_RxcomHc4067DiagnoseSignal_Stack[i]=5;   //栈预留空间  05/17
						CPPDT_RxcomHc4067DiagnoseSignal_EmptyCollection[i]=5;
					}
					for(int i=0;i<(int)CPPDT_HighLowTestMax;i++)
					{
						CPPDT_RxcomSignedHighLowTestSignal[i]=5;
						CPPDT_RxcomSignedHighLowTestSignal_EmptyCollection[i]=5;
					}

					/**2021.02.02给错误项统计清零**/
					for(int i=0;i<10;i++)
					{
						ErrorCountDigitItem[i]=0;
					}
					for(int i=0;i<48;i++)
					{
						ReadLevelResultArray[i]=5;  //清除读电平值
						ReadLevelResultArray_01[i]=5;
						ReadLevelResultArray_02[i]=5;
						ReadLevelResultArray_03[i]=5;
						ReadLevelAdhesionResultArray[i]=5;
					}
				}
		}
}

}

/**0414增加检测中，退出按键事件**/
void ButtonInterruptProcessingExit()
{
	if(ButtonInterrupt_PTA6_State==true)  //进入测试界面过程中检测到按键
	{
//		ButtonInterrupt_PTA6_Exit=false;
		ButtonInterrupt_PTA6_State=false;
		//FlashPromgramerEnable=false;
		SEGGER_RTT_printf(0,"PTA6_Exit==true&&Mode_CPDDT_TEST_PROGRAMER %d!\n\n",0);
		CurrentMode_CPDDTCurrentTest=Mode_CPDDT_OVER;   //04/14进入测试完成阶段
		//MCU_CPD_TestStateMachineSteps=TestStateMachine_IS_End;
	}


}

void LPTMR0_TimerInterrupt_Handle_Function()
{
	LPTMR_DRV_ClearCompareFlag(INST_LPTMR1);
	LPTMR0_10ms_Count++;
	//Lptmr0_10ms_Enable++;
	LPTMR0_DELAYCOUNT_20MS++;
	LPTMR0_SPE_DELAYCOUNT_20MS++;
	LPTMR0_FOR_DELAYCOUNT_20MS++;
	if(1000==LPTMR0_10ms_Count)
	{
		SEGGER_RTT_printf(0,"Lptmr0_TimerInterrupt_10ms_Count Has %d\n",LPTMR0_10ms_Count);
		LPTMR0_10ms_Count=0;
	}
	if(5000==LPTMR0_DELAYCOUNT_20MS)LPTMR0_DELAYCOUNT_20MS=0;
	if(5000==LPTMR0_SPE_DELAYCOUNT_20MS)LPTMR0_SPE_DELAYCOUNT_20MS=0;
	if(5000==LPTMR0_FOR_DELAYCOUNT_20MS)LPTMR0_FOR_DELAYCOUNT_20MS=0;

    if(LPTMR0_10ms_Count%20==0)
    {
    	Lptmr0_10ms_EnableToCanapp=true;
    }
}


void ButtonInterrupt_Handle_Function()
{
	if(PINS_DRV_ReadPins(PTA)&(1<<ButtonInterrupt_PTA_6))
	{
		ButtonInterrupt_PTA6_State=true;
		FlashPromgramerEnable=true;

		ButtonInterrupt_PTA6_Exit=true;
		SEGGER_RTT_printf(0,"ButtonInterrupt_PTA6_Handle Has Receive %d!\n\n",0);

		/**第一界面填写-是否选择离线下载器**/
		if(USE_FSH==Self_ReadDataToArray())
		{
			SetTextValue(InterfaceID_ManualFlashProgram,StartDetect_DisplayBoxID_Display_N_Y_USEFLASH,SourceBufferUSE_FSH);
		}
		else if(NUSEFSH==Self_ReadDataToArray())
		{
			SetTextValue(InterfaceID_ManualFlashProgram,StartDetect_DisplayBoxID_Display_N_Y_USEFLASH,SourceBufferNUSEFSH);
		}

	}
	PINS_DRV_ClearPinIntFlagCmd(PORTA,ButtonInterrupt_PTA_6);
}


/*2021.03.06硬件延时函数*/
_Bool HardwaareDelay(int DelayTime)
{
	_Bool ReturnValue=false;
	int i,j;
	for(i=DelayTime;i>0;i--)
	{
		for(j=1000;j>0;j--)
		{
			if(i==0&&j==0)
			{
				ReturnValue=true;
			}
		}
	}
	return ReturnValue;
}

/*2021.01.27定时器延时函数*/
_Bool LPTMR0_DELAY_10MS(int LPTMR_10MS)
{
	_Bool ReturnValue=false;

	if(LPTMR0_DELAY_20MS_ONCENABLE==false)
	{
		LPTMR0_DELAY_20MS_ONCENABLE=true;
		LPTMR0_DELAYCOUNT_20MS=0;
	}
	if(LPTMR0_DELAY_20MS_ONCENABLE==true)
	{
		if(LPTMR0_DELAYCOUNT_20MS>LPTMR_10MS)
		{
			LPTMR0_DELAYCOUNT_20MS=0;
			LPTMR0_DELAY_20MS_ONCENABLE=false;
			ReturnValue=true;
		}
		else
		{
			ReturnValue=false;
			return ReturnValue;
		}

	}
	return ReturnValue;
}

/*2021.04.06为解决10MS延时掉电使用*/
_Bool LPTMR0_SPE_DELAY_10MS(int LPTMR_10MS)
{
	_Bool ReturnValue=false;

	if(LPTMR0_SPE_DELAY_20MS_ONCENABLE==false)
	{
		LPTMR0_SPE_DELAY_20MS_ONCENABLE=true;
		LPTMR0_SPE_DELAYCOUNT_20MS=0;
	}
	if(LPTMR0_SPE_DELAY_20MS_ONCENABLE==true)
	{
		if(LPTMR0_SPE_DELAYCOUNT_20MS>LPTMR_10MS)
		{
			LPTMR0_SPE_DELAYCOUNT_20MS=0;
			LPTMR0_SPE_DELAY_20MS_ONCENABLE=false;
			ReturnValue=true;
		}
		else
		{
			ReturnValue=false;
			return ReturnValue;
		}

	}
	return ReturnValue;
}

/*2021.05.19为解决FOR延时掉电使用*/
_Bool LPTMR0_FOR_DELAY_10MS(int LPTMR_10MS)
{
	_Bool ReturnValue=false;

	if(LPTMR0_FOR_DELAY_20MS_ONCENABLE==false)
	{
		LPTMR0_FOR_DELAY_20MS_ONCENABLE=true;
		LPTMR0_FOR_DELAYCOUNT_20MS=0;
	}
	if(LPTMR0_FOR_DELAY_20MS_ONCENABLE==true)
	{
		if(LPTMR0_FOR_DELAYCOUNT_20MS>LPTMR_10MS)
		{
			LPTMR0_FOR_DELAYCOUNT_20MS=0;
			LPTMR0_FOR_DELAY_20MS_ONCENABLE=false;
			ReturnValue=true;
		}
		else
		{
			ReturnValue=false;
			return ReturnValue;
		}

	}
	return ReturnValue;
}
