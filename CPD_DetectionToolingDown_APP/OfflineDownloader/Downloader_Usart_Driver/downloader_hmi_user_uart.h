/*
 * downloader_hmi_user_uart.h
 *
 *  Created on: 2020年11月14日
 *      Author: $liangzhixing
 */

#ifndef DOWNLOADER_USART_DRIVER_DOWNLOADER_HMI_USER_UART_H_
#define DOWNLOADER_USART_DRIVER_DOWNLOADER_HMI_USER_UART_H_

#include "ulitity.h"
//#include "cmd_process.h"

#include "S32K148.h"
#include <stdint.h>
#include <stdio.h>
#include "SEGGER_RTT.h"
#include "SEGGER_RTT_Conf.h"

//#include "Platform_Types_yk.h"
//#include "hmi_driver.h"
//#include "IO_ButtonInterrupt.h"
//#include "cmd_queue.h"
/*时间：2020/11/14
 *功能：离线下载器串口
 */

/*Fetch the queue command buffer*/
#define Downloader_CMD_MAX_SIZE 64

extern int Downloader_Usart_NumCount;
extern uint8_t  Downloader_cmd_buffer[Downloader_CMD_MAX_SIZE];

void Downloader_SendChar(uint8 P);
char LPUART2_receive_char(void);
void LPUART2_transmit_char(uint8 send);

void LPUART2_transmit_string(uint8 data_string[]);
void LPUART2_transmit_charDateArray(uint8 Array[],int length);


void LPUART2_RxTx_IRQHandler(void);
void Downloader_Usart2_Nvic_init_IRQs(void);

uint16 Downloader_CheckCRC16(uint8 *buffer,uint16 n);
void Downloader_AddCRC16(uint8 *buffer,uint16 n,uint16 *pcrc);




#endif /* DOWNLOADER_USART_DRIVER_DOWNLOADER_HMI_USER_UART_H_ */
