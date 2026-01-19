/*
 * Downloader_hmi_cmd_driver.c
 *
 *  Created on: 2020年11月17日
 *      Author: $liangzhixing
 */
#include "Downloader_hmi_cmd_driver.h"

/**2020/12/11**/
#include "Downloader_hmi_cmd_queue.h"
#include "downloader_hmi_user_uart.h"
#include "hmi_driver.h"

#include <unistd.h>


/*确定下一页*/
 uint8 Downloader_Next_Program[6]={0x66,0x06,0x00,0x00,0xFE,0xAD};  // 66 06 00 00 FE AD

/*确定上一页*/
 uint8 Downloader_Previous_Program[6]={0x66,0x06,0x00,0x00,0xFE,0xAD}; //AA 00 0F 02 00 00 00 44 B3

/*确定开始烧写*/
 uint8 Downloader_ConfirmFlashing_Program[6]={0x22,0x06,0x00,0x00,0xEA,0x5D};  //
/*已经开始烧写回复命令*/
 uint8 Downloader_StartingFlashing_Program[6]={0x33,0x06,0x00,0x00,0xEF,0x61};  //
/*烧写成功命令*/
 uint8 Downloader_FlashingSuccess_Program[6]={0x99,0x06,0x77,0x00,0xE9,0x49};   //
/*下位机准备就绪命令*/
 uint8 Downloader_Ready_Program[6]={0x99,0x06,0x22,0x00,0xD6,0x19};   //

///**请求当前离线下载器的程序文件名**/
uint8 MCURequestCurrentProgramName[6]={0x44,0x06,0x00,0x00,0xF4,0xD5};

#define Downloader_TX_8(P1)    Downloader_SEND_DATA((P1)&0xFF)         //
#define Downloader_TX_8N(P,N)  Downloader_SendNU8((uint8 *)P,N)      //
#define Downloader_TX_16(P1)   Downloader_TX_8((P1)>>8);Downloader_TX_8(P1)  //   Downloader_TX_8((P1)>>8);Downloader_TX_8(P1)              //
#define Downloader_TX_16N(P,N) Downloader_SendNU16((uint16 *)P,N)   //
#define Downloader_TX_32(P1)   Downloader_TX_16((P1)>>16);Downloader_TX_16((P1))     //Downloader_TX_16((P1)>>16);Downloader_TX_16((P1)&0xFFFF)


void Downloader_SEND_DATA(uint8 c)
{
	//Downloader_CheckCRC16(&c,1,&_crc16);   //enable 2020.09.28
	Downloader_SendChar(c);
}

void Downloader_SendNU8(uint8 *pData,uint16 nDataLen)
{
    uint16 i = 0;
    for (;i<nDataLen;++i)
    {
    	Downloader_TX_8(pData[i]);
    }
}

void Downloader_SendNU16(uint16 *pData,uint16 nDataLen)
{
    uint16 i = 0;
    for (;i<nDataLen;++i)
    {
    	Downloader_TX_16(pData[i]);
    }
}

void Downloader_BEGIN_CMD()
{
	Downloader_TX_8(0xAA);
   // _crc16 = 0XFFFF;      //CRC16
}

/**Downloader 的命令没有后缀**/
//void Downloader_END_CMD()
//{
//    uint16 crc16 = _crc16;  //2020.09.27  Cancel the efficacy
//    TX_16(crc16);           //enable 2020.09.28
//    TX_32(0XFFFCFFFF);
//}

void Downloader_SendStrings(uint8 *str)
{
	//SEGGER_RTT_printf(0,"LPUART2_0 Ls OK !\n\n");
    while(*str)
    {
    	Downloader_TX_8(*str);
        str++;
        //SEGGER_RTT_printf(0,"LPUART2_0 Ls OK !\n\n");
    }
}

/*Send offline_downloader commands*/
void Downloader_SetTextCMD(uint8 *str)
{
	//Downloader_BEGIN_CMD();
	//Downloader_SendStrings(str);
	/**可优化，数组长度放在第二个字节**/
	LPUART2_transmit_charDateArray(str,6);
	//SendStrings(str)
//  END_CMD();
}

