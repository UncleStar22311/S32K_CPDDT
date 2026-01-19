/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @:  App_Dtc.c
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
#ifndef APP_DTC_C
#define APP_DTC_C
#endif



#include "Dcm.h"
#if (USE_AUTOSARDEM_MODULE == STD_OFF)
#include "App_Dtc.h"
#include "DTC_Collect.h"

extern uint16 RunningCnt;


uint8  gLocDtcRecCondFlag[DTC_COLLECT_NUM];
uint8  gMoCycleValidFlag = CAN_INACTIVE;
uint8  gDiagActiveFlag ;

uint8  DTC_OccurCnt[DTC_COLLECT_NUM];
uint8  DTC_AgingCnt[DTC_COLLECT_NUM];
uint8  DTC_MOCycleCounter[DTC_COLLECT_NUM];

#if (reportDTCSnapshotRecordByDTCNumber == STD_ON)
uint8 SnapShot[DTC_COLLECT_NUM][SNAPSHOT_RECORD_NUM][SNAPSHOT_DATA_MAXSIZE];
#endif

#if (reportDTCExtendedDataRecordByDTCNumber == STD_ON)
uint8 ExtendedData[DTC_COLLECT_NUM][EXTENDED_DATA_RECORD_NUM][EXTENDED_DATA_MAXSIZE];
#endif
 uint8  LastDTCStatus[DTC_COLLECT_NUM];

static uint8 GetMOCycle(void);

#if (reportDTCSnapshotRecordByDTCNumber == STD_ON)

DTCRecordInfoCfgType DTC_SnapShot_Config[SNAPSHOT_RECORD_NUM] =
{
	/**SnapshotDID ,SnapshotDIDsize,Snapshotinfosize********/
	{0xF010,2,2},
	{0xF011,2,4},
	{0xF012,2,1},
	{0xF013,2,8},
	{0xF014,2,2},
	{0xF015,2,2},
	{0xF017,2,4},

};
#endif

#if (reportDTCExtendedDataRecordByDTCNumber == STD_ON)

DTCRecordInfoCfgType DTC_ExtendedData_Config[EXTENDED_DATA_RECORD_NUM] =
{
	/**ExtendedDataDID ,ExtendedDataDIDsize,ExtendedDatainfosize********/
	{0x01,1,1},
	{0x02,1,1},
};

#endif

const uint16 DTC_ConfirmTimes_Config[DTC_COLLECT_NUM] =
{
    DTC_CONFIRMTIMES_CFG
};


const sint8 DTC_TestFailTimes_Config[DTC_COLLECT_NUM] =
{
    DTC_TEST_FAILTIMES_CFG
};

const uint8 DTC_AgingCnt_Config[DTC_COLLECT_NUM] =
{
	DTC_CLEAR_CYCLE_CFG
};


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
void App_DTC_Init(void)
{
	uint8 i = 0;
	  	
    gMoCycleValidFlag = CAN_ACTIVE ;
    gDiagActiveFlag = CAN_ACTIVE;

  	for(i=0;i<DTC_COLLECT_NUM;i++)
  	{

  		/*DTCStatus Synchronous */
  		DTCStatus[i] = LastDTCStatus[i];

  	}
  	
  	
}


/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : DTCMoCycle_Proc
*
* Description   : DTCMoCycle_Proc.
*
* Inputs        : None
*
* Outputs       : None
*
* Limitations   : None
*
*********************************************************************************************************
END_FUNCTION_HDR */
void DTCMoCycle_Proc(void) 
{
    uint8 i = 0;

    if(CAN_ACTIVE == GetMOCycle())
    {
        for(i=0;i<DTC_COLLECT_NUM;i++)
        {
        	DTC_MOCycleCounter[i]++;
            /*modifed by zhongliang for Client_logic*/

        }

        DTC_MoCycle_Clear();

    }
    else
    {
    /*do nothing*/	
    }
}

