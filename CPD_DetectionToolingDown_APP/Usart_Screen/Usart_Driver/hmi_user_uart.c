/*
 * hmi_user_uart.c
 *
 *  Created on: 2020年9月25日
 *      Author: liangzhixing
 */
#include "hmi_user_uart.h"
#include "InterfaceID_DisplayBoxIDNumber.h"
#include "ArrayStringDisplayTextModule.h"

#include "FlashEepromConfiguration.h"
int Usart_NumCount=0;
//char MsgText_1[255]=0;
uint16   current_screen_id=255;

/**触摸屏开始检测按键***/
bool  TouchscreenBeganDetectState=false;
//硬件案件解决程序更新不到页面问题
bool  FlashPromgramerEnable=false;
/**触摸屏确定刷写按键***/
bool  TouchscreenConfirmFlashState=false;
/**触摸屏下一个程序按键***/
bool  TouchscreenNextProgramState=false;
/**触摸屏上一个程序按键***/
bool  TouchscreenPreviousProgramState=false;

/**触摸屏开始检测按键10秒计时掉电***/
bool  TouchscreenBeganDetectState_10Diaodan=false;


uint8_t  cmd_buffer[CMD_MAX_SIZE];

char QualifiedIDpage[15]={0xEE,0xB1,0x10,0x00,0x01,0x00,0x01,0xBA,0xCF,0xB8,0xF1,0xFF,0xFC,0xFF,0xFF};
char DisQualificationIDpage[17]={0xEE,0xB1,0x10,0x00,0x01,0x00,0x02,0xB2,0xBB,0xBA,0xCF,0xB8,0xF1,0xFF,0xFC,0xFF,0xFF};
char BackgroundGray[13]={0xEE,0xB1,0x18,0x00,0x01,0x00,0x01,0x84,0x10,0xFF,0xFC,0xFF,0xFF};
char BackgroundRed[13]= {0xEE,0xB1,0x18,0x00,0x01,0x00,0x02,0xF8,0x00,0xFF,0xFC,0xFF,0xFF};

char ClearTextContentID11[11]={0xEE,0xB1,0x10,0x00,0x01,0x00,0x01,0xFF,0xFC,0xFF,0xFF};
char ClearTextContentID12[11]={0xEE,0xB1,0x10,0x00,0x01,0x00,0x02,0xFF,0xFC,0xFF,0xFF};

char ClearBackgroundColorID11[13]={0xEE,0xB1,0x18,0x00,0x01,0x00,0x01,0xFF,0xFF,0xFF,0xFC,0xFF,0xFF};
char ClearBackgroundColorID12[13]={0xEE,0xB1,0x18,0x00,0x01,0x00,0x02,0xFF,0xFF,0xFF,0xFC,0xFF,0xFF};


//uint8 Qualified[6]={0xBA,0xCF,0x20,0x20,0xB8,0xF1};
//uint8 DisQualification[6]={0xB2,0xBB,0xBA,0xCF,0xB8,0xF1};

uint8 FileNameOne[32]={0x43,0x50,0x44,0x5F,0x45,0x33,0x5F,0x41,0x50,0x50,0x5F,0x43,0x52,0x43,0x5F,0x42,0x6F,0x6F,0x74,0x5F,0x32,0x30,0x32,0x30,0x31,0x31,0x32,0x38,0x2E,0x68,0x65,0x78};


void Screen_Usart1_Nvic_init_IRQs(void)
{

	PCC->PCCn[PCC_LPUART1_INDEX] &= ~PCC_PCCn_CGC_MASK;    /* Ensure clk disabled for config */
	PCC->PCCn[PCC_LPUART1_INDEX] |= PCC_PCCn_PCS(1)    /* Clock Src= 1 (SOSCDIV2_CLK) */
	                             |PCC_PCCn_CGC_MASK;     /* Enable clock for LPUART1 regs */
	//LPUART1->BAUD = 0x0F000034;  //波特率9600
	LPUART1->BAUD = 0x0D000005;  //波特率115200
	LPUART1->CTRL = 0x000C0000;

  	LPUART1->CTRL|=LPUART_CTRL_RIE_MASK ;
  	//S32_NVIC->ICPR[1] = 1 << (33 % 32);
  	//S32_NVIC->ISER[1] = 1 << (33 % 32);
  	S32_NVIC->ISER[(uint32_t)(LPUART1_RxTx_IRQn) >> 5U] = (uint32_t)(1UL << ((uint32_t)(LPUART1_RxTx_IRQn) & (uint32_t)0x1FU));
  	S32_NVIC->IP[33] = 0xB;

}

