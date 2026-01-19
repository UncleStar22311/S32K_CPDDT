/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: DTC_Collect.c
************************************************************************************************
*   Project/Product @: 
*   Title           @: 
*   Author          @: 
************************************************************************************************
*   Description     @: 
*
************************************************************************************************
*   Limitations     @: 
*
************************************************************************************************
*
************************************************************************************************
*   Revision History:
* 
*    Version    Date          Initials       CR#             Descriptions
*   ---------   ----------    -------------  ----------    ---------------
*   1.0         2016/04/03   zhongliang.yang   N/A            Original 
*   1.1         xxxx/xx/xx      xxxxx         N/A            xxxxxxxx 
*     
************************************************************************************************
* END_FILE_HDR*/
#ifndef DTC_COLLECT_C
#define DTC_COLLECT_C
#endif

#include "DTC_Collect.h"
#if (USE_AUTOSARDEM_MODULE == STD_OFF)

#include "App_Dtc.h"


static uint16 DTC_FailTimes[DTC_COLLECT_NUM] ;
static sint8  DTC_TestFailTimes[DTC_COLLECT_NUM];

static uint8 DTC_This_Cycle_FailedFlag[DTC_COLLECT_NUM];
static uint8 DTC_Last_Cycle_FailedFlag[DTC_COLLECT_NUM];
static uint8 DTC_14ServiceClearFlag[DTC_COLLECT_NUM] = {DTC_FALSE};

static uint8 DTC_TestCheck(uint8 aIndex, uint8 testResult);
static void  DTC_ConfirmCheck(uint8 aIndex, uint8 testResult);
static void  DTC_Update(uint32 aDTCNumber, uint8 testResult);
static void  DTC_Result_Collect(void);


/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : DTC_Collect_Init
*
* Description   : DTC_Collect_Init.
*
* Inputs        : None
*
* Outputs       : None
*
* Limitations   : None
*
*********************************************************************************************************
END_FUNCTION_HDR */
void DTC_Collect_Init(void)
{
  	uint8 i = 0;
  	App_DTC_Init();
  	for(i=0;i<DTC_COLLECT_NUM;i++)
  	{			

  		DTC_This_Cycle_FailedFlag[i] = DTC_FALSE;
  		DTC_Last_Cycle_FailedFlag[i] = DTC_FALSE;
  		DTC_MOCycleCounter[i] = DTC_CLEAR_COUNTER_CLEAR;
  		DTC_FailTimes[i] = DTC_CLEAR_COUNTER_CLEAR;
		DTC_TestFailTimes[i] = DTC_CLEAR_COUNTER_CLEAR;
  		
  	}

}

/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name : DTC_Status_14Service_Hook
 *
 * Description   : The diagnose 14 service hook function.
 *
 * Inputs        : groupofDTC
 *
 * Outputs       : None
 *
 * Limitations   : None
 *
 ************************************************************************************************
END_FUNCTION_HDR */
void DTC_Status_14Service_Hook(uint32 groupofDTC)
{
	uint8 i = 0;
	uint8 tempResult = (uint8)0x00;
	tempResult &= ~((uint8)1U << 0);
	tempResult &= ~((uint8)1U << 1);
	tempResult &= ~((uint8)1U << 2);
	tempResult &= ~((uint8)1U << 3);

	#if (DTCStatusAvailabilityMask & (1 << 4)) != 0

	tempResult |= ((uint8)1U << 4);

	#endif

	tempResult &= ~((uint8)1U << 5);

	#if (DTCStatusAvailabilityMask & (1 << 6)) != 0

	tempResult |= ((uint8)1U << 6);

	#endif

	tempResult &= ~((uint8)1U << 7);
	
	for (i = 0;i < DTC_COLLECT_NUM;i++) 
	{
	    /*
	       According to the 14229,the rang maybe:
	       if((groupofDTC == 0xFFFFFFFF) ||
	       (((Current_DTC[i] & 0xF0000000) >= groupofDTC) && ((Current_DTC[i] & 0xF0000000) <= (groupofDTC | 0x30000000)))
	     */
	    /*but reference from the FAW diagnosis sepecification, and the JMC DTC setting ,the following code can satisfy the requirement*/
    
		if ((groupofDTC == 0xFFFFFFU) || (SupportedDTC[i] == groupofDTC))
		{
  			DTCStatus[i] = tempResult;
  			LastDTCStatus[i] = 	DTCStatus[i];
  			DTC_14ServiceClearFlag[i] = DTC_TRUE;
  			DTC_TestFailTimes[i] = DTC_FAILED_COUNTER_CLEAR;
  			DTC_FailTimes[i] = DTC_CLEAR_COUNTER_CLEAR;
  			DTC_MOCycleCounter[i] = DTC_CLEAR_COUNTER_START;
    	    DTC_AgingCnt[i] = DTC_CLEAR_COUNTER_CLEAR;
    	    DTC_This_Cycle_FailedFlag[i] = DTC_FALSE;
    		DTC_Last_Cycle_FailedFlag[i] = DTC_FALSE;    	
            DTC_OccurCnt[i] = DTC_CLEAR_COUNTER_CLEAR;
			#if (reportDTCSnapshotRecordByDTCNumber == STD_ON)
		    DTC_SnapshotClear();
			#endif 
			#if (reportDTCExtendedDataRecordByDTCNumber == STD_ON)
		    DTC_ExtendedDataClear();
			#endif
		} 
		else 
		{
	      /*do nothing*/
		}
		
		if (groupofDTC == 0x000000U)        /*Emissions-related DTC*/
		{
		    /*clear Emissions-related DTC*/
		} 
		else
		{
		    /*do nothing*/
		}
	}
  
}



