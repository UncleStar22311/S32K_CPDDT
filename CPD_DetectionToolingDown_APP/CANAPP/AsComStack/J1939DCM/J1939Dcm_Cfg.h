

#ifndef _J1939DCM_CFG_H_
#define _J1939DCM_CFG_H_
/* Includes */

#include "J1939Dcm_Types.h"
#include "J1939Tp.h"

/*Pre-processor switch for enabling version info API support.*/
#define J1939DCM_VERSIONAPI                            STD_OFF
/*Pre-processor switch for enabling development error detection support*/
#define J1939DcmDevErrorDetect                         STD_OFF

/*Call cycle of J1939Dcm_MainFunction.*/
#define J1939DCM_MAINFUNCPERIOD                        ((uint16)10u) /*uint: 1ms*/

/*Max  DTCs filtered in a single MainFunction cycle*/
#define J1939DCM_MAXDTCSPERMAINFUNC                    ((uint8)20u)

/*Size of common buffer (in Bytes). The buffer size should be as large as the
longest command or response message.*/
#define J1939DCM_COMMONBUFFSIZE                        ((uint8)100u) 

/*Size of DM01 buffer*/
#define J1939DM_DM01BUFFSIZE                           ((uint8)J1939DCM_MAXDTCSPERMAINFUNC * 4 + 2)   //82->J1939DCM_MAXDTCSPERMAINFUNC * 4 + 2

/*J1939DcmDiagnosticMessageAddress*/
#define J1939DCM_REQNODESA                             (0xF9u) //J1939RM_REQNODESA
#define J1939DCM_NODEADDRESS                           (0x7Au) //J1939RM_NODEADDRESS

/*J1939DcmDiagnosticMessageSupport*/
#define J1939DCM_DM01_SUPPORT
#define J1939DCM_DM01REQID                              (0x00u)

#define STOP_BROADCAST                                 ((uint8)0u)
#define START_BROADCAST                                ((uint8)1u)

#define BROADCAST_AUTOSTARTIMER                        ((uint32)6000u)/*Unit 1ms****/
/*request support PGN info*/
/*supported DMx messages*/
#define J1939DCM_REQPGNSUPPORTNUM     				   ((uint8)1u)
#define J1939DCM_REQCMDSUPPORTNUM     				   ((uint8)0u)
#define J1939DCM_RESSUPPORTNUM                        ((uint8)1u)



#define J1939DCM_DMTRIGMAXTIMES           			   ((uint8)20u)

#define J1939Dcm_DmTx(PudId,PudInfo)                    J1939Tp_Transmit(PudId,&PudInfo)




extern const J1939Dcm_DmReqManageType J1939Dcm_DmReqPgnTable[J1939DCM_REQPGNSUPPORTNUM];
extern const J1939Dcm_DmReqManageType J1939Dcm_DmReqCmdTable[J1939DCM_REQCMDSUPPORTNUM];
extern const J1939Dcm_DmTxPduIdType J1939Dcm_DmTxPduIdTable[J1939DCM_RESSUPPORTNUM];


   
#endif



