

#ifndef _J1939TP_CBK_H_
#define _J1939TP_CBK_H_

/*******************************************************************************
*  Includes
*******************************************************************************/
#include "ComStack_Types.h"

/*******************************************************************************
*  Global Functions (Scope: Global)
*******************************************************************************/ 
FUNC(void, J1939TP_CODE)  J1939Tp_RxIndication
( 
    PduIdType RxPduId, 
    P2CONST(PduInfoType, AUTOMATIC, J1939TP_CBK_DRV_VAR)PduInfoPtr
); 

FUNC(void, J1939TP_CODE) J1939Tp_TxConfirmation
( 
    PduIdType TxPduId 
); 


#endif
