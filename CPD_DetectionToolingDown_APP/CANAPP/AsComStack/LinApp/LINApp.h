#ifndef LIN_APP_H
#define LIN_APP_H


#ifdef  LIN_APP_C
#define LIN_APP_EXT
#define LIN_APP_CON
#else  
#define LIN_APP_EXT     extern
#define LIN_APP_CON     const
#endif 

#include "Lin.h"
#include "LinIf.h"


/*LIN 0*/
typedef struct
{
    /* byte 0 */
    uint8 Tx_Sig_Debug                    :4;
    uint8 Tx_Sig_Unused                   :4;
}Tx_MsgType_Debug;

typedef union
{
    uint8  _c[1];
    Tx_MsgType_Debug Tx_Msg_Debug;
}Tx_MsgType_Buf_Debug;

/********************************************************
 * Signal structures
 *********************************************************/
typedef struct {
  uint8 RnSenEn :   1;
  uint8 ScreenWiperStpPos :   1;
  uint8 LtSenEn :   1;
  uint8 Unused0 : 1;
  uint8 RnSensty : 4;
  uint8 BCM_VehicleSpeed : 8;
  uint8 BkLightCtr :   1;
  uint8 Ignition_OFF : 1;
  uint8 Ignition_ACC : 1;
  uint8 Ignition_ON : 1;
  uint8 Unused1 : 4;
  uint8 Unused2 : 3;
  uint8 RLS_LstFram : 1;
  uint8 LCS_LstFram : 1;
  uint8 RCS_LstFram : 1;
  uint8 Unused3 : 2;
  uint8 Unused4 : 8;
  uint8 Unused5 : 8;
  uint8 Unused6 : 8;
  uint8 Unused7 : 8;
}IpduBCM1_Type;

typedef struct {
  uint8 HBSwtSig :   2;
  uint8 L_TurnLgtSt :   2;
  uint8 R_TurnLgtSt :   2;
  uint8 WiperSwtOFF : 2;
  uint8 WiperModeAutoSwt : 2;
  uint8 WiperModeLowSwt : 2;
  uint8 WiperModeHighSwt :   2;
  uint8 WiperModeMistSwt : 2;
  uint8 WiperWashSwt : 2;
  uint8 OvertakeSwitch : 2;
  uint8 Unused0 : 4;
  uint8 Unused1 : 8;
  uint8 Unused2 : 8;
  uint8 Unused3 : 8;
  uint8 Unused4 : 8;
  uint8 Unused5 : 8;
}IpduLCS1_Type;

typedef struct {
  uint8 TransmissionSysRetarderGear :   3;
  uint8 JACBOGear :   2;
  uint8 ExhaustGear : 2;
  uint8 Unused0 : 1;
  uint8 UniversoonBrakeGear : 2;
  uint8 Unused1 :   6;
  uint8 Unused2 : 8;
  uint8 Unused3 : 8;
  uint8 Unused4 : 8;
  uint8 Unused5 : 8;
  uint8 Unused6 : 8;
  uint8 Unused7 : 8;
}IpduRCS2_Type;

typedef struct {
  uint8 MastSleepRe :   8;
  uint8 MasterDiagReqByte1 :   8;
  uint8 MasterDiagReqByte2 : 8;
  uint8 MasterDiagReqByte3 : 8;
  uint8 MasterDiagReqByte4 : 8;
  uint8 MasterDiagReqByte5 :   8;
  uint8 MasterDiagReqByte6 : 8;
  uint8 MasterDiagReqByte7 : 8;
}IpduMasterReq_Type;

typedef struct {
  uint8 RnMsgCount :   4;
  uint8 CommErr :   1;
  uint8 Unused0 : 3;
  uint8 RainVal_Byte0 : 8;
  uint8 RainVal_Byte1 : 8;
  uint8 ScreenWiperSpeed :   4;
  uint8 Unused1 : 4;
  uint8 Unused2 : 8;
  uint8 Unused3 : 8;
  uint8 Unused4 : 8;
  uint8 Unused5 : 8;
}IpduRLS1_Type;

typedef struct {
  uint8 LtMsgCount :   4;
  uint8 ReHBeam :   1;
  uint8 ReLBeam : 1;
  uint8 Unused0 : 2;
  uint8 SunshineAD_Byte0 : 8;
  uint8 SunshineAD_Byte1 : 8;
  uint8 HBeamOpenVal_Byte0 : 8;
  uint8 HBeamOpenVal_Byte1 : 8;
  uint8 Unused1 : 4;
  uint8 Unused2 : 8;
  uint8 Unused3 : 8;
}IpduRLS2_Type;

