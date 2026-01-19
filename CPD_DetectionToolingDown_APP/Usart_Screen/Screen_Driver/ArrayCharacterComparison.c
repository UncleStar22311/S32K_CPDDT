/*
 * ArrayCharacterComparison.c
 *
 *  Created on: 2020年12月2日
 *      Author: $liangzhixing
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "SEGGER_RTT.h"
#include "SEGGER_RTT_Conf.h"
#include "ulitity.h"
#include "Downloader_hmi_cmd_queue.h"
#include "ArrayStringDisplayTextModule.h"
#include "InterfaceID_DisplayBoxIDNumber.h"
#include "downloader_hmi_user_uart.h"
#include "ArrayCharacterComparison.h"
#include "FlashEepromConfiguration.h"


#include "Downloader_hmi_cmd_driver.h"
#include "IO_ButtonInterrupt.h"
//#include "IoHwAb_Dio.h"

//用于全局状态
AUTO_ReturnValue NoAuto_FlashCurrentState=CMD_Error;


bool ArrayComparison(const uint8 ArrayFir[],const uint8 ArraySec[])
{
	bool ReturnStatic;
	int  ComparingResults;
	if(ArrayFir==NULL||ArraySec==NULL) //判断地址为空的话，返回false
	{
		return false;
	}
	if(ArrayFir==ArraySec)  //判断相等的话，返回true
	{
		return true;
	}
	ComparingResults=strcmp(ArrayFir,ArraySec);

	if(0!=ComparingResults)
	{
		return false;
	}
	else if(0==ComparingResults)
	{
		return true;
	}

}

void OfflineProgrammerReceivesInstructionProcessing(ReturnCommandMsg Msg)
{
	int ReceivingCommandsFrequency=Msg.CmdAmout;

	int Step=0;
    switch(Step)
    {
        case 0:
        	  if(0<ReceivingCommandsFrequency)
        	  {
        		  JudgeAndCompareDownloaderCommands(Msg,Step);
        		  Step=1;
        		  //LPUART2_transmit_char(0x00);
        		  SEGGER_RTT_printf(0,"InstructionProcessing_Step=0 !\n");
        	  }
        	  else if(0==ReceivingCommandsFrequency)
        	  {
        		  //SEGGER_RTT_printf(0,"InstructionProcessing_Enter01 Error!\n");
        		  break;   //说明此处没有命令，屏蔽此处打印
        	  }
    	case 1:
    		   if(Step<ReceivingCommandsFrequency)
    		   {
    			 JudgeAndCompareDownloaderCommands(Msg,Step);  //存在问题
    			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=1 !\n");
    			 //LPUART2_transmit_char(0x01);
    			 Step=2;
    		   }
    		   else if(Step==ReceivingCommandsFrequency)
    		   {
    			  break;
    		   }
    	case 2:
    		   if(Step<ReceivingCommandsFrequency)
    		   {
    			 JudgeAndCompareDownloaderCommands(Msg,Step);
    			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=2 !\n");
    			 //LPUART2_transmit_char(0x02);
    		     Step=3;
    		   }
    		   else if(Step==ReceivingCommandsFrequency)
    		   {
    		    break;
    		   }

    	case 3:
        	   if(Step<ReceivingCommandsFrequency)
        	   {
        		 JudgeAndCompareDownloaderCommands(Msg,Step);
        		 SEGGER_RTT_printf(0,"InstructionProcessing_Step=3 !\n");
        		 //LPUART2_transmit_char(0x03);
        		 Step=4;
        	   }
        	   else if(Step==ReceivingCommandsFrequency)
        	   {
        		 break;
        	   }
    	case 4:
        	      if(Step<ReceivingCommandsFrequency)
        		   {
        			 JudgeAndCompareDownloaderCommands(Msg,Step);
        			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=4 !\n");
        			 //LPUART2_transmit_char(0x04);
        		     Step=5;
        		   }
        		   else if(Step==ReceivingCommandsFrequency)
        		   {
        		    break;
        		   }
    	case 5:
        		   if(Step<ReceivingCommandsFrequency)
        		   {
            		 JudgeAndCompareDownloaderCommands(Msg,Step);
            		 SEGGER_RTT_printf(0,"InstructionProcessing_Step=5 !\n");
            		 //LPUART2_transmit_char(0x05);
        		     Step=6;
        		   }
        		   else if(Step==ReceivingCommandsFrequency)
        		   {
        		    break;
        		   }
    	case 6:
        		   if(Step<ReceivingCommandsFrequency)
        		   {
        			 JudgeAndCompareDownloaderCommands(Msg,Step);
        			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=6 !\n");
        		     Step=7;
        		   }
        		   else if(Step==ReceivingCommandsFrequency)
        		   {
        		    break;
        		   }
    	case 7:
        		   if(Step<ReceivingCommandsFrequency)
        		   {
        			 JudgeAndCompareDownloaderCommands(Msg,Step);
        			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=7 !\n");
        		     Step=8;
        		   }
        		   else if(Step==ReceivingCommandsFrequency)
        		   {
        		    break;
        		   }
    	case 8:
        		   if(Step<ReceivingCommandsFrequency)
        		   {
        			 JudgeAndCompareDownloaderCommands(Msg,Step);
        			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=8 !\n");
        		     Step=9;
        		   }
        		   else if(Step==ReceivingCommandsFrequency)
        		   {
        		    break;
        		   }
    	case 9:
        		   if(Step<ReceivingCommandsFrequency)
        		   {
        			 JudgeAndCompareDownloaderCommands(Msg,Step);
        		     Step=10;
        		   }
        		   else if(Step==ReceivingCommandsFrequency)
        		   {
        		    break;
        		   }
    	case 10:
        		   if(Step<ReceivingCommandsFrequency)
        		   {
        			 JudgeAndCompareDownloaderCommands(Msg,Step);
        		     Step=11;
        		   }
        		   else if(Step==ReceivingCommandsFrequency)
        		   {
        		    break;
        		   }
    	case 11:
        		   if(Step<ReceivingCommandsFrequency)
        		   {
        			 JudgeAndCompareDownloaderCommands(Msg,Step);
        		     Step=12;
        		   }
        		   else if(Step==ReceivingCommandsFrequency)
        		   {
        		    break;
        		   }
    	case 12:
        		   if(Step<ReceivingCommandsFrequency)
        		   {
        			 JudgeAndCompareDownloaderCommands(Msg,Step);
        		     Step=13;
        		   }
        		   else if(Step==ReceivingCommandsFrequency)
        		   {
        		    break;
        		   }
    	case 13:
        		   if(Step<ReceivingCommandsFrequency)
        		   {
        			 JudgeAndCompareDownloaderCommands(Msg,Step);
        		     Step=14;
        		   }
        		   else if(Step==ReceivingCommandsFrequency)
        		   {
        		    break;
        		   }
    	case 14:
    		       SEGGER_RTT_printf(0,"InstructionProcessing_Enter14 Error!\n");
    	default:
    		       //SEGGER_RTT_printf(0,"InstructionProcessing_default Error!\n");
    		       break;
    }


   return 0;
}

////2021/01/11
//AUTO_ReturnValue AUTO_OfflineProgrammerReceivesInstructionProcessing(ReturnCommandMsg Msg)
//{
//	int ReceivingCommandsFrequency=Msg.CmdAmout;
//	AUTO_ReturnValue AUTO_OfflineProgrammerReturnValue=CMD_Error;
//	int Step=0;
//    switch(Step)
//    {
//        case 0:
//        	  if(0<ReceivingCommandsFrequency)
//        	  {
//        		  ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        		  Step=1;
//        		  LPUART2_transmit_char(0x00);
//        		  SEGGER_RTT_printf(0,"InstructionProcessing_Step=0 !\n");
//        	  }
//        	  else if(0==ReceivingCommandsFrequency)
//        	  {
//        		  //SEGGER_RTT_printf(0,"InstructionProcessing_Enter01 Error!\n");
//        		  break;   //说明此处没有命令，屏蔽此处打印
//        	  }
//    	case 1:
//    		   if(Step<ReceivingCommandsFrequency)
//    		   {
//    			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);  //存在问题
//    			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=1 !\n");
//    			 LPUART2_transmit_char(0x01);
//    			 Step=2;
//    		   }
//    		   else if(Step==ReceivingCommandsFrequency)
//    		   {
//    			  break;
//    		   }
//    	case 2:
//    		   if(Step<ReceivingCommandsFrequency)
//    		   {
//    			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//    			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=2 !\n");
//    			 LPUART2_transmit_char(0x02);
//    		     Step=3;
//    		   }
//    		   else if(Step==ReceivingCommandsFrequency)
//    		   {
//    		    break;
//    		   }
//
//    	case 3:
//        	   if(Step<ReceivingCommandsFrequency)
//        	   {
//        		 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        		 SEGGER_RTT_printf(0,"InstructionProcessing_Step=3 !\n");
//        		 LPUART2_transmit_char(0x03);
//        		 Step=4;
//        	   }
//        	   else if(Step==ReceivingCommandsFrequency)
//        	   {
//        		 break;
//        	   }
//    	case 4:
//        	    if(Step<ReceivingCommandsFrequency)
//        		{
//        	      ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        		  SEGGER_RTT_printf(0,"InstructionProcessing_Step=4 !\n");
//        		  LPUART2_transmit_char(0x04);
//        		  Step=5;
//        		 }
//        		 else if(Step==ReceivingCommandsFrequency)
//        		 {
//        		    break;
//        		 }
//    	case 5:
//        		   if(Step<ReceivingCommandsFrequency)
//        		   {
//        			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//            		 SEGGER_RTT_printf(0,"InstructionProcessing_Step=5 !\n");
//            		 LPUART2_transmit_char(0x05);
//        		     Step=6;
//        		   }
//        		   else if(Step==ReceivingCommandsFrequency)
//        		   {
//        		    break;
//        		   }
//    	case 6:
//        		   if(Step<ReceivingCommandsFrequency)
//        		   {
//        			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=6 !\n");
//        		     Step=7;
//        		   }
//        		   else if(Step==ReceivingCommandsFrequency)
//        		   {
//        		    break;
//        		   }
//    	case 7:
//        		   if(Step<ReceivingCommandsFrequency)
//        		   {
//        			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=7 !\n");
//        		     Step=8;
//        		   }
//        		   else if(Step==ReceivingCommandsFrequency)
//        		   {
//        		    break;
//        		   }
//    	case 8:
//        		   if(Step<ReceivingCommandsFrequency)
//        		   {
//        			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        			 SEGGER_RTT_printf(0,"InstructionProcessing_Step=8 !\n");
//        		     Step=9;
//        		   }
//        		   else if(Step==ReceivingCommandsFrequency)
//        		   {
//        		    break;
//        		   }
//    	case 9:
//        		   if(Step<ReceivingCommandsFrequency)
//        		   {
//        			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        		     Step=10;
//        		   }
//        		   else if(Step==ReceivingCommandsFrequency)
//        		   {
//        		    break;
//        		   }
//    	case 10:
//        		   if(Step<ReceivingCommandsFrequency)
//        		   {
//        			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        		     Step=11;
//        		   }
//        		   else if(Step==ReceivingCommandsFrequency)
//        		   {
//        		    break;
//        		   }
//    	case 11:
//        		   if(Step<ReceivingCommandsFrequency)
//        		   {
//        			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        		     Step=12;
//        		   }
//        		   else if(Step==ReceivingCommandsFrequency)
//        		   {
//        		    break;
//        		   }
//    	case 12:
//        		   if(Step<ReceivingCommandsFrequency)
//        		   {
//        			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        		     Step=13;
//        		   }
//        		   else if(Step==ReceivingCommandsFrequency)
//        		   {
//        		    break;
//        		   }
//    	case 13:
//        		   if(Step<ReceivingCommandsFrequency)
//        		   {
//        			 ReceivingCommandsFrequency=AUTO_JudgeAndCompareDownloaderCommands(Msg,Step);
//        		     Step=14;
//        		   }
//        		   else if(Step==ReceivingCommandsFrequency)
//        		   {
//        			   ReceivingCommandsFrequency=CMD_Error;
//        		    break;
//        		   }
//    	case 14:
//    		       SEGGER_RTT_printf(0,"InstructionProcessing_Enter14 Error!\n");
//    	default:
//    		       //SEGGER_RTT_printf(0,"InstructionProcessing_default Error!\n");
//    		       break;
//    }
//
//
//   return AUTO_OfflineProgrammerReturnValue;
//}



//判断回传命令，并显示到串口屏上
void JudgeAndCompareDownloaderCommands(ReturnCommandMsg Msg,int CurCmdNum)
{
	int PartCurCmdNum=CurCmdNum;
	if(DownloaderCmdSize==Msg.ReturnCommand[PartCurCmdNum].CmdSize)  //如果当前指令是6个字符串的长度，则进入此判断
	{
		SEGGER_RTT_printf(0,"Downloader=================66\n\n");
		//将离线烧写器的数据存入到数组，按已经分好的指令单元进行判断
	   for(int i=0,j=Msg.ReturnCommand[PartCurCmdNum].StartPoint;i<DownloaderCmdSize;i++,j++)
	   {
			AlternateComparisonArrayCmd[i]=Downloader_cmd_buffer[j];    //存在问题

			SEGGER_RTT_printf(0,"JudgeAndCompareDownloaderCommands Num %d Ls %x StartPoint %d!\n\n",i,AlternateComparisonArrayCmd[i],Msg.ReturnCommand[PartCurCmdNum].StartPoint);
	   }

      /*刷写成功命令*/
	  if(ArrayComparison(DownloaderRespondedFlashingSuccess,AlternateComparisonArrayCmd))
	  {
		    SEGGER_RTT_printf(0,"DownloaderRespondedFlashingSuccess\n\n");
		    SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingSuccess);
			//SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingSuccess);
		    SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFlashingSuccess);

		    //刷写成功给标志位
		    NoAuto_FlashCurrentState=FlashingSuccess;
	  }
	  else if(ArrayComparison(DownloaderRespondedFlashingSuccess,AlternateComparisonArrayCmd))
	  {
	 		    SEGGER_RTT_printf(0,"DownloaderRespondedFlashingSuccess\n\n");
	 		    SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingSuccess);
	 			//SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingSuccess);
	 		   SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFlashingSuccess);

	  }
	  else if(ArrayComparison(DownloaderRespondedFlashingReady,AlternateComparisonArrayCmd))
      {
		    SEGGER_RTT_printf(0,"DownloaderRespondedFlashingReady\n\n");
     		SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayPleaseComfirmFlash);
     		NoAuto_FlashCurrentState=FlashingReady;
      }
	  /*刷写失败命令*/
	  else if(ArrayComparison(DownloaderRespondedFlashingFailed,AlternateComparisonArrayCmd))
	  {
		  SEGGER_RTT_printf(0,"DownloaderRespondedFlashingFailed\n\n");
		  //SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
		  SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayCleanCMD);
		  SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingFailed);
		  SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFlashingFailed);
		  NoAuto_FlashCurrentState=FlashingFailed;
	  }
	  //下位机回复初始化错误、显示刷写失败
	  else if(ArrayComparison(DownloaderlnitErrorFailed,AlternateComparisonArrayCmd))
	  {
	 	 SEGGER_RTT_printf(0,"DownloaderlnitErrorFailed\n\n");
	 	 //SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
	 	 //SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
	 	 SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingFailed);
	 	 SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFlashingFailed);
	 	 NoAuto_FlashCurrentState=lnitErrorFailed;
	  }
	 /*刷写上电成功命令*/
	  else if(ArrayComparison(DownloaderRespondedPoweredonSuccess,AlternateComparisonArrayCmd))
	  {
		   SEGGER_RTT_printf(0,"DownloaderRespondedPoweredonSuccess\n\n");
		   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayPoweredonSuccess);
		   NoAuto_FlashCurrentState=PoweredonSuccess;
	  }
	 /*刷写准备就绪命令*/
	  else if(ArrayComparison(DownloaderRespondedReadySuccess,AlternateComparisonArrayCmd))
	  {
		   SEGGER_RTT_printf(0,"DownloaderRespondedReadySuccess\n\n");
		   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayReady);
		   Downloader_SetTextCMD(MCURequestCurrentProgramName);
		   FlashPromgramerEnable=true;
		   NoAuto_FlashCurrentState=ReadySuccess;
	  }
	  //确认刷写回复
	  else if(ArrayComparison(DownloaderConfirmFlashStart,AlternateComparisonArrayCmd))
	  {
	 	   SEGGER_RTT_printf(0,"DownloaderConfirmFlashStart\n\n");
	 	   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayConfirmFlashStart);
	  }
	  //确认刷写开始回复
	  else if(ArrayComparison(DownloaderFlashStart,AlternateComparisonArrayCmd))
	  {
		   SEGGER_RTT_printf(0,"DownloaderFlashStart\n\n");
		   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashStart);
		   NoAuto_FlashCurrentState=ConfirmFlashStart;
	  }
	  //下位机回复准备就绪
	  else if(ArrayComparison(DownloaderConfirmReadyOK,AlternateComparisonArrayCmd))
	  {
	 	   SEGGER_RTT_printf(0,"DownloaderConfirmReadyOK\n\n");
	 	   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayConfirmReadyOK);
	 	   NoAuto_FlashCurrentState=FlashStartING;
	  }
	  //下位机回复正在刷写09
	  else if(ArrayComparison(DownloaderFlashStartING09,AlternateComparisonArrayCmd))
	  {
	 	   SEGGER_RTT_printf(0,"DownloaderConfirmReadyOK\n\n");
	 	   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayPleaseFlashStartING);
	 	   SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayPleaseFlashStartING);
	  }
	  //下位机回复正在刷写16
	  else if(ArrayComparison(DownloaderFlashStartING16,AlternateComparisonArrayCmd))
	  {
	 	   SEGGER_RTT_printf(0,"DownloaderConfirmReadyOK\n\n");
	 	   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayPleaseFlashStartING);
	 	   SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayPleaseFlashStartING);
	 	   NoAuto_FlashCurrentState=FlashStartING;
	  }
	  //下位机回复正在刷写5D
	  else if(ArrayComparison(DownloaderFlashStartING5D,AlternateComparisonArrayCmd))
	  {
	 	   SEGGER_RTT_printf(0,"DownloaderConfirmReadyOK\n\n");
	 	   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayPleaseFlashStartING);
	 	   SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayPleaseFlashStartING);
	 	   NoAuto_FlashCurrentState=FlashStartING;
	  }
	  else if(0x77==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint]||0x55==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint])
	  {
		  SEGGER_RTT_printf(0,"DownloaderCMD Have Error！ \n\n");
	  }
	}
	else if(DownloaderCmdSize<Msg.ReturnCommand[PartCurCmdNum].CmdSize)
	{
		SEGGER_RTT_printf(0,"Downloader>>>>>>>>>>>>>>>>66\n\n");
		SEGGER_RTT_printf(0,"Msg.ReturnCommand[PartCurCmdNum].StartPoint %d PartCurCmdNum=%d\n\n",Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint],PartCurCmdNum);
		//字符串的首字节为0X77，并且长度大于六
		if(0x77==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint])
		{
			for(int i=0,j=Msg.ReturnCommand[PartCurCmdNum].StartPoint+4;i<Msg.ReturnCommand[PartCurCmdNum].CmdSize-6;i++,j++)
			{
				ScreenDisplayFileName[i]=Downloader_cmd_buffer[j];   //首字符是具有标识性的0X77应该在转发的时候去掉，以防出现乱码；未改20210109
			}
				SEGGER_RTT_printf(0,"Downloader_READFILLNAME_Success\n\n");


			SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
			//LPUART2_transmit_char(0xFF);
			SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayFileName);

			 //将当前刷写程序命令显示到开始检测页面
			SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayCleanCMD);
			SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFileName);

			for(int i=0,j=Msg.ReturnCommand[PartCurCmdNum].StartPoint+4;i<Msg.ReturnCommand[PartCurCmdNum].CmdSize-6;i++,j++)
			{
				ScreenDisplayFileName[i]=0;   //清除数组内容
			}
		}
		else if(0x55==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint])
		{
		 	//SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayReadCurrentProgramName);
			for(int i=0,j=Msg.ReturnCommand[PartCurCmdNum].StartPoint+4;i<Msg.ReturnCommand[PartCurCmdNum].CmdSize-6;i++,j++)
			{
				ScreenDisplayFileName[i]=Downloader_cmd_buffer[j];   //首字符是具有标识性的0X77应该在转发的时候去掉，以防出现乱码；未改20210109
			}
			SEGGER_RTT_printf(0,"Downloader_READFILLNAME_Success\n\n");


			SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
			//LPUART2_transmit_char(0xFF);
			SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayFileName);

			 //将当前刷写程序命令显示到开始检测页面
			SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayCleanCMD);
			SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFileName);

			for(int i=0,j=Msg.ReturnCommand[PartCurCmdNum].StartPoint+4;i<Msg.ReturnCommand[PartCurCmdNum].CmdSize-6;i++,j++)
			{
				ScreenDisplayFileName[i]=0;   //清除数组内容
			}

		}
		//防止刷写成功指令漏掉，多加一次效验判断，发送成功刷写命令
	    else if(0x99==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint])
	    {
			if(0x99==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint+2])
			{
				SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingSuccess);
				SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFlashingSuccess);
			}
		}
		else
		{
			SEGGER_RTT_printf(0,"OfflineProgrammer Error!");
		}
	}
	return 0;
}







