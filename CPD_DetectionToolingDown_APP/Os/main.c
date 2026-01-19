/* ###################################################################
**     Filename    : main.c
**     Processor   : S32K1xx
**     Abstract    :
**         Main module.
**         This module contains user's application code.
**     Settings    :
**     Contents    :
**         No public methods
**
** ###################################################################*/
/*!
** @file main.c
** @version 01.00
** @brief
**         Main module.
**         This module contains user's application code.
*/         
/*!
**  @addtogroup main_module main module documentation
**  @{
*/         
/* MODULE main */


/* Including necessary module. Cpu.h contains other modules needed for compiling.*/
#include "Cpu.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "SEGGER_RTT.h"
#include "SEGGER_RTT_Conf.h"

#include "hmi_user_uart.h"
#include "IO_ButtonInterrupt.h"
  volatile int exit_code = 0;

/* User includes (#include below this line is not maintained by Processor Expert) */
/*****/
#include "Cpu.h"
#include "WDog.h"
#include "Timer.h"
#include "system.h"
#include "App_Boot.h"
#include "CANApp.h"
#include "LINApp.h"

/*****/
#include "IoHwAb_Dio.h"
#include "Downloader_hmi_cmd_queue.h"
#include "Downloader_hmi_cmd_driver.h"
#include "pins_driver.h"
#include "pin_mux_self.h"

#include "FlashEepromConfiguration.h"
#include "ArrayStringDisplayTextModule.h"


#include "InterfaceID_DisplayBoxIDNumber.h"
#include "ADC_Self.h"

#include "Com.h"

uint16 RunningCnt = 0;
int TestCnt = 0;
uint32_t adcResultInMv_pot = 0;

ReturnCommandMsg ALLmsg={0};

/*****/
  int Flash_Led0(int Delay)
  {
      	int Delays=Delay;
      	if(Delays>92000)    //800000
      	{
      		IoHwAb_Set_Digital(IoHwAb_Do_LowValid_PTC30_LED1,IoHwAb_DOutput_Low,NULL);
      		//IoHwAb_Set_Digital(IoHwAb_Do_LowValid_PTA7_LED2,IoHwAb_DOutput_Low,NULL);
      		return 1;
      	}

      	return 0;
  }

  int Flash_Led1(int Delay)
  {
      	int Delays=Delay;
      	if(Delays>41000)    //800000
      	{
      		//IoHwAb_Set_Digital(IoHwAb_Do_LowValid_PTA7_LED2,IoHwAb_DOutput_High,NULL);
      		IoHwAb_Set_Digital(IoHwAb_Do_LowValid_PTC30_LED1,IoHwAb_DOutput_High,NULL);
      		return 1;
      	}
      	return 0;
  }

  int Flash_TestPrintf(int Delay)
  {
      	int Delays=Delay;
      	if(Delays>998000)    //800000
      	{
      		return 1;
      	}
      	return 0;
  }



void CCIF_Handler(void);
START_FUNCTION_DECLARATION_RAMSECTION

void CCIF_Callback(void)

END_FUNCTION_DECLARATION_RAMSECTION

/*******/