/* BEGIN_FUNCTION_HDR
*********************************************************************************************************
* Function Name : GetMOCycle
*
* Description   : GetMOCycle.
*
* Inputs        : None
*
* Outputs       : None
*
* Limitations   : None
*
*********************************************************************************************************
END_FUNCTION_HDR */
uint8 GetMOCycle(void)
{

    static uint8 lastgMoCycleValidFlag = CAN_INACTIVE;

 	uint8 MOCycleTemp = CAN_INACTIVE;

 	if((gMoCycleValidFlag == CAN_ACTIVE) && (lastgMoCycleValidFlag == CAN_INACTIVE))
 	{
 		MOCycleTemp = CAN_ACTIVE;
 	}
 	else
 	{
 		MOCycleTemp = CAN_INACTIVE;/*do nothing*/
 	}

 	lastgMoCycleValidFlag = gMoCycleValidFlag;

 	return MOCycleTemp;


}
  	
 /* BEGIN_FUNCTION_HDR
  ************************************************************************************************
  * Function Name : DTC_UpdataToEE
  *
  * Description   : DTC_UpdataToEE.
  *
  * Inputs        : None
  *
  * Outputs       : None
  *
  * Limitations   : None
  *
  ************************************************************************************************
 END_FUNCTION_HDR */
 
 void DTC_TaskUpdate(void)
 {

   	uint8 i = 0;
   	
   	/*Task update DTC*/
   	for(i = 0; i < DTC_COLLECT_NUM; i++)
   	{
   		  if(DTCStatus[i] != LastDTCStatus[i])
   		  {
   		      LastDTCStatus[i] = DTCStatus[i];
   		  } 
   		  else
   		  {
   		      /*do nothing*/
   		  }
   	}
   	

 }
 

/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name :  DTC_AgingCntActive
 *
 * Description   : DTC_Save.
 *
 * Inputs        : None
 *
 * Outputs       : None
 *
 * Limitations   : None
 *
 ************************************************************************************************
END_FUNCTION_HDR */ 

void  DTC_AgingCntActive(void)
{
    uint8 i ;
  
    for(i = 0; i < DTC_COLLECT_NUM; i++)
    {
        if((((DTCStatus[i] & 0x01) == 0) && ((LastDTCStatus[i] & 0x08) != 0))&&( DTC_AgingCnt[i] == DTC_CLEAR_COUNTER_CLEAR))
        {
            DTC_AgingCnt[i] = DTC_FAILED_COUNTER_START;   
        }
        else
        {
        	
        }
          
        if((DTCStatus[i] & 0x01) != 0)
        {         	
            DTC_AgingCnt[i] = DTC_CLEAR_COUNTER_CLEAR;
        }
        else
        {
        	
        }
     
    }

}


#if (reportDTCSnapshotRecordByDTCNumber == STD_ON)
/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name : DTC_SnapshotRecord
 *
 * Description   : DTC_Save.
 *
 * Inputs        : None
 *
 * Outputs       : None
 *
 * Limitations   : None
 *
 ************************************************************************************************
END_FUNCTION_HDR */


void  DTC_SnapshotRecord(void)
{
	uint8 i ;
	uint8 j ;
	
	for(i = 0; i < DTC_COLLECT_NUM; i++)
	{
		if(((DTCStatus[i] & 0x08) != 0)&&((LastDTCStatus[i] & 0x08) == 0x00))
		{

			/***Add SnapShot dData record ***/
			SnapShot[i][0][0] =( uint8)(RunningCnt>>8);
			SnapShot[i][0][1] =( uint8)RunningCnt ;
			
			SnapShot[i][1][0] =( uint8)(RunningCnt>>24);
			SnapShot[i][1][1] =( uint8)(RunningCnt>>16);
			SnapShot[i][1][2] =( uint8)(RunningCnt>>8);
			SnapShot[i][1][3] =( uint8)RunningCnt;

			SnapShot[i][2][0] =( uint8)RunningCnt;

			SnapShot[i][3][0] =( uint8)(RunningCnt>>56);
			SnapShot[i][3][1] =( uint8)(RunningCnt>>48);
			SnapShot[i][3][2] =( uint8)(RunningCnt>>40);
			SnapShot[i][3][3] =( uint8)(RunningCnt>>32);
			SnapShot[i][3][4] =( uint8)(RunningCnt>>24);
			SnapShot[i][3][5] =( uint8)(RunningCnt>>16);
			SnapShot[i][3][6] =( uint8)(RunningCnt>>8);
			SnapShot[i][3][7] =( uint8)RunningCnt;

			SnapShot[i][4][0] =( uint8)(RunningCnt>>8);
			SnapShot[i][4][1] =( uint8)RunningCnt;

			SnapShot[i][5][0] =( uint8)(RunningCnt>>8);
			SnapShot[i][5][1] =( uint8)RunningCnt;

			SnapShot[i][6][0] =( uint8)(RunningCnt>>24);
			SnapShot[i][6][1] =( uint8)(RunningCnt>>16);
			SnapShot[i][6][2] =( uint8)(RunningCnt>>8);
			SnapShot[i][6][3] =( uint8)RunningCnt;

		} 
		else
		{
			/*do nothing*/
		}
	}
}



