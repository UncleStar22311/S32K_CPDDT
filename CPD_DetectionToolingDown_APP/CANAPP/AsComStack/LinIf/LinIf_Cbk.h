#ifndef LINIF_CBK_H
#define LINIF_CBK_H

/*******************************************************************************
*   Includes 
*******************************************************************************/
#include "ComStack_Types.h"

#define LINIF_START_SEC_PUBLIC_CODE
#include "MemMap.h"

extern FUNC(void, LINIF_PUBLIC_CODE)   LinIf_CheckWakeup
( 
    NetworkHandleType Channel
);

#define LINIF_STOP_SEC_PUBLIC_CODE
#include "MemMap.h"

#define  LIN_LOSE_CONNECT_CHECK_TIME      5U
#define  LIN_CONNECT_OK                   0U
#define  LIN_LOSE_CONNECT                 1U
#define  LinIf_FrameHandle_Num            8U

extern   uint8 LIN_err[20];
extern   uint8 LoseConnectCnt[20];


#endif
