#ifndef LIN_APP_C
#define LIN_APP_C
#endif

#include "LINApp.h"

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : LINAppInit
************************************************************************************************
END_FUNCTION_HDR */
#define ISR(IsrName)       void IsrName(void)
extern ISR(LinIsr_0);

ISR(LinIsr_0){ Lin_Interrupt( 0 ); }

void LINAppInit(void)
{
	Lin_Init(Lin_Config_Ptr);
	Lin_Wakeup(0);
	/*LinTransceiver*/
	PCC->PCCn[PCC_PORTE_INDEX] |= PCC_PCCn_CGC_MASK; /* Enable clock for PORTE */
	PORTE->PCR[0]|= PORT_PCR_MUX(1);
    PTE->PDDR |= 1<<0;
    PTE->PDOR |= 1<<0;
    /********************/
	LinIf_Init(LINIF_NULL);
    LinIf_WakeUp(0);
 	LinIf_ScheduleRequest(0,1);
    sys_enableIsrSource(LPUART0_RxTx_IRQn, 0x60);
    sys_registerIsrHandler(LPUART0_RxTx_IRQn,(uint32)&LinIsr_0);
}


/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : LINApp
************************************************************************************************
END_FUNCTION_HDR */

void LINApp(void)
{
	static uint8 iMsgCycTim = 0;

#if 0
	uint8 i = 0;
	uint8 *ptr = gLinBuffer1;

	Lin_GetStatus(0,&ptr);

	for(i=0;i<8;i++)
	{
		gLinBuffer1[i] = *(ptr+i);
	}
#endif

#if 0
	gLinPdu.Cs = LIN_ENHANCED_CS;
	gLinPdu.Dl = 4;
	gLinPdu.Drc = LIN_SLAVE_RESPONSE;
	gLinPdu.Pid = 20;
	gLinPdu.SduPtr = gLinBuffer;

	Lin_SendFrame(0, &gLinPdu);


#endif


	LinIf_MainFunction();

	if(iMsgCycTim < 10)
	{
		iMsgCycTim++;
	}
	else
	{
		iMsgCycTim = 0;
		//LinIf_GotoSleep(0);
	}

}





