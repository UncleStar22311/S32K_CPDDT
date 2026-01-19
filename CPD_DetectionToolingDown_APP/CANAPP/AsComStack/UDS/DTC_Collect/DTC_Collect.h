/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: DTC_Collect.h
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
*   1.0         2012/04/03   zhongliang.yang   N/A            Original 
*   1.1         xxxx/xx/xx      xxxxx         N/A            xxxxxxxx 
*     
************************************************************************************************
* END_FILE_HDR*/

#ifndef DTC_COLLECT_H
#define DTC_COLLECT_H 

#ifdef  DTC_COLLECT_C
#define DTC_COLLECT_EXT
#define DTC_COLLECT_CON
#else
#define DTC_COLLECT_EXT extern
#define DTC_COLLECT_CON const
#endif


#include "App_Dtc.h"


#define DTC_FAILED_COUNTER_CLEAR                  0U
#define DTC_FAILED_COUNTER_START                  1U
#define DTC_CLEAR_COUNTER_CLEAR                   0U
#define DTC_CLEAR_COUNTER_START                   1U

#define DTC_TRUE                                  (uint8)1U
#define DTC_FALSE                                 (uint8)0U
#define DTC_TEST_NOTCOMPLETE                      (uint8)2U
#define DTC_TEST_FAILED                           (uint8)1U
#define DTC_TEST_PASS                             (uint8)0U



/* status of DTC bit Description */
typedef union
{
	uint8  byte;
	
	struct
	{
	    
	    uint8  DTC_warningIndicatorRequested               :1; /* bit 7 */
	    uint8  DTC_testNotCompletedThisMonitoringCycle     :1; /* bit 6 */
	    uint8  DTC_testFailedSinceLastClear                :1; /* bit 5 */
	    uint8  DTC_testNotCompletedSinceLastClear          :1; /* bit 4 */
	    uint8  DTC_confirmedDTC                            :1; /* bit 3 */
	    uint8  DTC_pendingDTC                              :1; /* bit 2 */
	    uint8  DTC_testFailedThisMonitoringCycle           :1; /* bit 1 */
	    uint8  DTC_testFailed                              :1; /* bit 0 */ 
	         
	}StatusOfDTC_Byte; 
	
}StatusOfDTC;

extern uint8 DTCStatus[NUM_OF_DTC];
/* Output */
extern void  DTC_Collect_Init(void);
extern void  DTC_Status_14Service_Hook(uint32 groupofDTC);
extern void  DTC_MoCycle_Clear(void);
extern void  DTC_Collect_MainFun(void);
#endif
