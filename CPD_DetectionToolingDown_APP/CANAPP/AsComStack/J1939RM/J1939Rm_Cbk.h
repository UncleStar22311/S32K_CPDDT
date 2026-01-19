

#ifndef _J1939Rm_CBK_H_
#define _J1939Rm_CBK_H_

#include "J1939Rm_Types.h"

extern void J1939Rm_RxIndication
( 
    PduIdType RxPduId, 
    const PduInfoType* PduInfoPtr 
);
extern void J1939Rm_TxConfirmation
( 
    PduIdType TxPduId ,
	Std_ReturnType result
);
/*
extern boolean J1939Rm_CheckReceivedComIPdu(
	PduIdType PduId,
	const PduInfoType* PduInfoPtr
)
*/
#endif
