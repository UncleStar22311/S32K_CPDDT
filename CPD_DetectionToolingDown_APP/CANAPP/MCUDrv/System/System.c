 /*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: System.c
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
#include "system.h"

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : Mcu_ClkSet
*
* Description   : MCU bus clock set. 
*
* Inputs        : None
*
* Outputs       : None
* 
* Limitations   : this function set clock to a target bus.
*                 
************************************************************************************************
END_FUNCTION_HDR */
void MCU_ClkSet(void)
{

	 CLOCK_DRV_Init(&clockMan1_InitConfig0);
     PINS_DRV_Init(NUM_OF_CONFIGURED_PINS, g_pin_mux_InitConfigArr);

}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : MCU_IntRemap
*
* Description   : remap MCU interrupt to sram 
*
* Inputs        : None
*
* Outputs       : None
* 
* Limitations   : 
*                 
************************************************************************************************
END_FUNCTION_HDR */
void MCU_IntRemap(void)
{
}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : MCU_DeInit
*
* Description   : Deinit all ,mcu related registers if necessary
*
* Inputs        : None
*
* Outputs       : None
* 
* Limitations   : 
*                 
************************************************************************************************
END_FUNCTION_HDR */
void MCU_DeInit(void)
{

}