////自动接收离线烧写器的命令
//AUTO_ReturnValue AUTO_JudgeAndCompareDownloaderCommands(ReturnCommandMsg Msg,int CurCmdNum)
//{
//	int PartCurCmdNum=CurCmdNum;
//	AUTO_ReturnValue ReturnValue=CMD_Error;//判断返回值类型
//	if(DownloaderCmdSize==Msg.ReturnCommand[PartCurCmdNum].CmdSize)  //如果当前指令是6个字符串的长度，则进入此判断
//	{
//		SEGGER_RTT_printf(0,"Downloader=================66\n\n");
//		//将离线烧写器的数据存入到数组，按已经分好的指令单元进行判断
//	   for(int i=0,j=Msg.ReturnCommand[PartCurCmdNum].StartPoint;i<DownloaderCmdSize;i++,j++)
//	   {
//			AlternateComparisonArrayCmd[i]=Downloader_cmd_buffer[j];    //存在问题
//
//			SEGGER_RTT_printf(0,"JudgeAndCompareDownloaderCommands Num %d Ls %x StartPoint %d!\n\n",i,AlternateComparisonArrayCmd[i],Msg.ReturnCommand[PartCurCmdNum].StartPoint);
//	   }
//
//      /*刷写成功命令*/
//	  if(ArrayComparison(DownloaderRespondedFlashingSuccess,AlternateComparisonArrayCmd))
//	  {
//		    SEGGER_RTT_printf(0,"DownloaderRespondedFlashingSuccess\n\n");
//		    SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingSuccess);
//			//SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingSuccess);
//	  }
//	  else if(ArrayComparison(DownloaderRespondedFlashingReady,AlternateComparisonArrayCmd))
//      {
//		    SEGGER_RTT_printf(0,"DownloaderRespondedFlashingReady\n\n");
//     		SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayPleaseComfirmFlash);
//      }
//	  /*刷写失败命令*/
//	  else if(ArrayComparison(DownloaderRespondedFlashingFailed,AlternateComparisonArrayCmd))
//	  {
//		  SEGGER_RTT_printf(0,"DownloaderRespondedFlashingFailed\n\n");
//		  SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
//		  SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
//		  SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingFailed);
//	  }
//	  //下位机回复初始化错误、显示刷写失败
//	  else if(ArrayComparison(DownloaderlnitErrorFailed,AlternateComparisonArrayCmd))
//	  {
//	 	 SEGGER_RTT_printf(0,"DownloaderlnitErrorFailed\n\n");
//	 	 SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
//	 	 SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
//	 	 SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingFailed);
//	  }
//	 /*刷写上电成功命令*/
//	  else if(ArrayComparison(DownloaderRespondedPoweredonSuccess,AlternateComparisonArrayCmd))
//	  {
//		   SEGGER_RTT_printf(0,"DownloaderRespondedPoweredonSuccess\n\n");
//		   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayPoweredonSuccess);
//	  }
//	 /*刷写准备就绪命令*/
//	  else if(ArrayComparison(DownloaderRespondedReadySuccess,AlternateComparisonArrayCmd))
//	  {
//		   SEGGER_RTT_printf(0,"DownloaderRespondedReadySuccess\n\n");
//		   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayReady);
//	  }
//	  //确认刷写回复
//	  else if(ArrayComparison(DownloaderConfirmFlashStart,AlternateComparisonArrayCmd))
//	  {
//	 	   SEGGER_RTT_printf(0,"DownloaderConfirmFlashStart\n\n");
//	 	   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayConfirmFlashStart);
//	  }
//	  //确认刷写开始回复
//	  else if(ArrayComparison(DownloaderFlashStart,AlternateComparisonArrayCmd))
//	  {
//		   SEGGER_RTT_printf(0,"DownloaderFlashStart\n\n");
//		   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashStart);
//	  }
//	  //下位机回复准备就绪
//	  else if(ArrayComparison(DownloaderConfirmReadyOK,AlternateComparisonArrayCmd))
//	  {
//	 	   SEGGER_RTT_printf(0,"DownloaderConfirmReadyOK\n\n");
//	 	   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayConfirmReadyOK);
//	  }
//	  //下位机回复正在刷写
//	  else if(ArrayComparison(DownloaderFlashStartING09,AlternateComparisonArrayCmd))
//	  {
//	 	   SEGGER_RTT_printf(0,"DownloaderConfirmReadyOK\n\n");
//	 	   SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayPleaseFlashStartING);
//	  }
//	  //下位机回复正在刷写
//	  else if(ArrayComparison(DownloaderFlashStartING16,AlternateComparisonArrayCmd))
//	  {
//	 	 	SEGGER_RTT_printf(0,"DownloaderConfirmReadyOK\n\n");
//	 	 	SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayPleaseFlashStartING);
//	  }
//	  //下位机回复正在刷写
//	  else if(ArrayComparison(DownloaderFlashStartING5D,AlternateComparisonArrayCmd))
//	  {
//	 	 	SEGGER_RTT_printf(0,"DownloaderConfirmReadyOK\n\n");
//	 	 	SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayPleaseFlashStartING);
//	  }
//	  else if(0x77==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint])
//	  {
//		  SEGGER_RTT_printf(0,"DownloaderCMD Have Error！ \n\n");
//	  }
//	}
//	else if(DownloaderCmdSize<Msg.ReturnCommand[PartCurCmdNum].CmdSize)
//	{
//		SEGGER_RTT_printf(0,"Downloader>>>>>>>>>>>>>>>>66\n\n");
//		//字符串的首字节为0X77，并且长度大于六
//		if(0x77==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint])
//		{
//			for(int i=0,j=Msg.ReturnCommand[PartCurCmdNum].StartPoint+4;i<Msg.ReturnCommand[PartCurCmdNum].CmdSize-6;i++,j++)
//			{
//				ScreenDisplayFileName[i]=Downloader_cmd_buffer[j];   //首字符是具有标识性的0X77应该在转发的时候去掉，以防出现乱码；未改20210109
//			}
//			SEGGER_RTT_printf(0,"Downloader_FILLNAME_Success\n\n");
////            if(ArrayComparison(TestProgramName_CPD_TEST_APP,ScreenDisplayFileName))
////            {
////            	ReturnValue=ReturnValue_OK;
////            }
////            else if(!ArrayComparison(TestProgramName_CPD_TEST_APP,ScreenDisplayFileName))
////            {
////            	ReturnValue=ReturnValue_Error;
////            }
//
//			SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
//			//LPUART2_transmit_char(0xFF);
//		    SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayFileName);
//
//		    //将当前刷写程序命令显示到开始检测页面
//		    SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayCleanCMD);
//		    SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFileName);
//
//		    ReturnValue=ReturnValue_OK;
//		    for(int i=0,j=Msg.ReturnCommand[PartCurCmdNum].StartPoint+4;i<Msg.ReturnCommand[PartCurCmdNum].CmdSize-6;i++,j++)
//		    {
//		    	ScreenDisplayFileName[i]=0;   //清除数组内容
//		    }
//		}
//		else if(0x55==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint])
//		{
//			SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayReadCurrentProgramName);
//			for(int i=0,j=Msg.ReturnCommand[PartCurCmdNum].StartPoint+4;i<Msg.ReturnCommand[PartCurCmdNum].CmdSize-6;i++,j++)
//			{
//				ScreenDisplayFileName[i]=Downloader_cmd_buffer[j];   //首字符是具有标识性的0X77应该在转发的时候去掉，以防出现乱码；未改20210109
//			}
//			SEGGER_RTT_printf(0,"Downloader_READFILLNAME_Success\n\n");
//
//
//			SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayCleanCMD);
//			//LPUART2_transmit_char(0xFF);
//			SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,ScreenDisplayFileName);
//
//			 //将当前刷写程序命令显示到开始检测页面
//			SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayCleanCMD);
//		    SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,ScreenDisplayFileName);
//
//		    ReturnValue=ReturnValue_OK;
//			for(int i=0,j=Msg.ReturnCommand[PartCurCmdNum].StartPoint+4;i<Msg.ReturnCommand[PartCurCmdNum].CmdSize-6;i++,j++)
//			{
//				ScreenDisplayFileName[i]=0;   //清除数组内容
//			}
//
//		}
//		//防止刷写成功指令漏掉，多加一次效验判断
//		else if(0x99==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint])
//		{
//			if(0x99==Downloader_cmd_buffer[Msg.ReturnCommand[PartCurCmdNum].StartPoint+2])
//			{
//			    SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_Third_Program,ScreenDisplayFlashingSuccess);
//			}
//		}
//		else
//		{
//			SEGGER_RTT_printf(0,"OfflineProgrammer Error!");
//		}
//	}
//	return ReturnValue;
//}
//
//
///******/
////判断调整离线烧写器当前程序为测试程序，然后下载，并检测到下载成功为止
////硬件只设计一版可刷程序
//Std_ReturnType AutomaticallyJudgeAndFlashTheTestProgram(ReturnCommandMsg Msg)
//{
//	Std_ReturnType AutomaticallyReturnType;
//	AUTO_ReturnValue OfflineProgrammerReturnType=ReturnValue_Error;
////	 //发送下一个命令，直到正确的烧写程序被找到,测试时烧写器失败
////	 while(ReturnValue_OK==AUTO_OfflineProgrammerReceivesInstructionProcessing(Msg))
////	 {
////		 Downloader_SetTextCMD(Downloader_Next_Program);
////	 }
////	 Downloader_SetTextCMD(Downloader_ConfirmFlashing_Program);
////	//返回的是离线烧写器的状态
////	 if(FlashingFailed==AUTO_OfflineProgrammerReceivesInstructionProcessing(Msg))
////	 {
////		 SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,AutomaticFlashingProgramFailed);
////		 AutomaticallyReturnType=E_NOT_OK;
////	 }
////	 else if(FlashingFailed==AUTO_OfflineProgrammerReceivesInstructionProcessing(Msg))
////	 {
////		 SetTextValue(InterfaceID_StartDetect,StartDetect_DisplayBoxID_Display_BeganDetect,AutomaticFlashingProgramSuccess);
////		 AutomaticallyReturnType=E_OK;
////	 }
//	//将当前命令显示到开始下载界面
//	if(ReturnValue_OK==AUTO_OfflineProgrammerReceivesInstructionProcessing(Msg))
//	{
//		AutomaticallyReturnType=E_OK;
//	}
//
//   return AutomaticallyReturnType;
//}