void LPUART1_transmit_char(char send)
{    /* Function to Transmit single Char */
  while((LPUART1->STAT & LPUART_STAT_TDRE_MASK)>>LPUART_STAT_TDRE_SHIFT==0);
                                   /* Wait for transmit buffer to be empty */
  LPUART1->DATA=send;              /* Send data */
}


char LPUART1_receive_char(void)
{    /* Function to Receive single Char */
    char recieve;
    while((LPUART1->STAT & LPUART_STAT_RDRF_MASK)>>LPUART_STAT_RDRF_SHIFT==0);
                                       /* Wait for received buffer to be full */
    recieve= LPUART1->DATA;            /* Read received data*/
    return recieve;
}


void LPUART1_transmit_string(char data_string[])  {  /* Function to Transmit whole string */
  uint32_t i=0;
  while(data_string[i] != '\0')  {           /* Send chars one at a time */
    LPUART1_transmit_char(data_string[i]);
    i++;
  }
}


void LPUART1_transmit_charDateArray(char Array[],int length)
{
	//int lengths=strlen(Array);
	//int length=sizeof(Array)/sizeof(char);
	int Step=0;
	while(length!=0)
	{           /* Send chars one at a time */
	 LPUART1_transmit_char(Array[Step++]);
	 length--;
	}
}


void SendChar(char P)
{
  	while((LPUART1->STAT & LPUART_STAT_TDRE_MASK)>>LPUART_STAT_TDRE_SHIFT==0);
  	                                   /* Wait for transmit buffer to be empty */
  	LPUART1->DATA=P;              /* Send data */
}


/**寄存器配置串口的中断函数****/
void LPUART1_RxTx_IRQHandler(void)
{
	uint8_t rev;
	int OrderCount=0;
	Usart_NumCount++;
	OrderCount++;
	if(10000==Usart_NumCount)Usart_NumCount=0;
	 	/**清除中断**/
	 	/* Toggle LED0 */
	    //SEGGER_RTT_printf(0,"LPUART1 Usart_NumCount IS  %d!\n\n",Usart_NumCount);
        /*Each character is interrupted once*/
	    if (LPUART1->STAT & 0x00200000)    //
	    {
	    		rev = LPUART1->DATA;
	    		queue_push(rev);
	    		//LPUART1_transmit_char(rev);   // Serial port printout
	    		SEGGER_RTT_printf(0,"rev_screen_num_%d__0x%x_\n",OrderCount,rev);

	    }
}

uint16 CheckCRC16(uint8 *buffer,uint16 n)
{
    uint16 crc0 = 0x0;
    uint16 crc1 = 0xffff;

    if(n>=2)
    {
        crc0 = ((buffer[n-2]<<8)|buffer[n-1]);
        AddCRC16(buffer,n-2,&crc1);
    }

    return (crc0==crc1);
}

void AddCRC16(uint8 *buffer,uint16 n,uint16 *pcrc)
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

/**
 * Avoid confusing comments and use English comments
 * time: 2020.09.27
 * function: Message Receive processing flow
 * function name: ProcessMessage(PCTRL_MSG msg, uint16 size)
 * **/