/*! 
  \brief The main function for the project.
  \details The startup initialization sequence is the following:
 * - startup asm routine
 * - main()
 * 2020.09.27
 * 开始硬件检测和触摸屏硬件检测分别放到按键中断，和串口接收中断中
 * 2021.01.03  验证寄存器数据填写正确
 * 2021.01.18  上电还是不能直接读出文件名，硬件开关作为最后力量读取当前程序状态
 * 2021.02.01  在未屏蔽定时器和CANAPP的情况下，可以刷写程序，并且按键和屏可以正常使用，现将逻辑先挪进来
 * 2021.02.02  定位问题到协议栈报文、暂时屏蔽报文，该超时00留检测通讯正常
 * 2021.02.05  17:50制作一版不刷写程序的，调整喇叭为低驱(喇叭本身就是低驱) ，优化显示屏2、3、4页的显示时间
 * 2021.02.06  增加PTA11，更新所有显示页面，程序也更新显示位置,
 * 2021.02.16  更新通讯矩阵、未报错但有显示合格错误、所有显示位置更新正常
 * 2021.02.24  增加未打开全驱，判断继电器对电源粘连，对低粘连，更新粘连显示
 * 2021.03.08  恢复刷写离线刷写器的逻辑
 * 2021.03.10  增加刷写器刷写失败断电，重新刷写上电
 * 2021.03.11  增加离线刷写器选配显示、按机械复位按键会显示
 * 2021.03.12  解决串口发指令不识别，是因为GND接线的问题;刷写程序失败是因为没接REST脚
 * 2021.04.06  手动刷写程序界面加上刷写成功也立即断开30电，清屏，标志位复位;LPTMR0_SPE_DELAY_10MS增加延时函数，解决掉电不重启问题。
 * 2021.04.13  解决喇叭不能检测合格；放在打开全驱的时候检测；优化之前不能检测的信号开路35-42；读电平63  更改为检测到CAN信号显示合格；
 * 2021.04.25  改离合的检测路径为F8，F8预留只检测低电平  //优化不开负载的情况下，检测时间为25S
 * 2021.05.14  改输出显示乱码，加一个结束符 0 （\n）  //读电平，强制加2S   读开路加了STACK数组接收，防止误变，加延时至少1S
 * 2021.05.15  增加显示高速雨刮回踩rly91_chk  高低速M_S同时输出
 * 2021.05.17  增加检测中，机械按键退出功能
 * 2021.05.19  增加三次采集电平；延迟处未成功
 *
 * 2021.05.24  增加高低電平空踩判斷（已有），4067空踩判断     //测试发现高电平输出第一个和结果项最后一页存在显示不完整
 * 2021.05.27  发现雨刮M档常有保险电，关掉保险电测M档（去掉D130二极管）
*/
int main(void)
{
  /* Write your local variable definition here */
   qsize  size = 0;
   int ret=0;

   /**************/
   INT_SYS_DisableIRQGlobal();

   CLOCK_SYS_Init(g_clockManConfigsArr, CLOCK_MANAGER_CONFIG_CNT,
    	                       g_clockManCallbacksArr, CLOCK_MANAGER_CALLBACK_CNT);
   CLOCK_SYS_UpdateConfiguration(0U, CLOCK_MANAGER_POLICY_AGREEMENT);
   PINS_DRV_Init(NUM_OF_CONFIGURED_PINS, g_pin_mux_InitConfigArr);
   //MCU_ClkSet();
   //WDog_Init();

   /**时钟，定时器、引脚初始化可通用20201201****/
#if 1   //eeprom 模块使能    /***模拟eeprom***/

   /* Install interrupt for Flash Command Complete event */
   INT_SYS_InstallHandler(FTFC_IRQn, CCIF_Handler, (isr_t*) 0);     //CCIF_Handler代表了一个形参为void,返回值为void的函数
   INT_SYS_EnableIRQ(FTFC_IRQn);

   ret =FLASH_DRV_Init(&Flash_InitConfig0,&flashSSDConfig);
   DEV_ASSERT(STATUS_SUCCESS == ret);
#endif


#if 0
   /*檫除EEPROM的存储空间,一般只用一次*/
   Self_EraseMemoryFlashSpace();
#endif
   /**初始化分区**/
   Self_InitMemorydistributionFlashSpace();

  /*flash内容测试，完成**/
   //Self_WriteDataToEEprom(NUSEFSH);
   CurrentReadVersionType=Self_ReadDataToArray();
   SEGGER_RTT_printf(0,"CurrentReadVersionType Ls %d !\n\n",CurrentReadVersionType);
  /**/
   /******/
   Downloader_Usart2_Nvic_init_IRQs();  //Usart2_Debug_oK
   //TIM_Init();

   /**调试部分**/
   Screen_Usart1_Nvic_init_IRQs();
   ButtonInterrupt_PTA6_Handle();
   LPTMR0_TimerInterrupt_Handle();
   Screen_queue_reset();
   Downloader_queue_reset();
   ADC_init();

   CanAppInit();
   LINAppInit();

   Downloader_SetTextCMD(MCURequestCurrentProgramName); //读取离线烧写器的程序

   //SetScreen(InterfaceID_StartDetect);   //初始化发屏指令容易把屏刷死

   FreeMaual_IO_HighLowTestSignalEnableFunctions(IoHwAb_Do_FusePowerRelayHighValid_PTE6_FUSE1_IO,
   	  		IoHwAb_Do_FusePowerRelayHighValid_PTE19_FUSE2_IO,IoHwAb_DOutput_Low);        //关掉保险丝供电

   Clear_IO_HighLowTestSignalEnableFunctions();  //关掉高低电平输出

   IoHwAb_Set_Digital(IoHwAb_Do_LowValid_PTA7_LED2,IoHwAb_DOutput_High,NULL);
   CurrentMode_CPDDTCurrentTest=Mode_CPDDT_Flash_PROGRAMER;

   //SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayCleanCMD);
   INT_SYS_EnableIRQGlobal();
  /*** Processor Expert internal initialization. DON'T REMOVE THIS CODE!!! ***/
  #ifdef PEX_RTOS_INIT
    PEX_RTOS_INIT();                   /* Initialization of the selected RTOS. Macro is defined by the RTOS component. */
  #endif
  /*** End of Processor Expert internal initialization.                    ***/
  /* Write your code here */
  for(;;)
  {
	  TestCnt++;
	  RunningCnt++;
	  if(Flash_Led0(TestCnt)==1)TestCnt=0;
	  Flash_Led1(TestCnt);
//*************************************//
//	  FreeMaual_IO_HighLowTestSignalEnableFunctions(IoHwAb_Do_FusePowerRelayHighValid_PTE6_FUSE1_IO,
//	  		IoHwAb_Do_FusePowerRelayHighValid_PTE19_FUSE2_IO,IoHwAb_DOutput_Low);        //关掉保险丝供电
//
//	  Clear_IO_HighLowTestSignalEnableFunctions();
//*************************************//

	  if(RunningCnt==1000)RunningCnt=0;
	  if(Lptmr0_10ms_EnableToCanapp==true)
	  {

          CanApp();

		  //LINApp();
		  Lptmr0_10ms_EnableToCanapp=false;
	  }

	 if(Mode_CPDDT_Flash_PROGRAMER==CurrentMode_CPDDTCurrentTest)
	 {
	  //触摸屏、硬件开关和相关标志位
	  ButtonInterruptShakeEliminationProcessing();

	  //处理串口屏和离线烧写器相关指令
	  if(LPTMR0_10ms_Count%20==0)
	  {
		  size = queue_find_cmd(cmd_buffer,CMD_MAX_SIZE);
		  if(size>0)
		  {
		  	ProcessMessage((PCTRL_MSG)cmd_buffer, size);
		  }
	      /**合适，手动刷写器**/  //20210109验证合适
	      ALLmsg=Downloader_queue_find_cmd(Downloader_cmd_buffer,CMD_MAX_SIZE);

	      //将离线烧写器屏幕内容解析，显示到串口屏
	      OfflineProgrammerReceivesInstructionProcessing(ALLmsg);
	      // 清除栈和相关值得初始化
	      ALLmsg.CmdAmout=0;
	      Screen_queue_reset();
	      Downloader_queue_reset();
	  }
	 }

     if(Mode_CPDDT_TEST_PROGRAMER==CurrentMode_CPDDTCurrentTest)
     {
    	 IoHwAb_Set_Digital(IoHwAb_Do_HighValid_PTB11_PowerSupply,IoHwAb_DOutput_High,NULL);  //给装置板上30和B+电

//    	 FreeMaual_IO_HighLowTestSignalEnableFunctions(IoHwAb_Do_FusePowerRelayHighValid_PTE6_FUSE1_IO,
//    	 				 IoHwAb_Do_FusePowerRelayHighValid_PTE19_FUSE2_IO,IoHwAb_DOutput_High);        //给保险丝供电

         IoHwAb_Set_Digital(IoHwAb_Do_LowValid_PTA7_LED2,IoHwAb_DOutput_Low,NULL); //亮灯

         ButtonInterruptProcessingExit(); //0414增加检测中，按键退出

         CPDToolingDown_Test();
     }
     else if(Mode_CPDDT_OVER==CurrentMode_CPDDTCurrentTest)
     {
         SetScreen(InterfaceID_StartDetect);
         Com_Init();  //初始化协议栈接收缓存区

         ButtonInterrupt_PTA6_State=false;  //0415
         if(true==LPTMR0_DELAY_10MS(100))
         {
         	 //IO_ClearCMD_Screen_Display();
             FlashPromgramerEnableToState=true; //开始检测可用
         	 IoHwAb_Set_Digital(IoHwAb_Do_LowValid_PTA7_LED2,IoHwAb_DOutput_High,NULL);  //灭灯
         	 Downloader_SetTextCMD(MCURequestCurrentProgramName);  //此命令只有在Mode_CPDDT_Flash_PROGRAMER可以解析
         	 CurrentMode_CPDDTCurrentTest=Mode_CPDDT_INIT;
         	 IoHwAb_Set_Digital(IoHwAb_Do_HighValid_PTB11_PowerSupply,IoHwAb_DOutput_Low,NULL);
         	 SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayCleanCMD);
         }
      }
      else if(Mode_CPDDT_ERROR==CurrentMode_CPDDTCurrentTest)
      {
     	 SetScreen(InterfaceID_AllFinally_TestResults);

     	 ButtonInterrupt_PTA6_State=false;  //04/15
     	 if(true==LPTMR0_DELAY_10MS(100))
     	 {

     		 FlashPromgramerEnableToState=true; //开始检测可用
     		 IoHwAb_Set_Digital(IoHwAb_Do_LowValid_PTA7_LED2,IoHwAb_DOutput_High,NULL);  //灭灯
     		 Downloader_SetTextCMD(MCURequestCurrentProgramName);
     		 CurrentMode_CPDDTCurrentTest=Mode_CPDDT_INIT;
     		 IoHwAb_Set_Digital(IoHwAb_Do_HighValid_PTB11_PowerSupply,IoHwAb_DOutput_Low,NULL);
     		 SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayCleanCMD);
     	 }
      }
      else if(Mode_CPDDT_INIT==CurrentMode_CPDDTCurrentTest)
      {
    	  Com_Init(); //初始化协议栈接收缓存区
    	  CurrentMode_CPDDTCurrentTest=Mode_CPDDT_Flash_PROGRAMER;
      }
 }

  /*** Don't write any code pass this line, or it will be deleted during code generation. ***/
  /*** RTOS startup code. Macro PEX_RTOS_START is defined by the RTOS component. DON'T MODIFY THIS CODE!!! ***/
  #ifdef PEX_RTOS_START
    PEX_RTOS_START();                  /* Startup of the selected RTOS. Macro is defined by the RTOS component. */
  #endif
  /*** End of RTOS startup code.  ***/
  /*** Processor Expert end of main routine. DON'T MODIFY THIS CODE!!! ***/
  for(;;) {
    if(exit_code != 0) {
      break;
    }
  }
  return exit_code;
  /*** Processor Expert end of main routine. DON'T WRITE CODE BELOW!!! ***/
} /*** End of main routine. DO NOT MODIFY THIS TEXT!!! ***/

START_FUNCTION_DEFINITION_RAMSECTION
  void CCIF_Callback(void)
  {
      /* Enable interrupt for Flash Command Complete */
      if ((FTFx_FCNFG & FTFx_FCNFG_CCIE_MASK) == 0u)
      {
          FTFx_FCNFG |= FTFx_FCNFG_CCIE_MASK;
      }
  }
END_FUNCTION_DEFINITION_RAMSECTION


void CCIF_Handler(void)
{
    /* Disable Flash Command Complete interrupt */  // 禁用 flash命令完成中断
    FTFx_FCNFG &= (~FTFx_FCNFG_CCIE_MASK);

    return;
}
/* END main */
/*!
** @}
*/
/*
** ###################################################################
**
**     This file was created by Processor Expert 10.1 [05.21]
**     for the NXP S32K series of microcontrollers.
**
** ###################################################################
*/
