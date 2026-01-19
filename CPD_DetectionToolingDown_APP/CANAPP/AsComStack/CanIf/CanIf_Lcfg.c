/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       : CanIf_Lcfg.c
***********************************************************************************************
*   Project/Product : CANIF for Autosar 4.0
*   Title           : CAN Interface Config source File
*   Author          : zhongliang.Yang
************************************************************************************************
*   Description     : Implementation of CAN Interface provided Config 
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
*   1.0         2018/05/29    zhongliang.yang      N/A         Original
*   1.1         xxxx/xx/xx    xxxxx              N/A         xxxxxxxx 
*
************************************************************************************************
* END_FILE_HDR*/


/************************************************** Include  *********************************************/  
#include "CanIf.h"
#if(STD_ON == USE_COM_MODULE) 
#include "Com_Cbk.h"
#else
#include "CANApp.h"
#endif
#if(USE_CCP_MODULE == STD_ON)
#include "Ccp.h"
#endif
#if(USE_OSEKNM_MODULE == STD_ON)
#include "OsekNm.h"
#endif
#if(USE_AUTOSARNM_MODULE == STD_ON)
#include "CanNm.h"
#endif
#if(USE_UDS_MODULE == STD_ON)
#include "CanTp_Cbk.h"
#endif
#if(USE_INDBUSOFF_MODULE == STD_ON )
#include "BusoffProc.h"
#endif

#include "J1939Tp_Cbk.h"
#include "J1939Rm_Cbk.h"

/**********************************************************************************************************************
*   Macro ,used only in CanIf_Lcfg.c
*********************************************************************************************************************/
#define CANIF_CFG_TOTAL_TXPDUID        1


#define CANIF_CFG_TOTAL_RXPDUID        4

#if (STD_ON == CANIF_RX_PDU_RANGE_CANID)
        #define CANIF_CFG_RANGE_CANID_RXPDUID        1
#endif

#define CANIF_CFG_TOTAL_HRH            1

/**********************************************************************************************************************
*  NO need to be configed
*********************************************************************************************************************/

#define CANIF_START_SEC_VAR_UNSPECIFIED
#include "MemMap.h"

#if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)

 boolean CanIfTxBufferPDUFillflag[CANIF_CFG_TOTAL_TXPDUID];               
 uint8 CanIfTxBufferSdu[CANIF_CFG_TOTAL_TXPDUID][CAN_DATA_DLC];                   
 Can_PduType CanIfTxBufferPdu[CANIF_CFG_TOTAL_TXPDUID];               

#endif

#if (STD_ON == CANIF_PUBLIC_SETDYNAMICTXID_API)
 Can_IdType  CanIfTxPduCanIdForDynamic[CANIF_CFG_TOTAL_TXPDUID];        
#endif 

#if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)
	CanIf_NotifStatusType   CanIfTxNotifStatus[CANIF_CFG_TOTAL_TXPDUID];     
#endif

#if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
 CanIf_NotifStatusType   CanIfRxNotifStatus[CANIF_CFG_TOTAL_RXPDUID];      
#endif

#if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
  uint8 CanIfRxBufferSduData[CANIF_CFG_TOTAL_RXPDUID][8];                  
  PduLengthType CanIfRxBufferSduLength[CANIF_CFG_TOTAL_RXPDUID] ;          
#endif

#define CANIF_STOP_SEC_VAR_UNSPECIFIED
#include "MemMap.h"




#define CANIF_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

const PduIdType  CanIfInitNumberOfCanRxPduIds =  CANIF_CFG_TOTAL_RXPDUID;

const PduIdType  CanIfInitNumberOfCanTxPduIds = CANIF_CFG_TOTAL_TXPDUID; 

const Can_HwHandleType  CanIfInitNumberofHrh = CANIF_CFG_TOTAL_HRH;  

/**********************************************************************************************************************
*  Need to be configed
*********************************************************************************************************************/


