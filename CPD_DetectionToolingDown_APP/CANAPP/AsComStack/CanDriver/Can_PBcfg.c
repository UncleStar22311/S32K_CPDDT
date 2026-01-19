/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: Can_PBcfg.c
***********************************************************************************************
*   Project/Product @: CANDriver
*   Title           @: Can_PBcfg.c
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
/****************************************************************************** 
* Includes   
*******************************************************************************/
#include "Can.h"      
 
/****************************************************************************** 
* Config Parameters    
*******************************************************************************/
#define CAN_START_SEC_CONFIG_DATA_UNSPECIFIED  
#include "MemMap.h"        
  
CONST(uint8, CAN_CONFIG_CONST) CanControllerIDtoPhys[CAN_USED_CONTROLLER_NUM] = 
{ 
    #if (CAN_USED_CONTROLLER_NUM >= 1) 
        0,
    #endif 
  
}; 
CONST(Can_RegInitType, CAN_CONFIG_CONST) CanRegInit[CAN_USED_CONTROLLER_NUM]=  
{  
    #if (CAN_USED_CONTROLLER_NUM >= 1)  
    { 
		 0x00u,
        0x82u|CAN0_BCC_CFG,  
        0x00u,   
        0x3fu,   
        0x01u, 
        0xE2u,
        0x00u|CAN0_BUSOFF_INT_CFG|CAN0_CLKSRC_CFG, 
        0x6|CAN0_BUSOFF_RECCFG,
        0x1fffffffu, /*CanRGMask*/  
        0x1fffffffu, /*CanR14Mask*/  
        0x1fffffffu, /*CanR15Mask*/  
        0xffffffffu,/*CanIntMask1*/  
        0xffffffffu,/*CanIntMask2*/ 
    }, 
    #endif  /* #if (CAN_USED_CONTROLLER_NUM >=1) */ 
 };  
   
CONST(Can_HardwareObjectConfigType, CAN_CONFIG_CONST) CanHardwareObjectConfig[CAN_USED_HOH_NUM]=  
{  
    /* CAN0 RX MB */  
    /*0*/   
    {  
        0,   
        0xcfe6cee,       
        CAN_HOH_RX_MASK|CAN_HOH_FULL_MASK,     
        0xffffffffu,    
    },
    /*1*/   
    {  
        0,   
        0x18f00117,       
        CAN_HOH_RX_MASK|CAN_HOH_FULL_MASK,     
        0xffffffffu,    
    },
    /*2*/   
    {  
        0,   
        0x18f00121,       
        CAN_HOH_RX_MASK|CAN_HOH_FULL_MASK,     
        0xffffffffu,    
    },
    /*3*/   
    {  
        0,   
        0x18fe4f0b,       
        CAN_HOH_RX_MASK|CAN_HOH_FULL_MASK,     
        0xffffffffu,    
    },
    /*4*/   
    {  
        0,   
        0x18fd0700,       
        CAN_HOH_TX_MASK|CAN_HOH_FULL_MASK,     
        0xffffffffu,    
    },
};
CONST(uint8, CAN_CONFIG_CONST) CanIntConfig[CAN_USED_CONTROLLER_NUM]=    
{  
    #if(CAN_USED_CONTROLLER_NUM >= 1)
        CAN0_BUSOFF_INT_CFG|CAN0_RX_INT_CFG|CAN0_TX_INT_CFG, 
    #endif  
};  
CONST(Can_HwHandleType, CAN_CONFIG_CONST) CanRxMBStartNum[CAN_USED_CONTROLLER_NUM]= 
{  
    0,  
};   
   
CONST(Can_HwHandleType, CAN_CONFIG_CONST) CanRxMBSum[CAN_USED_CONTROLLER_NUM]=  
{  
    4,  
};   
   
CONST(Can_HwHandleType, CAN_CONFIG_CONST) CanTxMBStartNum[CAN_USED_CONTROLLER_NUM]=  
{  
    4,  
};   
   
CONST(Can_HwHandleType, CAN_CONFIG_CONST) CanTxMBSum[CAN_USED_CONTROLLER_NUM]= 
{   
    1,  
};   
   
CONST(Can_HwHandleType, CAN_CONFIG_CONST) CanHohStartNum[2*CAN_USED_CONTROLLER_NUM]= 
{    
    0,  
    4,  
};   
   
#define CAN_STOP_SEC_CONFIG_DATA_UNSPECIFIED  
#include "MemMap.h"   
