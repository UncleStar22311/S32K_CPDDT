/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: Can_Cfg.h
***********************************************************************************************
*   Project/Product @: CANDriver
*   Title           @: CAN driver Config Header file
*   Author          @:  zhongliang.Yang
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
*   Version     Date          Initials           CR#         Descriptions
*   --------    -----------   ----------------   --------    -----------------------
*   1.0         2018/05/29    zhongliang.yang    N/A         Original 
*   1.1         xxxx/xx/xx    xxxxx              N/A         xxxxxxxx 
*
************************************************************************************************
* END_FILE_HDR*/
#ifndef _CAN_CFG_H_        
#define _CAN_CFG_H_        
/*******************************************************************************
*   Includes
*******************************************************************************/
#include "BaseComm.h"    

/*******************************************************************************
*   Common Macro 
*******************************************************************************/
#define CAN_INTERRUPT         			        (1u)
#define CAN_POLLING           			        (2u)
#define CAN_STANDARD_ID_ONLY                    (1u)
#define CAN_EXTERNED_ID_ONLY                    (2u)
#define CAN_MIXED_ID                            (3u)
#define CAN_HOH_TX_MASK                         ((uint8)0x01)
#define CAN_HOH_RX_MASK                         ((uint8)0x00) 
#define CAN_HOH_FULL_MASK                       ((uint8)0x02) 
#define CAN_HOH_BASIC_MASK                      ((uint8)0x00) 
#define CAN_MAIN_FUNCTION_BUS_OFF_PERIOD   	    (1u)
#define CAN_MAIN_FUNCTION_MODE_PERIOD           (1u)
#define CAN_MAIN_FUNCTION_READ_PERIOD           (1u)
#define CAN_MAIN_FUNCTION_WAKEUP_PERIOD         (1u)
#define CAN_MAIN_FUNCTION_WRITE_PERIOD          (1u)

#define CAN_DEV_ERROR_DETECT                     STD_OFF
#define CAN_HW_TRANSMIT_CANCELLATION             STD_OFF 
#define CAN_IDENTICAL_ID_CANCELLATION            STD_OFF 
#define CAN_MULTIPLEXED_TRANSMISSION             STD_OFF 
#define CAN_TIMEOUT_DURATION                     (2000u)  
#define CAN_VERSION_INFO_API                     STD_OFF
#define CAN_USED_CONTROLLER_NUM                  (1u)

#define CAN_USED_HOH_NUM                        (5u)
#define CAN_VENDOR_ID_VALUE                     ((uint16)26)
#define CAN_MODULE_ID_VALUE                     ((uint16)80)
#define CAN_INSTANCE_ID_VALUE_0                 ((uint8)0)
#define CAN_SW_MAJOR_VERSION_VALUE               ((uint8)1)
#define CAN_SW_MINOR_VERSION_VALUE               ((uint8)3)
#define CAN_SW_PATCH_VERSION_VALUE               ((uint8)2)

#define Can_EnableGlobalInterrupts           Can_EnableGlobalInterrupt 
#define Can_DisableGlobalInterrupts          Can_DisableGlobalInterrupt
#define CAN_ID_TYPE_SUPPORT                      CAN_EXTERNED_ID_ONLY
#if CAN_ID_TYPE_SUPPORT ==CAN_STANDARD_ID_ONLY    
    #define CAN_ENABLE_EXTERNED_ID               STD_OFF    
#else  
    #define CAN_ENABLE_EXTERNED_ID               STD_ON   
#endif  /* #if (CAN_ID_TYPE_SUPPORT ==STANDARD_ID_ONLY) */  
 
#endif /* _CAN_CFG_H_ */ 
#define CAN0_CONTROLLER_ACTIVATION               STD_ON 
#define CAN0_CONTROLLER_BASE_ADDRESS 	         (0x40024000UL)
#define CAN0_CLKSRC_BUSCLK   		             STD_OFF
#define CAN0_CLOCK_REFERENCE                     (8000U)
#define CAN0_CONTROLLER_BAUD_RATE                 (500U)
#define CAN0_RX_PROCESSING    			         CAN_INTERRUPT
#define CAN0_TX_PROCESSING    			         CAN_INTERRUPT
#define CAN0_BUSOFF_PROCESSING   		         CAN_INTERRUPT
#define CAN0_WAKEUP_PROCESSING                   CAN_INTERRUPT
#define CAN0_BACKWARDS_COMPATIBILITY 	         STD_OFF
#define CAN0_BUSOFF_AUTOREC             	     STD_OFF
  
#define CAN_PHY0_ACTIVATION                      CAN0_CONTROLLER_ACTIVATION 
#define CAN_PHY0_RX_PROCESSING                   CAN0_RX_PROCESSING  
#define CAN_PHY0_TX_PROCESSING                   CAN0_TX_PROCESSING  
#define CAN_PHY0_WAKEUP_PROCESSING               CAN0_WAKEUP_PROCESSING  
#define CAN_PHY0_BUSOFF_PROCESSING               CAN0_BUSOFF_PROCESSING  
#define CAN_PHY0_TO_LOGIC		                 (0u) 
