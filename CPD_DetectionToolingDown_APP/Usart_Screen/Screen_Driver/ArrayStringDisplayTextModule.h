/*
 * ArrayStringDisplayTextModule.h
 *
 *  Created on: 2020年12月7日
 *      Author: $liangzhixing
 */

#ifndef SCREEN_DRIVER_ARRAYSTRINGDISPLAYTEXTMODULE_H_
#define SCREEN_DRIVER_ARRAYSTRINGDISPLAYTEXTMODULE_H_

#include "ulitity.h"
//离线烧写器刷写固定命令


/*
*时间：2021.01.11
*功能：函数参数，设置读写的电平类型
*函数名：AUTO_ReturnValue
*/
typedef enum
{
    //返回程序名与输入名相等
	ReturnValue_OK=0,
	//返回程序名与输入名不相等
	ReturnValue_Error,
	//返回程序名与输入名不相等
	CMD_Error,

	//以下为刷写程序流程返回命令2021/01/11
	//刷写成功命令
	FlashingSuccess,
	//刷写准备
	FlashingReady,
	//刷写失败
	FlashingFailed,
	//初始化错误
	lnitErrorFailed,
	//上电成功命令
	PoweredonSuccess,
	//准备就绪命令
	ReadySuccess,
	//确认刷写开始
	ConfirmFlashStart,
	//刷写开始
	FlashStart,
	//准备就绪
	ConfirmReadyOK,
	//正在刷写
	FlashStartING,

}AUTO_ReturnValue;


typedef struct C{
uint8 SHIWEI;
uint8 GEWEI;
uint8 BAIWEI;

}ExtractDigits;

//typedef struct AllFinallyErrorC{
//	uint8 Er01[3]; //01
//	uint8 Er02[3]; //02
//	uint8 Er03[3]; //03
//
//	uint8 Er04[3];  //04
//	uint8 Er05[3]; //01
//	uint8 Er06[3]; //02
//	uint8 Er07[3]; //03
//	uint8 Er08[3]; //04
//}AllFinallyErrorCountDigit;


#define ScreenDisplayReservedSpaceSize  40
#define DownloaderCmdSize  6U

/**烧写器回复刷写失败**/
extern uint8 DownloaderRespondedFlashingFailed[6];
extern uint8 DownloaderRespondedFlashingSuccess[6];
extern uint8 DownloaderRespondedPoweredonSuccess[6];
extern uint8 DownloaderRespondedReadySuccess[6];
extern uint8 DownloaderRespondedFlashingReady[6];
extern uint8 DownloaderConfirmFlashStart[6];
extern uint8 DownloaderFlashStart[6];
extern uint8 DownloaderConfirmReadyOK[6];
extern uint8 DownloaderFlashStartING09[6];
extern uint8 DownloaderFlashStartING16[6];
extern uint8 DownloaderFlashStartING5D[6];
extern uint8 ReadCurrentProgramNameOfflineProgrammer[6];

extern uint8 DownloaderlnitErrorFailed[6];

//串口屏显示检测结果合格/不合格/高粘连/低粘连
extern uint8 Qualified[6];
extern uint8 DisQualification[6];
extern uint8 DisQualification_HighAdhesion[6];
extern uint8 DisQualification_LowAdhesion[6];

//串口屏ic:0 id:18显示屏接收错误信息
extern uint8 ScreenReceivesTheWrongCommand[18];
extern uint8 ScreenDisplayFlashingSuccess[18];
extern uint8 ScreenDisplayFlashingFailed[18];
extern uint8 ScreenDisplayPoweredonSuccess[18];
extern uint8 ScreenDisplayReady[20];

//2021/01/11
extern uint8 ScreenDisplayConfirmFlashStart[16];
extern uint8 ScreenDisplayFlashStart[12];
extern uint8 ScreenDisplayConfirmReadyOK[18];

extern uint8 ScreenDisplayFlashingNext[6];
extern uint8 ScreenDisplayFlashingLast[6];
extern uint8 ScreenDisplayFlashingComfirmFlash[32];
extern uint8 ScreenDisplayFlashingReadOut[16];
extern uint8 ScreenDisplayStateTest[16];
extern uint8 ScreenDisplayPleaseComfirmFlash[34];

extern uint8 ScreenDisplayPleaseFlashStartING[18];
extern uint8 ScreenDisplayReadCurrentProgramName[16];
extern uint8 ScreenDisplayCleanCMD[1];

//extern AllFinallyErrorCountDigit AllFinallyErrorCountDisNum;
extern uint8 AllFinallyErrorCountDisNum[8][3];
extern uint8 ErrorCountDigitItem[11];
extern uint8 ScreenDisplayFileName[ScreenDisplayReservedSpaceSize];
extern uint8 AlternateComparisonArrayCmd[DownloaderCmdSize];  //存放命令缓冲区

extern uint8 TestProgramName_CPD_TEST_APP[ScreenDisplayReservedSpaceSize];

extern uint8 AutomaticFlashingProgramFailed[12];
extern uint8 AutomaticFlashingProgramSuccess[12];
#endif /* SCREEN_DRIVER_ARRAYSTRINGDISPLAYTEXTMODULE_H_ */
