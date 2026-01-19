/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: Dcm_DemIf.h
************************************************************************************************
*   Project/Product @: DCM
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
*   1.0         2019/08/06    zhongliang.yang    N/A         Original
*   1.1         xxxx/xx/xx    xxxxx              N/A         xxxxxxxx 
*     
************************************************************************************************
* END_FILE_HDR*/
#ifndef _DCM_CBK_H_
#define _DCM_CBK_H_

/*******************************************************************************
* Include files
********************************************************************************/
#include "BaseComm.h"
#include "J1939Dcm.h"

typedef struct _cCM_DM1_msgTypeTag
{
    uint8 AMT_LightStatus : 8;
    uint8 AMT_FlashStatus : 8;
    uint32 AMT_DTC1  : 32;

} _cCM_DM1_msgType;

/*******************************************************************************
* Global Function Prototype
********************************************************************************/
extern Std_ReturnType J1939Dcm_DemIf_Dm01ReqHandle(void);
extern Std_ReturnType J1939Dcm_DemIf_Dm02ReqHandle(void);
extern Std_ReturnType J1939Dcm_DemIf_Dm03ReqHandle(void);
extern Std_ReturnType J1939Dcm_DemIf_Dm11ReqHandle(void);
extern Std_ReturnType J1939Dcm_DemIf_Dm13ReqHandle(void);

#endif