typedef struct {
  uint8 Batt_CNominal :   8;
  uint8 Batt_U0Min :   8;
  uint8 Batt_U0Max : 8;
  uint8 Batt_CCANominal : 8;
  uint8 Temperature_Upred : 8;
  uint8 Batt_Technology : 3;
  uint8 Batt_ChangeNotification : 1;
  uint8 Unused0 : 4;
  uint8 Unused1 : 8;
  uint8 Unused2 : 8;
}IpduSG_BatConfig_Type;

typedef struct {
  uint8 BatteryCurrent_Byte0 :   8;
  uint8 BatteryCurrent_Byte1 :   8;
  uint8 BatteryVoltage_Byte0 : 8;
  uint8 BatteryVoltage_Byte1 : 8;
  uint8 CentreTapVoltage_Byte0 : 8;
  uint8 CentreTapVoltage_Byte1 : 8;
  uint8 InChipTemperature_Byte0 : 8;
  uint8 InChipTemperature_Byte1 : 1;
  uint8 CurrentRangeMeas : 2;
  uint8 Unused0 : 5;
}IpduIBS_DataAcq_Type;

typedef struct {
  uint8 SOC_Byte0 :   8;
  uint8 SOC_Byte1 :   8;
  uint8 SOCUpperTolerance : 8;
  uint8 SOCLowerTolerance : 8;
  uint8 BatteryTemperature : 8;
  uint8 SOCRecalibrated : 1;
  uint8 EndOfDischarge : 1;
  uint8 FullCharge : 1;
  uint8 ExtChargerDetected : 1;
  uint8 Unused0 : 1;
  uint8 RequestBatteryParameters : 1;
  uint8 IBSErrorCommon : 1;
  uint8 MANDATORY_RESPONSE_ERROR_SIGNAL : 1;
}IpduIBS_SOC_Type;

typedef struct {
  uint8 UPredNextCrank :   8;
  uint8 UPredGivenTemperature :   8;
  uint8 UBattMinLastCrank_Byte0 : 8;
  uint8 UBattMinLastCrank_Byte1 : 8;
  uint8 IBattMinLastCrank_Byte0 : 8;
  uint8 IBattMinLastCrank_Byte1 : 8;
  uint8 NewCrankDetected : 1;
  uint8 Unused0 : 7;
  uint8 Unused1 : 8;
}IpduIBS_SOF_Type;

typedef struct {
  uint8 SOH :   8;
  uint8 CapacityLossTop :   8;
  uint8 CapacityLossBottom : 8;
  uint8 CentreTapDifference : 8;
  uint8 Sulfation : 1;
  uint8 BatteryDefect : 1;
  uint8 Unused0 : 6;
  uint8 Unused1 : 8;
  uint8 Unused2 : 8;
  uint8 Unused3 : 8;
}IpduIBS_SOH_Type;

typedef struct {
  uint8 RiImpedance :   8;
  uint8 RiSigStrength :   8;
  uint8 Ri0ImpedanceAvg : 8;
  uint8 RiCrank : 8;
  uint8 Ri0CrankAvg : 8;
  uint8 Ri0Avg : 8;
  uint8 Unused0 : 8;
  uint8 Unused1 : 8;
}IpduIBS_BatRes_Type;

typedef struct {
  uint8 AhChargedCycle_Byte0 :   8;
  uint8 AhChargedCycle_Byte1 :   8;
  uint8 AhDischargedCycle_Byte0 : 8;
  uint8 AhDischargedCycle_Byte1 : 8;
  uint8 QuiescentCurrentMinimal : 8;
  uint8 QuiescentCurrentAverage : 8;
  uint8 LastMeasuredOCV_Byte0 : 8;
  uint8 LastMeasuredOCV_Byte1 : 8;
}IpduIBS_DriCycle_Type;

typedef struct {
  uint8 AhChargedLifetime_Byte0 :   8;
  uint8 AhChargedLifetime_Byte1 :   8;
  uint8 AhDischargedLifetime_Byte0 : 8;
  uint8 AhDischargedLifetime_Byte1 : 8;
  uint8 TimeInService_Byte0 : 8;
  uint8 TimeInService_Byte1 : 8;
  uint8 CounterEOD : 4;
  uint8 CounterIching : 4;
  uint8 Unused0 : 8;
}IpduIBS_BatHistory_Type;

