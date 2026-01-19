

#ifndef _J1939DCM_CBK_H_
#define _J1939DCM_CBK_H_

extern void J1939Dcm_RequestIndication
( 
    uint8 node, 
    NetworkHandleType channel, 
    uint32 requestedPgn, 
    uint8 sourceAddress, 
    uint8 destAddress, 
    uint8 priority 
);
extern void J1939Dcm_RxIndication
( 
    PduIdType RxPduId, 
    const PduInfoType* PduInfoPtr 
);
extern void J1939Dcm_TxConfirmation
( 
    PduIdType TxPduId,
    Std_ReturnType result	
);
extern BufReq_ReturnType J1939Dcm_StartOfReception
( 
    PduIdType id, 
    const PduInfoType* info, 
    PduLengthType TpSduLength, 
    PduLengthType* bufferSizePtr 
);
extern BufReq_ReturnType J1939Dcm_CopyRxData
( 
    PduIdType id,
    const PduInfoType* info, 
    PduLengthType* bufferSizePtr 
);

extern BufReq_ReturnType J1939Dcm_CopyRmTxData
(
	PduIdType id,
	const PduInfoType* info,
	PduLengthType* bufferSizePtr
);

extern void J1939Dcm_TpRxIndication
( 
    PduIdType id, 
    Std_ReturnType result 
);
extern BufReq_ReturnType J1939Dcm_CopyTxData
( 
    PduIdType id, 
    PduInfoType* info, 
    RetryInfoType* retry, 
    PduLengthType* availableDataPtr 
);
extern void J1939Dcm_TpTxConfirmation
( 
    PduIdType id, 
    Std_ReturnType result 
);
extern Std_ReturnType J1939Dcm_TriggerOnDTCStatusChange
( 
    uint32 DTC, 
    uint8 DTCStatusOld, 
    uint8 DTCStatusNew 
);
extern void J1939Dcm_DemTriggerOnDTCStatus
( 
    uint32 DTC 
);
extern uint8 AppJ1939DcmSetDTCFilter
(
    uint8 DTCStatusFilter,
    uint8 DTCKind,
    uint8 NodeAddress,
    uint16* LampStatus
);
extern uint8 AppJ1939DcmGetNextFilteredDTC
(
    uint32* J1939DTC,
    uint8* OccurenceCounter
);

/***add for command request,don't need response**/
extern uint8 J1939Dcm_GetCommandReqFlg(void);
extern void J1939Dcm_ClearCommandReqFlg(void);
extern void J1939Dcm_SetCommandReqFlg(void);


#endif
