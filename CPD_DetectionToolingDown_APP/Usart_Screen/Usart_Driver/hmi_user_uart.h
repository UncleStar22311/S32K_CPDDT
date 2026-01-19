/*
 * hmi_user_uart.h
 *
 *  Created on: 2020年9月25日
 *      Author: liangzhixing
 */

#ifndef USART_DRIVER_HMI_USER_UART_H_
#define USART_DRIVER_HMI_USER_UART_H_

#include "ulitity.h"
#include "cmd_process.h"

#include "S32K148.h"
#include <stdint.h>
#include <stdio.h>
#include "SEGGER_RTT.h"
#include "SEGGER_RTT_Conf.h"
#include "hmi_driver.h"
#include "IO_ButtonInterrupt.h"
#include "cmd_queue.h"


extern int Usart_NumCount;
extern uint16 current_screen_id;

//2021.01.19  向串口屏发送质量合格不合格
typedef enum Qualified
{
	Display_Qualified=0,
	Display_DisQualification,
	Display_DisQualification_HighAdhesion,
	Display_DisQualification_LowAdhesion,
    Error,
}Qualified_Type;


/*Fetch the queue command buffer*/
extern uint8_t  cmd_buffer[CMD_MAX_SIZE];
/**触摸屏开始检测按键***/
extern bool  TouchscreenBeganDetectState;
/**触摸屏确定刷写按键***/
extern bool  TouchscreenConfirmFlashState;
/**触摸屏下一个程序按键***/
extern bool  TouchscreenNextProgramState;
/**触摸屏上一个程序按键***/
extern bool  TouchscreenPreviousProgramState;
//extern char MsgText_1[255];
extern bool  FlashPromgramerEnable;

extern bool  TouchscreenBeganDetectState_10Diaodan;


void SendChar(char P);
char LPUART1_receive_char(void);
void LPUART1_transmit_char(char send);

void LPUART1_transmit_string(char data_string[]);
void LPUART1_transmit_charDateArray(char Array[],int length);


void LPUART1_RxTx_IRQHandler(void);
void Screen_Usart1_Nvic_init_IRQs(void);

uint16 CheckCRC16(uint8 *buffer,uint16 n);
void AddCRC16(uint8 *buffer,uint16 n,uint16 *pcrc);

void ProcessMessage( PCTRL_MSG msg, uint16 size );

void Self_SetTextValueControlBackColor(uint16 Screen_id,uint16 Control_id, Qualified_Type Qualified_Msg);
void UpdateUI();
#endif /* USART_DRIVER_HMI_USER_UART_H_ */