const CanIf_RxPduConfigType  CanIfRxPduConfig[CANIF_CFG_TOTAL_RXPDUID] =
{

    /* 0*/   /* CanIfRxPduId*/ 
    {

        #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
            0, 					/* CanIfRxPduUpperLayerHandle */
        #endif

            0xcfe6cee,            	/* CanId*/
            EXTENDED_CAN,  		/* CanIdType */
            0,             		/*CanIfRxPduHrhIdRef*/
            8,               	/* CanIfRxPduDlc */
            Com_RxIndication,		/* CanIfRxPduUserRxIndicationName */

        #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
            FALSE,              /* CanIfRxPduReadNotifyStatus */

        #endif


        #if(STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
            FALSE,				/* CanIfRxPduReadData */
        #endif


        #if(STD_ON == CANIF_RX_PDU_RANGE_CANID)
            NULL_PTR,            	/* CanIfRxPduRangePtr */
        #endif

        #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
            1,    				/*CanIfRxPduNextHrh*/
        #endif

    },

    /* 1*/   /* CanIfRxPduId*/ 
    {

        #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
            1, 					/* CanIfRxPduUpperLayerHandle */
        #endif

            0x18f00117,            	/* CanId*/
            EXTENDED_CAN,  		/* CanIdType */
            1,             		/*CanIfRxPduHrhIdRef*/
            8,               	/* CanIfRxPduDlc */
            Com_RxIndication,		/* CanIfRxPduUserRxIndicationName */

        #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
            FALSE,              /* CanIfRxPduReadNotifyStatus */

        #endif


        #if(STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
            FALSE,				/* CanIfRxPduReadData */
        #endif


        #if(STD_ON == CANIF_RX_PDU_RANGE_CANID)
            NULL_PTR,            	/* CanIfRxPduRangePtr */
        #endif

        #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
            2,    				/*CanIfRxPduNextHrh*/
        #endif

    },

    /* 2*/   /* CanIfRxPduId*/ 
    {

        #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
            2, 					/* CanIfRxPduUpperLayerHandle */
        #endif

            0x18f00121,            	/* CanId*/
            EXTENDED_CAN,  		/* CanIdType */
            2,             		/*CanIfRxPduHrhIdRef*/
            8,               	/* CanIfRxPduDlc */
            Com_RxIndication,		/* CanIfRxPduUserRxIndicationName */

        #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
            FALSE,              /* CanIfRxPduReadNotifyStatus */

        #endif


        #if(STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
            FALSE,				/* CanIfRxPduReadData */
        #endif


        #if(STD_ON == CANIF_RX_PDU_RANGE_CANID)
            NULL_PTR,            	/* CanIfRxPduRangePtr */
        #endif

        #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
            3,    				/*CanIfRxPduNextHrh*/
        #endif

    },

    /* 3*/   /* CanIfRxPduId*/ 
    {

        #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
            3, 					/* CanIfRxPduUpperLayerHandle */
        #endif

            0x18fe4f0b,            	/* CanId*/
            EXTENDED_CAN,  		/* CanIdType */
            3,             		/*CanIfRxPduHrhIdRef*/
            8,               	/* CanIfRxPduDlc */
            Com_RxIndication,		/* CanIfRxPduUserRxIndicationName */

        #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
            FALSE,              /* CanIfRxPduReadNotifyStatus */

        #endif


        #if(STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
            FALSE,				/* CanIfRxPduReadData */
        #endif


        #if(STD_ON == CANIF_RX_PDU_RANGE_CANID)
            NULL_PTR,            	/* CanIfRxPduRangePtr */
        #endif

        #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
            CANIF_LAST_HRH_RXPDUID,    				/*CanIfRxPduNextHrh*/
        #endif

    }
};

#if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
    const Can_HwHandleType   CanIfHrhFirstRxPduID[CANIF_CFG_TOTAL_HRH]=
    {
        /* HRH-0 */
        0
    };
#endif

#if(STD_ON == CANIF_HRH_RANGE_FILTER)
    const CanIf_HrhRangeCfgType   CanIfHrhRangeCfg[CANIF_CFG_TOTAL_HRH]=
    {
         /*HRH-0*/
         {
             0xcfe6cee,  			/*CanIfHrhRangeRxPduLowerCanId*/
             0xcfe6cee,  			/*CanIfHrhRangeRxPduUpperCanId */
             EXTENDED_CAN   			/* CanIfHrhRangeRxPduRangeCanIdType */
         }
    };
#endif

const CanIf_TxPduConfigType CanIfTxPduConfig[CANIF_CFG_TOTAL_TXPDUID] =
{
    /*0*/       /* CanIfTxPduId*/
    {
    
        #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
            0, 							/* CanIfTxPduUpperLayerHandle*/
        #endif


        0x18fd0700, 						/* CanId*/
        EXTENDED_CAN,				/* CanIdType */
        4,							/* Hardware Transmit Handle */
        8,							/* Data Length Code */
            Com_TxConfirmation,		/* CanIfTxPduUserTxConfirmationUL */
        #if (STD_ON == CANIF_PUBLIC_SETDYNAMICTXID_API)
            STATIC_TXPDU,           /* CanIfTxPduType */
        #endif


        #if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)
            FALSE    			/* CanIfTxPduReadNotifyStatus */
        #endif
    }
};



#define CANIF_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"