/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name : DTC_TestCheck
 *
 * Description   : DTC Test Check whether failed or passed
 *
 * Inputs        : None
 *
 * Outputs       : None
 *
 * Limitations   : None
 *
 ************************************************************************************************
   END_FUNCTION_HDR */
static uint8 DTC_TestCheck(uint8 aIndex, uint8 testResult)
{
	static uint8 DTC_FailedFlag = DTC_TEST_NOTCOMPLETE;

	/*this time test failed, for bit0*/
	if (testResult == DTC_TEST_FAILED) 
	{
		
		/*if failed, the counter must start from positive number*/
		if (DTC_TestFailTimes[aIndex] <= DTC_FAILED_COUNTER_CLEAR) 
		{
			DTC_TestFailTimes[aIndex] = DTC_FAILED_COUNTER_START;
		} 
		else 
		{
			DTC_TestFailTimes[aIndex] ++;
		}

		if (DTC_TestFailTimes[aIndex] >= DTC_TestFailTimes_Config[aIndex])
		{
			DTC_TestFailTimes[aIndex] = DTC_FAILED_COUNTER_CLEAR;
			DTC_This_Cycle_FailedFlag[aIndex] = DTC_TRUE;

			/*set bit 0 */
			#if (DTCStatusAvailabilityMask & (1 << 0)) != 0

			DTCStatus[aIndex] |= ((uint8)1U << 0);

			#endif

			/*set  bit 1 */
			#if (DTCStatusAvailabilityMask & (1 << 1)) != 0

			DTCStatus[aIndex] |= ((uint8)1U << 1);

			#endif

			/*set  bit 2 */
			#if (DTCStatusAvailabilityMask & (1 << 2)) != 0

			DTCStatus[aIndex] |= ((uint8)1U << 2);

			#endif

			if (DTC_14ServiceClearFlag[aIndex] == DTC_TRUE) 
			{
				/*clear bit 4 */
				#if (DTCStatusAvailabilityMask & (1 << 4)) != 0

				DTCStatus[aIndex] &= ~((uint8)1U << 4);

				#endif

				/*set bit 5 */
				#if (DTCStatusAvailabilityMask & (1 << 5)) != 0

				DTCStatus[aIndex] |= ((uint8)1U << 5);

				#endif

				DTC_14ServiceClearFlag[aIndex] = DTC_FALSE;
			} 
			else 
			{
				/*do nothing*/
			}

			/* clear  bit 6 */
			#if (DTCStatusAvailabilityMask & (1 << 6)) != 0

			DTCStatus[aIndex] &= ~((uint8)1U << 6);

			#endif

			DTC_FailedFlag = DTC_TEST_FAILED;
	    } 
	    else 
	    {
		    /*do nothing*/
	    }
	}

	/*test passed*/
	else 
	{
		if (DTC_TestFailTimes[aIndex] >= DTC_FAILED_COUNTER_START) 
		{
			DTC_TestFailTimes[aIndex] = DTC_FAILED_COUNTER_CLEAR;
		} 
		else 
		{
			DTC_TestFailTimes[aIndex] --;
		}

		if (DTC_TestFailTimes[aIndex] <= -DTC_TestFailTimes_Config[aIndex]) 
		{
			DTC_TestFailTimes[aIndex] = DTC_FAILED_COUNTER_CLEAR;

			/* clear bit 0 */
			#if (DTCStatusAvailabilityMask & (1 << 0)) != 0

			DTCStatus[aIndex] &= ~((uint8)1U << 0);

			#endif

			if (DTC_14ServiceClearFlag[aIndex] == DTC_TRUE) 
			{

				/* clear bit 4 */
				#if (DTCStatusAvailabilityMask & (1 << 4)) != 0

				DTCStatus[aIndex] &= ~((uint8)1U << 4);

				#endif

				DTC_14ServiceClearFlag[aIndex] = DTC_FALSE;

			} 
			else 
			{
				/*do nothing*/
			}

            /* clear bit 6 */
			#if (DTCStatusAvailabilityMask & (1 << 6)) != 0

			DTCStatus[aIndex] &= ~((uint8)1U << 6);

			#endif

			DTC_FailedFlag = DTC_TEST_PASS;
		} 
		else 
		{
			/*do nothing*/
		}
	}

	return DTC_FailedFlag;
}