/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name : DTC_SnapshotClear
 *
 * Description   : DTC_SnapshotClear.
 *
 * Inputs        : None
 *
 * Outputs       : None
 *
 * Limitations   : None
 *
 ************************************************************************************************
END_FUNCTION_HDR */

/* snapshot record*/
void  DTC_SnapshotClear(void)
{
	uint8 i;
	uint8 j;
	uint8 K;
    
	for(i = 0; i < DTC_COLLECT_NUM; i++)
	{
		for(j = 0; j < SNAPSHOT_RECORD_NUM; j++)
		{	
			for(K = 0; K < SNAPSHOT_DATA_MAXSIZE; K++)
			{	
				SnapShot[i][j][K] = 0 ;//DTC_CLEAR_COUNTER_CLEAR;
	
			}
	
		}
	
	}
}
#endif

#if (reportDTCExtendedDataRecordByDTCNumber == STD_ON)
/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name : DTC_ExtendedDataRecord
 *
 * Description   : DTC_Save.
 *
 * Inputs        : None
 *
 * Outputs       : None
 *
 * Limitations   : None
 *
 ************************************************************************************************
END_FUNCTION_HDR */

/* snapshot record*/
void  DTC_ExtendedDataRecord(void)
{
	uint8 i ;
	uint8 j ;
	
	for(i = 0; i < DTC_COLLECT_NUM; i++)
	{
		if(((DTCStatus[i] & 0x08) != 0)&&((LastDTCStatus[i] & 0x08) == 0x00))
		{

            /***Add ExtendedData record ***/
			ExtendedData[i][0][0] = DTC_AgingCnt[i];
			ExtendedData[i][1][0] = DTC_OccurCnt[i];
		} 
		else
		{
			/*do nothing*/
		}
	}
}

/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name : DTC_ExtendedDataRecord
 *
 * Description   : DTC_Save.
 *
 * Inputs        : None
 *
 * Outputs       : None
 *
 * Limitations   : None
 *
 ************************************************************************************************
END_FUNCTION_HDR */

/* snapshot record*/
void  DTC_ExtendedDataClear(void)
{
	uint8 i ;
	uint8 j ;
	uint8 K;
	
	for(i = 0; i < DTC_COLLECT_NUM; i++)
	{
		for(j = 0;j<EXTENDED_DATA_RECORD_NUM;j++)
		{
			for(K = 0;K<EXTENDED_DATA_MAXSIZE;K++)
			{
				ExtendedData[i][j][K] = 0 ;//DTC_CLEAR_COUNTER_CLEAR;				
			
			}			
		}		
	}
}
#endif
/* BEGIN_FUNCTION_HDR
 ************************************************************************************************
 * Function Name : DTC_OccurCnt_Record
 *
 * Description   : DTC_Save.
 *
 * Inputs        : None
 *
 * Outputs       : None
 *
 * Limitations   : None
 *
 ************************************************************************************************
END_FUNCTION_HDR */

/* DTC occurrence counter record */
void  DTC_OccurCnt_Record(void)
{
	uint8 i ;
	for(i = 0; i < DTC_COLLECT_NUM; i++)
	{
		if(((DTCStatus[i] & 0x01) == 0x01) && ((LastDTCStatus[i] & 0x01) != 0x01))
		{
			if(DTC_OccurCnt[i] < 253)
			{
			  DTC_OccurCnt[i]++;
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
	}
}
#endif
