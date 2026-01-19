
/*******************************************************************************
*   Includes 
*******************************************************************************/
#include "LinIf.h"
/* add uplayyer header file if needed */

/*******************************************************************************
*   Config Parameters   
*******************************************************************************/

/* total schedule and frame number */

/* the first schedule table is always null table */
#define LINIF_SCH_NUM                               (2)
#define LINIF_FRAME_NUM                             (16)

#if(LINIF_SCH_NUM == 0)
#error " LINIF_SCH_NUM can not be 0 "
#endif

#if(LINIF_FRAME_NUM == 0)
#error " LINIF_FRAME_NUM can not be 0 "
#endif

/* varaibles used in LinIf.c */
#define LINIF_START_SEC_VAR_UNSPECIFIED
#include "MemMap.h"

VAR(uint8, LIN_PRIVATE_DATA)  LinIf_EntryIndex[LINIF_SCH_NUM];
 
#if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
VAR(uint8, LIN_PRIVATE_DATA)  LinIf_SporadicFrameFlag[LINIF_FRAME_NUM];
#endif

#define LINIF_STOP_SEC_VAR_UNSPECIFIED
#include "MemMap.h"



#define LINIF_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

CONST(uint8, LINIF_CONFIG_CONST) LinIf_Sch_Num = LINIF_SCH_NUM;
CONST(uint8, LINIF_CONFIG_CONST) LinIf_Frame_Num = LINIF_FRAME_NUM;

/*******************************************************************************
*   LinIf channel config area   
*******************************************************************************/
CONST(uint8, LINIF_CONFIG_CONST) LinIf_StartupState[LINIF_CHANNEL_NUM] = 
{
    #if(LIN_USED_CHANNEL_NUM >= 1)
    LINIF_SLEEP,
    #endif
    #if(LIN_USED_CHANNEL_NUM >= 2)
    LINIF_SLEEP,
    #endif    
};

/*******************************************************************************
*   Frame Config    
*******************************************************************************/

#if(STD_ON == LINIF_SPORADIC_FRAME_SUPPORTED)
/* SPORADIC SubstitutionFrames config */
CONST(PduIdType, LINIF_CONFIG_CONST) LinIf_Sporadic_Group0[1] =
{
    1
};

P2CONST(PduIdType, LINIF_CONFIG_CONST, LINIF_CONFIG_CONST) LinIf_SubstitutionFrames[LINIF_FRAME_NUM] =
{
    LINIF_NULL,    
    LINIF_NULL,    
    LINIF_NULL,    
    LINIF_NULL,     
} ;

CONST(uint8, LINIF_CONFIG_CONST) LinIf_SubstitutionFramesNum[LINIF_FRAME_NUM] =
{
    0,
    0,
    0,
    0,
};

#endif 


#if(STD_ON == LINIF_FIXED_SDU_SUPPORTED)

P2CONST(LinIf_FixedFrameSduType, LINIF_CONFIG_CONST, LINIF_CONFIG_CONST)  LinIf_FixedFrameSdu[LINIF_FRAME_NUM] =
{
    LINIF_NULL,        
    LINIF_NULL,        
    LINIF_NULL,        
    LINIF_NULL,               
}  ;

#endif 


CONST(LinIf_FrameType, LINIF_CONFIG_CONST) LinIf_FrameTypeConfig[LINIF_FRAME_NUM] =
{
    UNCONDITIONAL,          
    UNCONDITIONAL,         
    UNCONDITIONAL,    
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
    UNCONDITIONAL,
};

CONST(LinIf_PduDirectionType, LINIF_CONFIG_CONST) LinIf_PduDirection[LINIF_FRAME_NUM] =
{
    TX_PDU, 
    RX_PDU,
	RX_PDU,
    RX_PDU,
	RX_PDU,
	TX_PDU,
	RX_PDU,
    RX_PDU,
	RX_PDU,
    RX_PDU,
	RX_PDU,
    RX_PDU,
	RX_PDU,
    RX_PDU,
	RX_PDU,
    RX_PDU,

}  ;

