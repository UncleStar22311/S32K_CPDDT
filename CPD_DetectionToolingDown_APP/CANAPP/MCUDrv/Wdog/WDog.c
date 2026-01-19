 /*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: watchdog.c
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

#include "WDog.h"
#include "watchdog.h"
#include "pin_mux.h"

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : WDog_Init
*
* Description   : Init watchdog module.
*
* Inputs        : None
*
* Outputs       : None
*
* Limitations   : Timeout: 15 ms @ 16MHz IRC clock
*
************************************************************************************************
END_FUNCTION_HDR */

void WDog_Init(void)
{	
	/* initialize the WDOG   */
    //#if EXTERN_WDOG_DISABLE
    WDOG_DRV_Init(INST_WATCHDOG, &watchdog_Config0);
	//#else
    //WDog_Disable();
    //#endif
}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : WDog_ResetMCU
*
* Description   : wait forever to reset the mcu
*
* Inputs        : None
*
* Outputs       : None
*
* Limitations   : None
*
************************************************************************************************
END_FUNCTION_HDR */
void WDog_ResetMCU(void)
{
	while(1)
	{;}
}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : WDog_Feed
*
* Description   : Service watchdog
*
* Inputs        : None
*
* Outputs       : None
*
* Limitations   : None
*
************************************************************************************************
END_FUNCTION_HDR */
void WDog_Feed(void)
{
    //#if EXTERN_WDOG_DISABLE
	//WDOG_DRV_Trigger(INST_WATCHDOG);
	//#else
	static uint8 PTC5Value = 0;
	PTC5Value = ~ PTC5Value;
	PINS_DRV_WritePin(PTC,5,PTC5Value);
	WDOG_DRV_Trigger(INST_WATCHDOG);
	//#endif
}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : WDog_Init
*
* Description   : Init watchdog module.
*
* Inputs        : None
*
* Outputs       : None
*
* Limitations   : Timeout: 15 ms @ 16MHz IRC clock
*
************************************************************************************************
END_FUNCTION_HDR */
void WDog_DeInit(void)
{
	/* initialize the WDOG   */
	WDOG_DRV_Deinit(INST_WATCHDOG);

}
/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : WDog_Disable
*
* Description   : Disable watchdog module.
*
* Inputs        : None
*
* Outputs       : None
*
* Limitations   : Timeout: 15 ms @ 16MHz IRC clock
*
************************************************************************************************
END_FUNCTION_HDR */
void WDog_Disable (void)
{
    WDOG->CNT=0xD928C520; 	/* Unlock watchdog */
    WDOG->TOVAL=0x0000FFFF;	/* Maximum timeout value */
    WDOG->CS = 0x00002100;    /* Disable watchdog */
}


