
#ifndef _J1939DCM_App_H_
#define _J1939DCM_CFG_H_
/* Includes */
#include "BaseComm.h"

#ifdef  J1939DCM_APP_C
#define  J1939DCM_APP_EXT
#define  J1939DCM_APP_CON
#else
#define  J1939DCM_APP_EXT  extern
#define  J1939DCM_APP_CON  const
#endif



typedef struct
{

	uint8  iLampStatus ;
	uint8  J1939DcmDtcStats;
	uint8  J1939DcmDtcOC;
	uint32 J1939DcmDtc;
}J1939DcmDtcUserType;

#define J1939DCM_DTC_NUM     (4U)

extern J1939DcmDtcUserType  J1939DcmDtcTable[J1939DCM_DTC_NUM];

#ifdef J1939DCM_DM01_SUPPORT
extern Std_ReturnType APP_J1939Dcm_DM01ReqHandle( void );
extern Std_ReturnType APP_J1939Dcm_DM01Trigger(void);
#endif
#ifdef J1939DCM_0xFFE1_SUPPORT
extern Std_ReturnType APP_J1939Dcm_0xFFE1ReqHandle( void );
extern Std_ReturnType APP_J1939Dcm_0xFFE1Trigger(void);
#endif
#ifdef J1939DCM_0xFFEB_SUPPORT
extern Std_ReturnType APP_J1939Dcm_0xFFEBReqHandle( void );
#endif
#endif
extern uint8 Test_Trigger;