/**Accept processing order**/
void Downloader_ProcessMessage(Downloader_MsgCmd msg, uint16 size )
{
	/**Received data instruction parsing**/
	uint16 size_self=0;
//    uint8 cmd_type = msg->cmd_type;                   //数据类型
//    uint8 ctrl_msg = msg->ctrl_msg;                   //消息的类型
//    uint8 control_type = msg->control_type;           //控件的类型
//    uint16 screen_id = PTR2U16(&msg->screen_id);
//    uint16 control_id = PTR2U16(&msg->control_id);    //控件ID
  //  uint32 value = Downloader_TX_32(msg-  >param);               //numerical value

   // SEGGER_RTT_printf(0,"DownloaderProcessMessage size_self is %d\n",size_self);

    //switch(cmd_type)
    {
#if 0
    case NOTIFY_CONTROL:
        {
            if(ctrl_msg==MSG_GET_CURRENT_SCREEN)   //Screen ID change notification
            {
                //NotifyScreen(screen_id);
            	SEGGER_RTT_printf(0,"current_screen_id  0x01 _%d \n",current_screen_id);
            }
            else
            {
            	{
            		switch(control_type)
            		{
						case kCtrlButton:
							 {
								 if((control_id==6)&&(0==screen_id))  //&&(msg->param[1]==0x61)
								 {
									 TouchscreenBeganDetectState=true;
									 SEGGER_RTT_printf(0,"kCtrlButton cmd is 0x01 =0x%c \n",msg->param[1]);
								 }
							 //NotifyButton(screen_id,control_id,msg->param[1]);
							 }
							 break;
					default:
						break;
					}
				}//else if
				break;
			}
        }
    case NOTIFY_HandShake: break;
        // NOTIFYHandShake();
    default:
        break;
#endif
    }

}


/**自动烧写程序，入参时正式程序的版本可以从内存（内存中的数据从串口屏获取并保存）中读取**/
void AutoDownloadOfflineDownloader(DownProVerType ProgramVer)
{
	DownProVerType ProgramVerSion=ProgramVer;
	//确认当前烧写器是否为所需版本
	ReturnCommandMsg AutoDownloadRequestMsg={0};
	/*请求当前文件名*/
	Downloader_SetTextCMD(MCURequestCurrentProgramName);

	//暂且认为接收数据不需要时间等待
	AutoDownloadRequestMsg=Downloader_queue_find_cmd(Downloader_cmd_buffer,CMD_MAX_SIZE);
	while(AutoDownloadRequestMsg.CmdAmout!=0)
	{
		AutoDownloadRequestMsg=Downloader_queue_find_cmd(Downloader_cmd_buffer,CMD_MAX_SIZE);
	}

	/**需要做一个**/
    //暂且认为接收到的数据已经装入第一个数组Buffer中
	if(0x77==Downloader_cmd_buffer[AutoDownloadRequestMsg.ReturnCommand[0].StartPoint])
	{
		switch(ProgramVerSion)
		{
		    /**T=0x54;E=0x45;S=0x53;**/
			case TESTHardwareProgram:

				 while(Downloader_cmd_buffer[AutoDownloadRequestMsg.ReturnCommand[0].StartPoint+4]==0x54&&
					   Downloader_cmd_buffer[AutoDownloadRequestMsg.ReturnCommand[0].StartPoint+5]==0x45&&
					   Downloader_cmd_buffer[AutoDownloadRequestMsg.ReturnCommand[0].StartPoint+6]==0x53&&
					   Downloader_cmd_buffer[AutoDownloadRequestMsg.ReturnCommand[0].StartPoint+7]==0x54
				      )
				 {
					 //发送下一个程序的命令
					 Downloader_SetTextCMD(Downloader_Next_Program);
					 //等待接收到串口程序
					 while(AutoDownloadRequestMsg.CmdAmout!=0)
					 {
					   AutoDownloadRequestMsg=Downloader_queue_find_cmd(Downloader_cmd_buffer,CMD_MAX_SIZE);
					 }
				 }
				 Downloader_SetTextCMD(Downloader_ConfirmFlashing_Program);
				 break;
			/**B=0x42;H=0x48;E=0x45;3=0x33**/
			case BHE3_ReleaseVersionProgram:

				while(Downloader_cmd_buffer[AutoDownloadRequestMsg.ReturnCommand[0].StartPoint+4]==0x42&&
					  Downloader_cmd_buffer[AutoDownloadRequestMsg.ReturnCommand[0].StartPoint+5]==0x48&&
					  Downloader_cmd_buffer[AutoDownloadRequestMsg.ReturnCommand[0].StartPoint+6]==0x45&&
					  Downloader_cmd_buffer[AutoDownloadRequestMsg.ReturnCommand[0].StartPoint+7]==0x33
					 )
				{
					//发送下一个程序的命令
					Downloader_SetTextCMD(Downloader_Next_Program);
					//等待接收到串口程序
				    while(AutoDownloadRequestMsg.CmdAmout!=0)
					{
						AutoDownloadRequestMsg=Downloader_queue_find_cmd(Downloader_cmd_buffer,CMD_MAX_SIZE);
					}
			    }
				Downloader_SetTextCMD(Downloader_ConfirmFlashing_Program);
				break;
		}

	}
	else
	{
		SEGGER_RTT_printf(0,"AutoDownloadOfflineDownloader Error!\n");
	}
    return 0;
}