CONST(Lin_PduType, LINIF_CONFIG_CONST) LinIf_Pdu[LINIF_FRAME_NUM] =
{
/*#if(LINIF_COM_SUPPORTED == STD_ON) LINIF_NULL should be cfg*/
	/* frame 0 */
	{
		0xA3,
		LINIF_ENHANCED,             
		LIN_MASTER_RESPONSE,   
		4,
		Lin_BCM1_Buffer._c, /*LINIF_NULL */
	},
	/* frame 1 */
	{
		0x92,
		LINIF_ENHANCED,             
		LIN_SLAVE_RESPONSE,   
		5,
		Lin_RLS1_Buffer._c, /*LINIF_NULL */
	},
	/* frame 2 */ 
	{
		0xD3,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		6,
		Lin_RLS2_Buffer._c, /*LINIF_NULL */
	},
	/* frame 3 */
	{
		0x14,
		LINIF_ENHANCED,             
		LIN_SLAVE_RESPONSE,
		3,
		Lin_LCS1_Buffer._c, /*LINIF_NULL */
	},
	/* frame 4 */
	{
		0x55,
		LINIF_ENHANCED,             
		LIN_SLAVE_RESPONSE,   
		2,
		Lin_RCS2_Buffer._c, /*LINIF_NULL */
	},
	/* frame 5 */
	{
		0x11,
		LINIF_ENHANCED,
		LIN_MASTER_RESPONSE,
		6,
		Lin_SG_BatConfig_Buffer._c, /*LINIF_NULL */
	},
	/* frame 6 */
	{
		0x61,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		8,
		Lin_IBS_DataAcq_Buffer._c, /*LINIF_NULL */
	},
	/* frame 7*/
	{
		0xE2,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		6,
		Lin_IBS_SOC_Buffer._c, /*LINIF_NULL */
	},
	/* frame 8*/
	{
		0xE9,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		8,
		Lin_IBS_SOF_Buffer._c, /*LINIF_NULL */
	},
	/* frame 9*/
	{
		0x64,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		6,
		Lin_IBS_SOH_Buffer._c, /*LINIF_NULL */
	},
	/* frame 10*/
	{
		0x25,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		8,
		Lin_IBS_BatRes_Buffer._c, /*LINIF_NULL */
	},
	/* frame 11 */
	{
		0x14,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		3,
		Lin_LCS1_Buffer._c, /*LINIF_NULL */
	},
	/* frame 12 */
	{
		0x55,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		2,
		Lin_RCS2_Buffer._c, /*LINIF_NULL */
	},
	/* frame 13 */
	{
		0xA6,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		8,
		Lin_IBS_DriCyc_Buffer._c, /*LINIF_NULL */
	},
	/* frame 14 */
	{
		0xE7,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		7,
		Lin_IBS_BatHistory_Buffer._c, /*LINIF_NULL */
	},
	/* frame 15 */
	{
		0xA8,
		LINIF_ENHANCED,
		LIN_SLAVE_RESPONSE,
		8,
		Lin_IBS_Status_Buffer._c, /*LINIF_NULL */
	},

    
} ;

CONST(uint8, LINIF_CONFIG_CONST) LinIf_MaxFrameTime[LINIF_FRAME_NUM] =
{
    1,            
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1
};

/*******************************************************************************
*   Schedule Table Config    
*******************************************************************************/
CONST(LinIf_EntryType, LINIF_CONFIG_CONST)   LinIf_Entry_0[16] =
{
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        0,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        1,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        2,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        3,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        4,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        5,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        6,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        7,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        8,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        9,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        10,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        11,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        12,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        13,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        14,                    /* frame id */
    },
    {
        1,                    /* delay to next slot */
        0,                    /* CollisionResolvingRef */
        15,                    /* frame id */
    },

};



CONST(LinIf_ResumePositionType, LINIF_CONFIG_CONST) LinIf_ResumePosition[LINIF_SCH_NUM] =
{
    START_FROM_BEGINNING,    	/* Null TABLE */
    CONTINUE_AT_IT_POINT,
};

CONST(LinIf_RunModeType, LINIF_CONFIG_CONST) LinIf_RunMode[LINIF_SCH_NUM] =
{
    RUN_CONTINUOUS,          	/* Null TABLE */
    RUN_CONTINUOUS,
};

P2CONST(LinIf_EntryType, LINIF_CONFIG_CONST, LINIF_CONFIG_CONST) LinIf_Entry[LINIF_SCH_NUM] =
{
    LINIF_NULL,                 /* Null TABLE */
    LinIf_Entry_0,
};

CONST(uint8, LINIF_CONFIG_CONST) Linif_TableEntryNum[LINIF_SCH_NUM] =
{                          
    0,                          /* Null TABLE */
    16,
};

/*******************************************************************************
*   Callback function 
*******************************************************************************/

#if(LinIfGotoSleepConfirmationUL != LINIF_NO_CALLBACK)
    CONST(LinIf_GotoSleepConfirmationType, LINIF_CONFIG_CONST) 
                   LinIfGotoSleepConfirmation = LinIfGotoSleepConfirmationName;
#endif

#if(LinIfScheduleRequestConfirmationUL != LINIF_NO_CALLBACK)
    CONST(LinIf_ScheduleRequestConfirmationType, LINIF_CONFIG_CONST) 
       LinIfScheduleRequestConfirmation = LinIfScheduleRequestConfirmationName; 
#endif

#if(LinIfWakeUpConfirmationUL != LINIF_NO_CALLBACK)
    CONST(LinIf_WakeUpConfirmationType, LINIF_CONFIG_CONST) 
                         LinIfWakeUpConfirmation = LinIfWakeUpConfirmationName;
#endif

#if(LinIfTriggerTransmitUL != LINIF_NO_CALLBACK)
    CONST(LinIf_TriggerTransmitType, LINIF_CONFIG_CONST) 
                               LinIfTriggerTransmit = LinIfTriggerTransmitName;  
#endif

#if(LinIfUserTxUL != LINIF_NO_CALLBACK)
    CONST(LinIf_TxConfirmationType, LINIF_CONFIG_CONST) 
                                       LinIfTxConfirmationUL = LinIfUserTxName;
#endif

#if(LinIfUserRxIndicationUL != LINIF_NO_CALLBACK)
    CONST(LinIf_RxIndicationType, LINIF_CONFIG_CONST) 
                               LinIfRxIndicationUL = LinIfUserRxIndicationName;
#endif

#if(LinIfErrorIndicationUL != LINIF_NO_CALLBACK)
    CONST(LinIf_ErrorIndicationType, LINIF_CONFIG_CONST)  
                       LinIf_ErrorIndicatioCallback = LinIfErrorIndicationName;
#endif

#define LINIF_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"
