/*
 * ArrayCharacterComparison.h
 *
 *  Created on: 2020Äê12ÔÂ2ÈÕ
 *      Author: $liangzhixing
 */

#ifndef SCREEN_DRIVER_ARRAYCHARACTERCOMPARISON_H_
#define SCREEN_DRIVER_ARRAYCHARACTERCOMPARISON_H_
#include"Downloader_hmi_cmd_queue.h"
#include"FlashEepromConfiguration.h"
#include"ArrayStringDisplayTextModule.h"

#include"ulitity.h"
#define E_NOT_OK    0x01
extern AUTO_ReturnValue NoAuto_FlashCurrentState;


extern bool ArrayComparison(const uint8 ArrayFir[],const uint8 ArraySec[]);
extern void OfflineProgrammerReceivesInstructionProcessing(ReturnCommandMsg Msg);
extern void JudgeAndCompareDownloaderCommands(ReturnCommandMsg Msg,int CurCmdNum);
//extern AUTO_ReturnValue AUTO_JudgeAndCompareDownloaderCommands(ReturnCommandMsg Msg,int CurCmdNum);
//
//extern Std_ReturnType AutomaticallyJudgeAndFlashTheTestProgram(ReturnCommandMsg Msg);
//extern AUTO_ReturnValue AUTO_OfflineProgrammerReceivesInstructionProcessing(ReturnCommandMsg Msg);
#endif /* SCREEN_DRIVER_ARRAYCHARACTERCOMPARISON_H_ */