/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name : DTC_ConfirmCheck
 *
 * Description   : Confirm DTC
 *
 * Inputs        : None
 *
 * Outputs       : None
 *
 * Limitations   : None
 *
 ************************************************************************************************
   END_FUNCTION_HDR */
static void DTC_ConfirmCheck(uint8 aIndex, uint8 testResult)
{
	/*this time test failed, for bit0*/
	if (testResult == DTC_TEST_FAILED) 
	{
		if (DTC_FailTimes[aIndex] == DTC_CLEAR_COUNTER_CLEAR) 
			{
				DTC_FailTimes[aIndex] = DTC_CLEAR_COUNTER_START;
			} 
			else 
			{
				DTC_FailTimes[aIndex]++;
			}

			if (DTC_FailTimes[aIndex] >= DTC_ConfirmTimes_Config[aIndex]) 
			{
				DTC_FailTimes[aIndex] = DTC_CLEAR_COUNTER_CLEAR;
				
				//DTC_AgingCnt[aIndex] = DTC_CLEAR_COUNTER_CLEAR;

				/* 1~2 MO cycles */
				if(DTC_MOCycleCounter[aIndex] >= DTC_MOCYCLE_VAILD_TIME)
				{
						/* set bit 3 */
						#if (DTCStatusAvailabilityMask & (1 << 3)) != 0 /* ConfirmedDTC */
							
						DTCStatus[aIndex] |= ((uint8)1U << 3);	

						#endif

						/* set bit 7 */
						#if (DTCStatusAvailabilityMask & (1 << 7)) != 0  /* warningIndicatorRequested */

						DTCStatus[aIndex] |= ((uint8)1U << 7);

						#endif
						
						DTC_MOCycleCounter[aIndex] = DTC_CLEAR_COUNTER_CLEAR;
				}
				else
				{
					  /* waiting 2 MO cycle confirm */
				}
			}
			else 
			{
				/*do nothing*/
			}
			
	} 
	else if (testResult == DTC_TEST_PASS) 
	{
		
		  DTC_FailTimes[aIndex] = DTC_CLEAR_COUNTER_CLEAR;

	} 
	else 
	{
		/*do nothing*/
	}
  	
}

/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name : DTC_Update
 *
 * Description   : DTC_Update
 *
 * Inputs        : aDTCNumber:
 *                 testResult:
 *
 * Outputs       : None
 *
 * Limitations   : gDTCSwitch
 *
 ************************************************************************************************
END_FUNCTION_HDR */
static void DTC_Update(uint32 aDTCNumber, uint8 testResult)
{
	uint8 i = 0;
	uint8 NodeIndex = 0;
	uint8 DTC_Failed = DTC_FALSE;
	
	for (i = 0;i < DTC_COLLECT_NUM; i++) 
	{
		if (SupportedDTC[i] == aDTCNumber) 
		{
			DTC_Failed = DTC_TestCheck(i,testResult);
			DTC_ConfirmCheck(i,DTC_Failed);
		} 
		else 
		{
			/*do nothing*/
		}

	}

}

/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name : DTC_MoCycle_Clear
 *
 * Description   : DTC_MoCycle_Clear.
 *
 * Inputs        : None
 *
 * Outputs       : None
 *
 * Limitations   : 1. Be called 1 MO cycle 
 *
 ************************************************************************************************
