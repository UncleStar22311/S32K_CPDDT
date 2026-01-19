/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       : App_Boot.c
************************************************************************************************
*   Project/Product : Bootloader
*   Title           : 
*   Author          : zhongliang.Yang 
************************************************************************************************
*   Description     : 
*                     
************************************************************************************************
*   Limitations     : None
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

#include "App_Boot.h"


static void   ResetMCUHandle (void);
static void   Boot_ReprogramCallBack(void);
static void   Boot_ResetMCUCallBack(void);


/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : Boot_ResetProcess
*
* Description   : Response to the ECU rest request.
*
* Inputs        : none
*
* Outputs       : none
*
* Limitations   : Only for Bootloader
*
************************************************************************************************
END_FUNCTION_HDR */
void Boot_CheckToBoot(void)
{
	if(gsPendingFlag == 0x1)
	{
		gsPendingFlag = 0x0;
		Boot_ReprogramCallBack();
	}
	else if (gsPendingFlag == 0x2)
	{
		gsPendingFlag = 0x0;
		Boot_ResetMCUCallBack();
	}
	else if(gsPendingFlag == 0xFF)
	{
        gsPendingFlag = 0;
		ResetMCUHandle();
	}
}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : Boot_ReprogramCallBack
*
* Description   : Set the reprogramming flag and reset the ECU.
*
* Inputs        : none
*
* Outputs       : none
*
* Limitations   : Only for Bootloader
*
************************************************************************************************
END_FUNCTION_HDR */
void Boot_ReprogramCallBack(void)
{
	/*set reprogram flag*/
	uint32 Dcm_ReprogrammingAddr ;
	uint32 Dcm_SPresponseFlagAddr ;

	Dcm_ReprogrammingAddr = DCM_REPROGRAMFLAG ;
	Dcm_SPresponseFlagAddr = DCM_SPREPONSFLAG ;

	*((uint32*) Dcm_ReprogrammingAddr) = 0xAA55A5B5U;
	*((uint32*) Dcm_SPresponseFlagAddr) = spresponseflag;

	/*reset ECU*/
	ResetMCUHandle();
}
/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : Boot_ResetMCUCallBack
*
* Description   : Reset the ECU.
*
* Inputs        : none
*
* Outputs       : none
*
* Limitations   : Only for Bootloader
*
************************************************************************************************
END_FUNCTION_HDR */
void Boot_ResetMCUCallBack(void)
{

	uint32 Dcm_ResetAddr ;
	uint32 Dcm_SPresponseFlagAddr ;

	Dcm_ResetAddr = DCM_RESETFLAG ;
	Dcm_SPresponseFlagAddr = DCM_SPREPONSFLAG ;
	*((uint32*) Dcm_ResetAddr) = 0xAA55A502U;
	*((uint32*) Dcm_SPresponseFlagAddr) = spresponseflag;

	//gs_Dcm_ResetFlag = 0x02U;

    /*reset ECU*/
    ResetMCUHandle();
}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : ResetMCUHandle
*
* Description   : Reset the ECU.
*
* Inputs        : none
*
* Outputs       : none
*
* Limitations   : Only for Bootloader
*
************************************************************************************************
END_FUNCTION_HDR */
static void ResetMCUHandle(void)
{
	while(1)
	{
		;
	}
}
