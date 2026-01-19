/*
 * Downloader_hmi_cmd_queue.h
 *
 *  Created on: 2020年11月14日
 *      Author: $liangzhixing
 */

#ifndef DOWNLOADER_HMI_CMD_QUEUE_H_
#define DOWNLOADER_HMI_CMD_QUEUE_H_

//适应串口屏驱动
#include "ulitity.h"


#define ReturnCommandSize 30U //离线器回传命令的数量预留空间

typedef struct DownloaderReturnCommand
{
	int CmdSize;    //离线器回传命令的大小
	int StartPoint; //离线器回传命令的起始位置
}DownloaderReturnCommand;


typedef struct ReturnCommandMsg
{
	int CmdAmout;  //离线器回传命令的数量
	DownloaderReturnCommand ReturnCommand[ReturnCommandSize];
}ReturnCommandMsg;



typedef unsigned char Downloaderdata;
typedef unsigned short Downloadersize;

/*!
*  \brief  清空指令数据
*/
//extern int HexToAscii(unsigned char *pHexStr,unsigned char *pAscStr);
//extern char  AsciiToHex(unsigned char * pAscii, unsigned char * pHex);

extern void Downloader_queue_reset(void);

/*!
* \brief  添加指令数据
* \detial 串口接收的数据，通过此函数放入指令队列
*  \param  _data 指令数据
*/
extern void Downloader_queue_push(Downloaderdata _data);

/*!
*  \brief  从指令队列中取出一条完整的指令
*  \param  cmd 指令接收缓存区
*  \param  buf_len 指令接收缓存区大小
*  \return  指令长度，0表示队列中无完整指令
*/
extern ReturnCommandMsg Downloader_queue_find_cmd(Downloaderdata *cmd,Downloadersize buf_len);




#endif /* DOWNLOADER_HMI_CMD_QUEUE_H_ */