END_FUNCTION_HDR */


 void DTC_MoCycle_Clear(void)
{
  	uint8 i = 0;

  	for (i = 0;i < DTC_COLLECT_NUM;i++) 
  	{
  		    #if 1    /*delete by ziliang*/
    		DTCStatus[i] &= ~((uint8)1U << 0); /* clear testFailed */
    		DTCStatus[i] &= ~((uint8)1U << 1); /* clear testFailedThisMonitoringCycle */
    		#endif
    	
    		DTC_Last_Cycle_FailedFlag[i] = DTC_This_Cycle_FailedFlag[i];
    		DTC_This_Cycle_FailedFlag[i] = DTC_FALSE;
    		
    		
    		if ((DTC_Last_Cycle_FailedFlag[i] == DTC_FALSE)) 
    		{
      			DTCStatus[i] &= ~((uint8)1U << 2);/*clear pendingDTC */
      			DTC_MOCycleCounter[i] = DTC_CLEAR_COUNTER_START;
    		}
    		else 
    		{
    		    /*do nothing*/
    		}
    		
    		#if (DTCStatusAvailabilityMask & (1 << 3)) != 0  /* confirmedDTC */
    		{
      			#if 1    /*modifed by ziliang*/
    		    if (DTC_AgingCnt[i] == DTC_CLEAR_COUNTER_CLEAR)
    			{
    			    /*do nothing*/
    			}
    			else
    			{
    			    if(DTC_AgingCnt[i] < 0xFF)
    			    {
    			        DTC_AgingCnt[i]++;
    			    }
    			    else
    			    {
    			        /*do nothing*/
    			    }
    			}

      			if ((DTCStatus[i] & 0x08) != 0) 
      			{
					if (DTC_AgingCnt[i] > DTC_AgingCnt_Config[i])  /* 40 MO cycles */
					{
						DTCStatus[i] &= ~((uint8)1U << 3); /* clear confirmedDTC */
						DTCStatus[i] &= ~((uint8)1U << 7); /* clear warningIndicatorRequested */
						DTC_MOCycleCounter[i] = DTC_CLEAR_COUNTER_CLEAR;
						DTC_AgingCnt[i] = DTC_CLEAR_COUNTER_CLEAR ;
					} 
					else 
					{
						/*do nothing*/
					}
      			} 
      			else 
      			{
      			    /*do nothing*/
      			}
      			#endif
    		}

    		#endif

    		/* set the bit6 */
    		#if (DTCStatusAvailabilityMask & (1 << 6)) != 0 /* testNotCompletedThisMonitoringCycle */

    		DTCStatus[i] |= ((uint8)1U << 6);

    		#endif

    		DTC_TestFailTimes[i] = DTC_FAILED_COUNTER_CLEAR;
    		DTC_FailTimes[i] = DTC_CLEAR_COUNTER_CLEAR;
    		
  	}

}

 /*********************************************************************************************************
 * Function Name : DTC_Result_Collect
 *
 * Description   : DTC_Result_Collect.
 *
 * Inputs        : None
 *
 * Outputs       : None
 *
 * Limitations   : status valid cycle need confirm
 *
 *********************************************************************************************************
 END_FUNCTION_HDR */
  void DTC_Result_Collect(void)
 {

 	uint8 i = 0;
 	uint8 DTC_Failed = DTC_FALSE;

 	for (i = 0;i < DTC_COLLECT_NUM; i++) 
 	{
 		if(gLocDtcRecCondFlag[i] == CAN_ACTIVE)
 		{
 			DTC_Failed = DTC_TestCheck(i,DTC_TEST_FAILED);
 		}
 		else
 		{
 			DTC_Failed = DTC_TestCheck(i,DTC_TEST_PASS);
 		}

 		DTC_ConfirmCheck(i,DTC_Failed);
 	}
   	
 }


  /* BEGIN_FUNCTION_HDR
  *********************************************************************************************************
  * Function Name : DTC_Collect_MainFun
  *
  * Description   : DTC_Collect_MainFun.
  *
  * Inputs        : None
  *
  * Outputs       : None
  *
  * Limitations   : 10ms cycle call
  *
  *********************************************************************************************************
  END_FUNCTION_HDR */


void DTC_Collect_MainFun(void)
{
	
	/* Start DTC */
	DTCMoCycle_Proc();
	/* Update DTC */
	if((CAN_ACTIVE == gDiagActiveFlag) && (gDTCRecordDiagControl == CAN_ACTIVE))
	{
	  /* Collect DTC */
	  DTC_Result_Collect();
	}
	else
	{
	  /* do nothing */
	}
	DTC_AgingCntActive();
	/* snapshot record*/
	#if (reportDTCSnapshotRecordByDTCNumber == STD_ON)
	DTC_SnapshotRecord();
	#endif      
	#if (reportDTCExtendedDataRecordByDTCNumber == STD_ON)
	DTC_ExtendedDataRecord();
	#endif
	/* DTC occurrence counter record */	
	DTC_OccurCnt_Record();
	/* TaskUpdate DTC */
	DTC_TaskUpdate();

}
#endif