typedef struct {
  uint8 WakeupByCurrent :   1;
  uint8 WakeupByChargeCurrent :   1;
  uint8 WakeupByCharge : 1;
  uint8 WakeupBySleepmode : 1;
  uint8 WakeupByBatteryVoltage : 1;
  uint8 WakeupByEndOfDischarge : 1;
  uint8 Unused0 : 2;
  uint8 Unused1 : 8;
  uint8 Batt_CNominal_coded : 8;
  uint8 Batt_U0Min_coded : 8;
  uint8 Batt_U0Max_coded : 8;
  uint8 Batt_CCANominal_coded : 8;
  uint8 Temperature_Upred_coded : 8;
  uint8 Batt_Technology_coded : 3;
  uint8 Unused2 : 5;
}IpduIBS_Status_Type;

/***************************************
 * Message unions
 **************************************/
typedef union {
	IpduBCM1_Type IpduBCM1;
  uint8 _c[8];
}IpduBCM1_bufType;

typedef union {
	IpduLCS1_Type IpduLCS1;
  uint8 _c[8];
}IpduLCS1_bufType;

typedef union {
	IpduRCS2_Type IpduRCS2;
  uint8 _c[8];
}IpduRCS2_bufType;

typedef union {
	IpduMasterReq_Type IpduMasterReq;
  uint8 _c[8];
}IpduMasterReq_bufType;

typedef union {
	IpduRLS1_Type IpduRLS1;
  uint8 _c[8];
}IpduRLS1_bufType;

typedef union {
	IpduRLS2_Type IpduRLS2;
  uint8 _c[8];
}IpduRLS2_bufType;

typedef union {
	IpduSG_BatConfig_Type IpduSG_BatConfig;
  uint8 _c[8];
}IpduSG_BatConfig_bufType;

typedef union {
	IpduIBS_DataAcq_Type IpduIBS_DataAcq;
  uint8 _c[8];
}IpduIBS_DataAcq_bufType;

typedef union {
	IpduIBS_SOC_Type IpduIBS_SOC;
  uint8 _c[8];
}IpduIBS_SOC_bufType;

typedef union {
	IpduIBS_SOF_Type IpduIBS_SOF;
  uint8 _c[8];
}IpduIBS_SOF_bufType;

typedef union {
	IpduIBS_SOH_Type IpduIBS_SOH;
  uint8 _c[8];
}IpduIBS_SOH_bufType;

typedef union {
	IpduIBS_BatRes_Type IpduIBS_BatRes;
  uint8 _c[8];
}IpduIBS_BatRes_bufType;

typedef union {
	IpduIBS_DriCycle_Type IpduIBS_DriCycle;
  uint8 _c[8];
}IpduIBS_DriCycle_bufType;

typedef union {
	IpduIBS_DriCycle_Type IpduIBS_DriCycle;
  uint8 _c[8];
}IpduIBS_BatHistory_bufType;

typedef union {
	IpduIBS_Status_Type IpduIBS_Status;
  uint8 _c[8];
}IpduIBS_Status_bufType;


LIN_APP_EXT IpduBCM1_bufType Lin_BCM1_Buffer;
LIN_APP_EXT IpduRLS1_bufType Lin_RLS1_Buffer;
LIN_APP_EXT IpduRLS2_bufType Lin_RLS2_Buffer;
LIN_APP_EXT IpduLCS1_bufType Lin_LCS1_Buffer;
LIN_APP_EXT IpduRCS2_bufType Lin_RCS2_Buffer;
LIN_APP_EXT IpduSG_BatConfig_bufType Lin_SG_BatConfig_Buffer;
LIN_APP_EXT IpduIBS_DataAcq_bufType Lin_IBS_DataAcq_Buffer;
LIN_APP_EXT IpduIBS_SOC_bufType Lin_IBS_SOC_Buffer;
LIN_APP_EXT IpduIBS_SOF_bufType Lin_IBS_SOF_Buffer;
LIN_APP_EXT IpduIBS_SOH_bufType Lin_IBS_SOH_Buffer;
LIN_APP_EXT IpduIBS_BatRes_bufType Lin_IBS_BatRes_Buffer;
LIN_APP_EXT IpduIBS_DriCycle_bufType Lin_IBS_DriCyc_Buffer;
LIN_APP_EXT IpduIBS_BatHistory_bufType Lin_IBS_BatHistory_Buffer;
LIN_APP_EXT IpduIBS_Status_bufType Lin_IBS_Status_Buffer;


LIN_APP_EXT void LINAppInit(void);
LIN_APP_EXT void LINApp(void);

#endif



