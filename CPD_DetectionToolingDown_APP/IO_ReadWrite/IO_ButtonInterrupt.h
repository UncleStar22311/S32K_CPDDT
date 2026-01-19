/*
 * IO_ButtonInterrupt.h
 *
 *  Created on: 2020年9月27日
 *      Author: $liangzhixing
 */

#ifndef IO_BUTTONINTERRUPT_H_
#define IO_BUTTONINTERRUPT_H_

#include <stdint.h>
#include <stdbool.h>

#include "hmi_user_uart.h"
#include "Downloader_hmi_cmd_queue.h"
#include "cmd_queue.h"

#include "IoHwAb_Dio.h"


/**时间：2021/03/10**用来选择是否使用离线下载器****/
//#define Use_OnLine   0
//#define NUse_OnLine  1

extern _Bool Use_OnLine;
extern _Bool NUse_OnLine;

#define ButtonInterrupt_PTA_6   6U

#define KEY_PRESS_TIME  50
#define KEY_UP_TIME		500
#define Downloader_Offline_CMD_MAX_SIZE 64
#define CMD_Offline_MAX_SIZE 84

/**Extern Standard usage**/
extern int LPTMR0_10ms_Count;
extern _Bool Lptmr0_10ms_EnableToCanapp;
extern _Bool ButtonInterrupt_PTA6_State;
extern _Bool ButtonInterrupt_PTA6_Exit;
extern qsize  OfflinePramgerSize;
extern ReturnCommandMsg ALLOfflineMsg;
extern uint8_t  Downloader_Offline_cmd_buffer[Downloader_Offline_CMD_MAX_SIZE];
extern Mode_CPDDTCurrentTest_Type CurrentMode_CPDDTCurrentTest;
extern _Bool FlashPromgramerEnableToState;

extern int LPTMR0_DELAYCOUNT_20MS;
extern _Bool LPTMR0_DELAY_20MS_ONCENABLE;

extern int LPTMR0_SPE_DELAYCOUNT_20MS;
extern _Bool LPTMR0_SPE_DELAY_20MS_ONCENABLE;

extern int LPTMR0_FOR_DELAYCOUNT_20MS;
extern _Bool LPTMR0_FOR_DELAY_20MS_ONCENABLE;

typedef enum
{
	KEY_PRESS   = 0,
	KEY_DELAY,
	KEY_UP,

}State_Enum;

typedef enum
{
	ButtonInterrupt_PTA9_KEY_OFF  = 0,
	ButtonInterrupt_PTA9_KEY_ON   = 1,
}Key_State_Enum;



void ButtonInterrupt_PTA6_Handle();
void ButtonInterrupt_Handle_Function();

void LPTMR0_TimerInterrupt_Handle();
void LPTMR0_TimerInterrupt_Handle_Function();

void ButtonInterruptShakeEliminationProcessing();
void ButtonInterruptProcessingExit();
_Bool LPTMR0_DELAY_10MS(int LPTMR_10MS);
_Bool LPTMR0_SPE_DELAY_10MS(int LPTMR_10MS);
_Bool LPTMR0_FOR_DELAY_10MS(int LPTMR_10MS);
_Bool HardwaareDelay(int DelayTime);
#endif /* IO_BUTTONINTERRUPT_H_ */
