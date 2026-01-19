/*
 * downloader_hmi_user_uart.c
 *
 *  Created on: 2020年11月14日
 *      Author: $liangzhixing
 */
#include "downloader_hmi_user_uart.h"
#include "Downloader_hmi_cmd_queue.h"

#include "ulitity.h"
int Downloader_Usart_NumCount=0;
uint8_t  Downloader_cmd_buffer[Downloader_CMD_MAX_SIZE];

void Downloader_Usart2_Nvic_init_IRQs(void)
{

	PCC->PCCn[PCC_LPUART2_INDEX] &= ~PCC_PCCn_CGC_MASK;    /* Ensure clk disabled for config */
	PCC->PCCn[PCC_LPUART2_INDEX] |= PCC_PCCn_PCS(1)    /* Clock Src= 1 (SOSCDIV2_CLK) */
	                             |PCC_PCCn_CGC_MASK;     /* Enable clock for LPUART1 regs */
	//LPUART2->BAUD = 0x0F000034;  //波特率 9600
	LPUART2->BAUD = 0x0D000005;  //波特率 115200
	LPUART2->CTRL = 0x000C0000;

  	LPUART2->CTRL|=LPUART_CTRL_RIE_MASK ;
  	//S32_NVIC->ICPR[1] = 1 << (33 % 32);
  	//S32_NVIC->ISER[1] = 1 << (33 % 32);
  	S32_NVIC->ISER[(uint32_t)(LPUART2_RxTx_IRQn) >> 5U] = (uint32_t)(1UL << ((uint32_t)(LPUART2_RxTx_IRQn) & (uint32_t)0x1FU));
  	S32_NVIC->IP[33] = 0xB;

}

void LPUART2_transmit_char(uint8 send)
{    /* Function to Transmit single Char */
  while((LPUART2->STAT & LPUART_STAT_TDRE_MASK)>>LPUART_STAT_TDRE_SHIFT==0);
                                   /* Wait for transmit buffer to be empty */
  LPUART2->DATA=send;              /* Send data */
}


char LPUART2_receive_char(void)
{    /* Function to Receive single Char */
    char recieve;
    while((LPUART2->STAT & LPUART_STAT_RDRF_MASK)>>LPUART_STAT_RDRF_SHIFT==0);
                                       /* Wait for received buffer to be full */
    recieve= LPUART2->DATA;            /* Read received data*/
    return recieve;
}


void LPUART2_transmit_string(uint8 data_string[])  {  /* Function to Transmit whole string */
  uint32_t i=0;
  while(data_string[i] != '\0')  {           /* Send chars one at a time */
    LPUART2_transmit_char(data_string[i]);
    i++;
  }
}


void LPUART2_transmit_charDateArray(uint8 Array[],int length)
{
	//int lengths=strlen(Array);
	//int length=sizeof(Array)/sizeof(char);
	int Step=0;
	while(length!=0)
	{           /* Send chars one at a time */
	 LPUART2_transmit_char(Array[Step++]);
	 length--;
	}
}


void Downloader_SendChar(uint8 P)
{
  	while((LPUART2->STAT & LPUART_STAT_TDRE_MASK)>>LPUART_STAT_TDRE_SHIFT==0);
  	                                   /* Wait for transmit buffer to be empty */
  	LPUART2->DATA=P;              /* Send data */
}


/**寄存器配置串口的中断函数****/
void LPUART2_RxTx_IRQHandler(void)
{
	uint8_t rev;
	int OrderCount=0;
	Downloader_Usart_NumCount++;
	OrderCount++;
	if(10000==Downloader_Usart_NumCount)Downloader_Usart_NumCount=0;
	 	/**清除中断**/
	 	/* Toggle LED0 */
	    //SEGGER_RTT_printf(0,"LPUART1 Usart_NumCount IS  %d!\n\n",Usart_NumCount);
        /*Each character is interrupted once*/
	    if (LPUART2->STAT & 0x00200000)    //
	    {
	    		rev = LPUART2->DATA;
	    		Downloader_queue_push(rev);
	    		//LPUART1_transmit_char(rev);   // Serial port printout
	    		SEGGER_RTT_printf(0,"rev_num_downloader_%d__0x%x_\n",OrderCount,rev);

	    }
}

uint16 Downloader_CheckCRC16(uint8 *buffer,uint16 n)
{
    uint16 crc0 = 0x0;
    uint16 crc1 = 0xffff;

    if(n>=2)
    {
        crc0 = ((buffer[n-2]<<8)|buffer[n-1]);
        Downloader_AddCRC16(buffer,n-2,&crc1);
    }

    return (crc0==crc1);
}

void Downloader_AddCRC16(uint8 *buffer,uint16 n,uint16 *pcrc)
{
    uint16 i,j,carry_flag,a;

    for (i=0; i<n; i++)
    {
        *pcrc=*pcrc^buffer[i];
        for (j=0; j<8; j++)
        {
            a=*pcrc;
            carry_flag=a&0x0001;
            *pcrc=*pcrc>>1;
            if (carry_flag==1)
                *pcrc=*pcrc^0xa001;
        }
    }
}

