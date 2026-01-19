 /*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: Timer.c
************************************************************************************************
*   Project/Product @:
*   Title           @:
*   Author          @: zhongliang.Yang
************************************************************************************************
*   Description     @:
*
************************************************************************************************
*   Limitations     @: None
*
************************************************************************************************
*
************************************************************************************************
*   Revision History:
* 
*   Version     Date          Initials           CR#         Descriptions
*   --------    -----------   ----------------   --------    -----------------------
*   1.0         2018/05/29    zhongliang.yang    N/A         Original
*   1.1         xxxx/xx/xx    xxxxx              N/A         xxxxxxxx
*
************************************************************************************************
* END_FILE_HDR*/
#include "Timer.h"


/*timer count*/
static uint32 gs_TimerCount = 0;
uint8 Tmr10msFlag = 0;
uint32 AutoSarnmtesetcnt = 0;

static const void Timer0ISR(TIM_PollingCallBack pCallBack);
/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : TIM_Init
*
* Description   : Init Timer Module
*
* Inputs        : none
*
* Outputs       : none
* 
* Limitations   : Only for Bootloader
*                 
************************************************************************************************
END_FUNCTION_HDR */
void TIM_Init(void)
{
	LPTMR_DRV_Init(INST_LPTMR1, &lpTmr1_config0,false);
	INT_SYS_InstallHandler(LPTMR0_IRQn,&Timer0ISR, (isr_t*) 0);
	INT_SYS_EnableIRQ(LPTMR0_IRQn);
	/* Start LPTMR counter */
	LPTMR_DRV_StartCounter(INST_LPTMR1);

}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : TIM_SleepInit
*
* Description   : Init Timing Wake Up Timer
*
* Inputs        : none
*
* Outputs       : none
* 
* Limitations   : Only for Bootloader
*                 
************************************************************************************************
END_FUNCTION_HDR */
void TIM_SleepInit(void)
{
    /*reset timer count*/
    gs_TimerCount = 0;
    
}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : TIM_Polling
*
* Description   : Polling function for Timer Module
*
* Inputs        : None
*
* Outputs       : None
* 
* Limitations   : 1.Only for  bootloader
*                 
************************************************************************************************
END_FUNCTION_HDR */

void TIM_Polling(TIM_PollingCallBack pCallBack)
{
	if(1 == LPTMR_DRV_GetCompareFlag(INST_LPTMR1))
	{
		gs_TimerCount += 1;
		//PINS_DRV_TogglePins(PTD, (1 << 16));
		//PINS_DRV_TogglePins(PTB, (1 << 10));
		pCallBack();
		/* clear flag*/
		LPTMR_DRV_ClearCompareFlag(INST_LPTMR1);
	}


}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : TIM_TimerCountGet
*
* Description   : Get the timer counts.
*
* Inputs        : None
*
* Outputs       : None
* 
* Limitations   : 1.Only for  bootloader
*                 
************************************************************************************************
END_FUNCTION_HDR */
uint32 TIM_TimerCountGet(void)
{	  
	return gs_TimerCount;
}
/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : Timer_DeInit
*
* Description   : Deinit all Timer related registers if necessary
*
* Inputs        : None
*
* Outputs       : None
* 
* Limitations   : 
*                 
************************************************************************************************
END_FUNCTION_HDR */
void TIM_DeInit(void)
{

}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : TIM_Polling
*
* Description   : Polling function for Timer Module
*
* Inputs        : None
*
* Outputs       : None
*
* Limitations   : 1.Only for  bootloader
*
************************************************************************************************
END_FUNCTION_HDR */
static const void Timer0ISR(TIM_PollingCallBack pCallBack)
{

		gs_TimerCount += 1;
		Tmr10msFlag = 1;
		LPTMR_DRV_ClearCompareFlag(INST_LPTMR1);
		AutoSarnmtesetcnt++;

}

