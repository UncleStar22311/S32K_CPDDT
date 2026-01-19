/*
 * Downloader_hmi_cmd_driver.h
 *
 *  Created on: 2020年11月17日
 *      Author: $liangzhixing
 */

#ifndef DOWNLOADER_CMD_DRIVER_DOWNLOADER_HMI_CMD_DRIVER_H_
#define DOWNLOADER_CMD_DRIVER_DOWNLOADER_HMI_CMD_DRIVER_H_
#include <stdint.h>
#include "ulitity.h"
#include "downloader_hmi_user_uart.h"

/**Offline downloader commands**/

extern uint8 Downloader_Next_Program[6];  //
extern uint8 Downloader_Previous_Program[6]; //AA 00 0F 02 00 00 00 44 B3

/*确定开始烧写*/
extern uint8 Downloader_ConfirmFlashing_Program[6];  //AA 00 03 02 00 00 00 54 B2
/*已经开始烧写回复命令*/
extern uint8 Downloader_StartingFlashing_Program[6];  //AA 01 03 02 00 00 00 55 63
/*烧写成功命令*/
extern uint8 Downloader_FlashingSuccess_Program[6];   //AA 01 03 04 00 00 00 55 EB
/*下位机准备就绪命令*/
extern uint8 Downloader_Ready_Program[6];   //
///**请求当前离线下载器的程序文件名**/
extern uint8 MCURequestCurrentProgramName[6];


/*Receive offline_downloader return command structure*/
typedef struct
{
    uint8    cmd_head;                    //帧头
    uint8    cmd_Length;                  //数据长度，包括帧头和效验在内
    uint8    cmd_Number;                   //命令编号
    uint8    cmd_msg[8];                  //命令消息
    uint8    param[256];                  //返回的文件名，最多256个字节

}Downloader_Msg,*Downloader_MsgCmd;

/**当前选择下载程序的版本号**/
typedef enum DownloadProgramVer
{

	TESTHardwareProgram=0,
	BHE3_ReleaseVersionProgram,
	X500_ReleaseVersionProgram,
	BE3L_ReleaseVersionProgram

}DownProVerType;




void Downloader_SEND_DATA(uint8 c);
void Downloader_SendNU8(uint8 *pData,uint16 nDataLen);
void Downloader_SendNU16(uint16 *pData,uint16 nDataLen);
void Downloader_BEGIN_CMD();
void Downloader_SendStrings(uint8 *str);

/*Send offline downloader commands*/
void Downloader_SetTextCMD(uint8 *str);
/**Accept processing order**/
void Downloader_ProcessMessage(Downloader_MsgCmd msg, uint16 size );
/**自动下载程序函数**/
void AutoDownloadOfflineDownloader(DownProVerType ProgramVer);
#endif /* DOWNLOADER_CMD_DRIVER_DOWNLOADER_HMI_CMD_DRIVER_H_ */
