

#ifndef _J1939Rm_H_
#define _J1939Rm_H_

/* Includes */
/******************************************************************************/
#include "J1939Rm_Types.h"
#include "J1939Rm_Cfg.h"


/******************************************************************************
data type definitions
******************************************************************************/


/*******************************************************************************
function definitions
*******************************************************************************/


extern void J1939Rm_Init
( 
    const J1939Rm_ConfigType* configPtr 
);
extern void J1939Rm_DeInit( void );

#if (STD_ON == J1939Rm_VERSIONAPI)
extern void J1939Rm_GetVersionInfo
( 
    Std_VersionInfoType * versioninfo 
);
#endif

extern Std_ReturnType J1939Rm_SetState
( 
    NetworkHandleType channel, 
    uint8 node, 
    J1939Rm_StateType newState 
);


extern void J1939Rm_MainFunction( void );
extern Std_ReturnType J1939DcmDm02ReqHandler( void );
#endif