void ProcessMessage(PCTRL_MSG msg, uint16 size )
{
	/**Received data instruction parsing**/
	uint16 size_self=size;
    uint8 cmd_type = msg->cmd_type;                   //数据类型
    uint8 ctrl_msg = msg->ctrl_msg;                   //消息的类型
    uint8 control_type = msg->control_type;           //控件的类型
    uint16 screen_id = PTR2U16(&msg->screen_id);
    uint16 control_id = PTR2U16(&msg->control_id);    //控件ID
    uint32 value = PTR2U32(msg->param);               //numerical value
    current_screen_id=screen_id;

    SEGGER_RTT_printf(0,"ProcessMessage size_self is %d cmd_type is  %d,control_type %d,screen_id %d,control_id %d,ctrl_msg %d,value_state %d\n",size_self,cmd_type,control_type,screen_id,control_id,ctrl_msg,value);

    switch(cmd_type)
    {
#if 0
		case NOTIFY_TOUCH_PRESS:
		case NOTIFY_TOUCH_RELEASE:
			NotifyTouchXY(cmd_buffer[1],PTR2U16(cmd_buffer+2),PTR2U16(cmd_buffer+4));
			break;
		case NOTIFY_WRITE_FLASH_OK:
			NotifyWriteFlash(1);
			break;
		case NOTIFY_WRITE_FLASH_FAILD:
			NotifyWriteFlash(0);
			break;
		case NOTIFY_READ_FLASH_OK:
			NotifyReadFlash(1,cmd_buffer+2,size-6);
			break;
		case NOTIFY_READ_FLASH_FAILD:
			NotifyReadFlash(0,0,0);
			break;
		case NOTIFY_READ_RTC:
			NotifyReadRTC(cmd_buffer[2],cmd_buffer[3],cmd_buffer[4],cmd_buffer[5],cmd_buffer[6],cmd_buffer[7],cmd_buffer[8]);
			break;
#endif
    case NOTIFY_CONTROL:
        {
            if(ctrl_msg==MSG_GET_CURRENT_SCREEN)   //Screen ID change notification
            {
                //NotifyScreen(screen_id);
            	SEGGER_RTT_printf(0,"current_screen_id  0x01 _%d \n",current_screen_id);
            }
            else
            {
//            	if(NOTIFY_TOUCH_PRESS)        // Can be detected
//            	{
//            		SEGGER_RTT_printf(0,"NOTIFY_TOUCH_PRESS is  _%c\n",ctrl_msg);
//            	}
//            	else if(NOTIFY_TOUCH_RELEASE) // Can be detected
//            	{
//            		SEGGER_RTT_printf(0,"NOTIFY_TOUCH_RELEASE is  _%c\n",ctrl_msg);
//           	}
//            	else
            	{
            		switch(control_type)
            		{
						case kCtrlButton:
							 {
								 if((TouchscreenBeganDetectState==false)&&(control_id==StartDetect_DisplayBoxID_Button_BeganDetect)&&(InterfaceID_StartDetect==screen_id)&&(msg->param[1]==0x73))  //&&(msg->param[1]==0x61) (control_id==6)&&(0==screen_id)&&
								 {
									 TouchscreenBeganDetectState=true;
									 SEGGER_RTT_printf(0,"kCtrlButton cmd is 0x01 =0x%c \n",msg->param[1]);
								 }
								 if((TouchscreenConfirmFlashState==false)&&(control_id==ManualFlashProgram_DisplayBoxID_Button_ConfirmFlash)&&(InterfaceID_ManualFlashProgram==screen_id)&&(msg->param[1]==0x65))  //&&(msg->param[1]==0x61) (control_id==6)&&(0==screen_id)&&
								 {
									 TouchscreenConfirmFlashState=true;
									 SEGGER_RTT_printf(0,"kCtrlButton cmd is 0x01 =0x%c \n",msg->param[1]);
								 }
								 if((TouchscreenNextProgramState==false)&&(control_id==ManualFlashProgram_DisplayBoxID_Button_NextProgram)&&(InterfaceID_ManualFlashProgram==screen_id)&&(msg->param[1]==0x6e))  //&&(msg->param[1]==0x61) (control_id==6)&&(0==screen_id)&&
								 {
									 TouchscreenNextProgramState=true;
									 SEGGER_RTT_printf(0,"kCtrlButton cmd is 0x01 =0x%c \n",msg->param[1]);
								 }
								 if((TouchscreenPreviousProgramState==false)&&(control_id==ManualFlashProgram_DisplayBoxID_Button_PreviousProgram)&&(InterfaceID_ManualFlashProgram==screen_id)&&(msg->param[1]==0x70))  //&&(msg->param[1]==0x61) (control_id==6)&&(0==screen_id)&&
								 {
									 TouchscreenPreviousProgramState=true;
									 SEGGER_RTT_printf(0,"kCtrlButton cmd is 0x01 =0x%c \n",msg->param[1]);
								 }

							 //NotifyButton(screen_id,control_id,msg->param[1]);
							 }
							 break;

					case kCtrlMenu:   //下滑菜单
					     {
					    	 if((InterfaceID_ManualFlashProgram==screen_id)&&(msg->param[0]==0x00))   //使用离线刷写器
					    	 {
					    		Self_WriteDataToEEprom(USE_FSH);
					    	 	SEGGER_RTT_printf(0,"kCtrlMenu cmd  0 is =0x%c  \n",msg->param[1]);  //不使用离线刷写器   //打印会乱码
					    	 }
					    	 if((InterfaceID_ManualFlashProgram==screen_id)&&(msg->param[0]==0x01))
					    	 {
					    		Self_WriteDataToEEprom(NUSEFSH);
					    	 	SEGGER_RTT_printf(0,"kCtrlMenu cmd 1 is =0x%c \n",msg->param[0]);
					    	 }
					     }

						break;
#if 0
					case kCtrlProgress:
						NotifyProgress(screen_id,control_id,value);
						break;
					case kCtrlSlider:
						NotifySlider(screen_id,control_id,value);
						break;
					case kCtrlMeter:
						NotifyMeter(screen_id,control_id,value);
						break;
					case kCtrlMenu:
						NotifyMenu(screen_id,control_id,msg->param[0],msg->param[1]);
						break;
					case kCtrlSelector:
						NotifySelector(screen_id,control_id,msg->param[0]);
						break;
					case kCtrlRTC:
						NotifyTimer(screen_id,control_id);
						break;
#endif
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
    }
}


/**
 * Avoid confusing comments and use English comments
 * time: 2021.01.19
 * function: 显示合格，不合格并且带背景色
 * function name: Self_SetTextValueControlBackColor()
 * **/
void Self_SetTextValueControlBackColor(uint16 Screen_id,uint16 Control_id, Qualified_Type Qualified_Msg)
{
	Qualified_Type Qualified_MsgPe=Qualified_Msg;

	if(Display_Qualified==Qualified_MsgPe)
	{
		SetTextValue(Screen_id,Control_id,Qualified);
		SetControlBackColor(Screen_id,Control_id,0x0400); //GREEN
	}
	else if(Display_DisQualification==Qualified_MsgPe)
	{
		SetTextValue(Screen_id,Control_id,DisQualification);
		SetControlBackColor(Screen_id,Control_id,0xF800); //RED
	}
	else if(Display_DisQualification_HighAdhesion==Qualified_MsgPe)
	{
		SetTextValue(Screen_id,Control_id,DisQualification_HighAdhesion);
		SetControlBackColor(Screen_id,Control_id,0xF800); //RED
	}
	else if(Display_DisQualification_LowAdhesion==Qualified_MsgPe)
	{
		SetTextValue(Screen_id,Control_id,DisQualification_LowAdhesion);
		SetControlBackColor(Screen_id,Control_id,0xF800); //RED
	}
}


/**
 * Avoid confusing comments and use English comments
 * time: 2020.09.27
 * function: Message Send processing flow
 * function name: UpdateUI()
 * **/
void UpdateUI()
{
    /*************************/
    //if(current_screen_id==2)
    {
    	//文本设置和显示
//        if(LPTMR0_10ms_Count%900==1)
//        {
//        	LPUART1_transmit_charDateArray(QualifiedIDpage,sizeof(QualifiedIDpage)/sizeof(char));
//        	LPUART1_transmit_charDateArray(BackgroundGray,sizeof(BackgroundGray)/sizeof(char));
//        	//SetControlBackColor(1,1,0xF800);//RED
//        }
//        if(LPTMR0_10ms_Count%400==1)
//        {
//        	SetControlBackColor(1,2,0x001F);
//        	LPUART1_transmit_charDateArray(DisQualificationIDpage,sizeof(DisQualificationIDpage)/sizeof(char));
//        	LPUART1_transmit_charDateArray(BackgroundRed,sizeof(BackgroundRed)/sizeof(char));
//        }
//        if(LPTMR0_10ms_Count%100==1)
//        {
//             //SetControlBackColor(1,2,0x001F); //BLUE
//             LPUART1_transmit_charDateArray(ClearTextContentID11,sizeof(ClearTextContentID11)/sizeof(char));
//             LPUART1_transmit_charDateArray(ClearTextContentID12,sizeof(ClearTextContentID12)/sizeof(char));
//
//			 LPUART1_transmit_charDateArray(ClearBackgroundColorID11,sizeof(ClearBackgroundColorID11)/sizeof(char));
//			 LPUART1_transmit_charDateArray(ClearBackgroundColorID12,sizeof(ClearBackgroundColorID12)/sizeof(char));
//        }

#if 0
          SetTextValue(1,3,Qualified);
          SetControlBackColor(1,3,0x0400); //GREEN
          SetTextValue(1,4,DisQualification);
          SetControlBackColor(1,4,0xF800); //RED

#endif
          SetTextValue(InterfaceID_ManualFlashProgram,ManualFlashProgram_DisplayBoxID_Display_First_Program,FileNameOne);
          SetTextValue(InterfaceID_First_TestResults,First_TestResultsSerial_03,Qualified);
          SetControlBackColor(InterfaceID_First_TestResults,First_TestResultsSerial_03,0x0400); //GREEN
          //SetScreen(2);
//          if(LPTMR0_10ms_Count%500==0)
//          {
//			  for(int i=0;(i<3)&&(LPTMR0_10ms_Count%500==0);i++)
//			  {
//				  SetScreen(i);
//			  }
//          }
          //SetTextValue(1,5,DisQualification);

//        for(uint16 i=6;i<14;i++)
//        {
//        	 SetTextValue(1,i,Qualified);
//        	 SetControlBackColor(1,i,0x0400); //GREEN
//        }

    }
    /********************************/
}

