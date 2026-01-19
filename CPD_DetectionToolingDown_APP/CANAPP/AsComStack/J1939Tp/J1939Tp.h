

#ifndef _J1939TP_H_
#define _J1939TP_H_

/*******************************************************************************
*  Includes
*******************************************************************************/
#include "ComStack_Types.h"
//#include "J1939Tp_Types.h"
#include "J1939Tp_Cfg.h"





typedef struct
{
    uint8   Channel;
    uint8   NewDataFlag;
	uint32  RxPgn;
	PduInfoType   ComPgnInfo;

} J1939Com_InfoType;
typedef struct
{
    uint8   PgnInfoBuff[J1939TP_RXCOMPGN_MAXDATALENGTH];
} J1939Com_BuffType;


extern J1939Com_InfoType J1939Com_RxData[J1939TP_RXPGNNUM];
extern J1939Com_BuffType J1939Com_RxDataBuffer[J1939TP_RXPGNNUM];

/*******************************************************************************
*  Global Functions (Scope: Global)
*******************************************************************************/  
extern FUNC(void, J1939TP_CODE) J1939Tp_Init
( 
		P2CONST(J1939Tp_ConfigType, AUTOMATIC, AUTOMATIC) ConfigPtr
);

extern FUNC(void, J1939TP_CODE) J1939Tp_Shutdown
( 
	void
);

#if (J1939TP_VERSION_INFO_API==STD_ON)
extern FUNC(void, J1939TP_CODE)  J1939Tp_GetVersionInfo
( 
		P2VAR(Std_VersionInfoType, AUTOMATIC, AUTOMATIC) VersionInfo
);
#endif  

#ifdef J1939TP_TX_ENABLE
extern FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_Transmit
( 
	PduIdType TxSduId,
	P2CONST(PduInfoType, AUTOMATIC, AUTOMATIC) TxInfoPtr
);

extern FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CancelTransmitRequest
( 
	PduIdType TxSduId
); 
#endif

#ifdef J1939TP_RX_ENABLE
extern FUNC(Std_ReturnType, J1939TP_CODE) J1939Tp_CancelReceiveRequest
( 
	PduIdType RxSduId
);
#endif

extern FUNC(void, J1939TP_CODE) J1939Tp_MainFunction
(
	void
);

//extern void J1939Tp_InitChannel( uint8 channel);

//extern void J1939Tp_TxConfirmation( PduIdType TxPduId);





#endif
