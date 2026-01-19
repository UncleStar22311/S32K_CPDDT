/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology 
* 
***********************************File Info***************************************************
*   File Name       @: App_Dcm.h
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
*   1.0         2018/05/29    zhongliang.yang    N/A         Original 
*   1.1         xxxx/xx/xx    xxxxx              N/A         xxxxxxxx 
*
************************************************************************************************
* END_FILE_HDR*/

#ifndef _APP_DCM_H_
#define _APP_DCM_H_

/**************************************************************************************************
* Include files
**************************************************************************************************/
#include "Dcm_Cfg.h"

/**************************************************************************************************
* Macros
**************************************************************************************************/
/* For 0x22 */
  #define ReadHandle_0x7400            0u
  #define ReadHandle_0x7401            1u
  #define ReadHandle_0x7402            2u
  #define ReadHandle_0x7403            3u
  #define ReadHandle_0x7404            4u
  #define ReadHandle_0x7405            5u
  #define ReadHandle_0x7406            6u
  #define ReadHandle_0x7407            7u
  #define ReadHandle_0x7408            8u
  #define ReadHandle_0x7409            9u
  #define ReadHandle_0x740A            10u
  #define ReadHandle_0x740B            11u
  #define ReadHandle_0x740C            12u
  #define ReadHandle_0x740D            13u
  #define ReadHandle_0x740E            14u
  #define ReadHandle_0x740F            15u
  #define ReadHandle_0x7410            16u
  #define ReadHandle_0x7411            17u
  #define ReadHandle_0x7412            18u
  #define ReadHandle_0x7413            19u
  #define ReadHandle_0x7414            20u
  #define ReadHandle_0x7415            21u
  #define ReadHandle_0x7416            22u
  #define ReadHandle_0x7417            23u
  #define ReadHandle_0x7418            24u
  #define ReadHandle_0x7419            25u
  #define ReadHandle_0x741A            26u
  #define ReadHandle_0x741B            27u
  #define ReadHandle_0x741C            28u
  #define ReadHandle_0x741D            29u
  #define ReadHandle_0x741E            30u
  #define ReadHandle_0x741F            31u
  #define ReadHandle_0x7420            32u
  #define ReadHandle_0x7421            33u
  #define ReadHandle_0x7422            34u
  #define ReadHandle_0x7423            35u
  #define ReadHandle_0x7424            36u
  #define ReadHandle_0x7425            37u
  #define ReadHandle_0x7426            38u
  #define ReadHandle_0x7427            39u
  #define ReadHandle_0x7428            40u
  #define ReadHandle_0x7429            41u
  #define ReadHandle_0x742A            42u
  #define ReadHandle_0x742B            43u
  #define ReadHandle_0x742C            44u
  #define ReadHandle_0x742D            45u
  #define ReadHandle_0x742E            46u
  #define ReadHandle_0x742F            47u
  #define ReadHandle_0x7430            48u
  #define ReadHandle_0x7431            49u
  #define ReadHandle_0x7432            50u
  #define ReadHandle_0x7433            51u
  #define ReadHandle_0x7434            52u
  #define ReadHandle_0x7435            53u
  #define ReadHandle_0x7436            54u
  #define ReadHandle_0x7437            55u
  #define ReadHandle_0x7438            56u
  #define ReadHandle_0x7439            57u
  #define ReadHandle_0x743A            58u
  #define ReadHandle_0x743B            59u
  #define ReadHandle_0x743C            60u
  #define ReadHandle_0x743D            61u
  #define ReadHandle_0x743E            62u
  #define ReadHandle_0x743F            63u
  #define ReadHandle_0x7440            64u
  #define ReadHandle_0x7441            65u
  #define ReadHandle_0x7442            66u
  #define ReadHandle_0x7443            67u
  #define ReadHandle_0x7501            68u
  #define ReadHandle_0x7502            69u
  #define ReadHandle_0x7503            70u
  #define ReadHandle_0xF180            71u
  #define ReadHandle_0xF181            72u
  #define ReadHandle_0xF182            73u
  #define ReadHandle_0xF183            74u
  #define ReadHandle_0xF184            75u
  #define ReadHandle_0xF185            76u
  #define ReadHandle_0xF187            77u
  #define ReadHandle_0xF18A            78u
  #define ReadHandle_0xF18B            79u
  #define ReadHandle_0xF18C            80u
  #define ReadHandle_0xF190            81u
  #define ReadHandle_0xF193            82u
  #define ReadHandle_0xF195            83u
/* For 0x27 */
  #define Request_Seed_L1_Hanle            0u
  #define Send_Key_L1_Hanle            1u
  #define Request_Seed_L2_Hanle            2u
  #define Send_Key_L2_Hanle            3u
/* For 0x2E */
  #define WriteHandle_0x7443            0u
  #define WriteHandle_0x7501            1u
  #define WriteHandle_0x7502            2u
  #define WriteHandle_0x7503            3u
  #define WriteHandle_0xF183            4u
  #define WriteHandle_0xF184            5u
  #define WriteHandle_0xF185            6u
  #define WriteHandle_0xF190            7u
  #define WriteHandle_0xF195            8u
/**************************************************************************************************
* Application Callback Function Prototye
**************************************************************************************************/
#if(DCM_GENERAL_DIAGNOSTIC_REQUEST_CTL==STD_ON)
extern FUNC(Std_ReturnType,DCM_CODE) App_DiagnosticActive(void);
#endif
#if(DCM_COSTOMIZED_SERVCIE_SUPPORTED==STD_ON)
extern FUNC(void,DCM_CODE) App_CustomizedServcie(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
#endif
/* 10 */
extern uint8 gsPendingFlag;
extern uint32 spresponseflag ;
extern FUNC(void,DCM_CODE) App_DefaultSessionPre(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_DefaultSession(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_ProgrammingSession(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_ExtendedDiagnosticSession(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_DefaultSessionPost(Std_ReturnType Result);
extern FUNC(void,DCM_CODE) App_ProgrammingSessionPost(Std_ReturnType Result);
extern FUNC(void,DCM_CODE) App_ExtendedDiagnosticSessionPost(Std_ReturnType Result);
/* 11 */
extern FUNC(void,DCM_CODE) App_HardReset(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_SoftReset(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_HardResetPost(Std_ReturnType Result);
extern FUNC(void,DCM_CODE) App_SoftResetPost(Std_ReturnType Result);
extern FUNC(void,DCM_CODE) App_ClearDiagnosticInformation(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
/* 19 */
extern void DTCExtendedDataReqMsgCombine(uint8 DtcExtendedDataRecordNumber , uint8 DtcStatus ,uint32 Dtc,uint8* responseDataBuf,uint8 ExtendedDataTotalLength);
extern void DTCSnapshotReqMsgCombine(uint8 DtcSnapshotRecordNumber , uint8 DtcStatus ,uint32 Dtc,uint8* responseDataBuf,uint8 SnapshotTotalLength);
extern FUNC(void,DCM_CODE) App_ReportNumberOfDTCByStatusMask(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_ReportDTCByStatusMask(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_ReportDTCSnapshotRecordByDTCNumber(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_ReportDTCExtendedDataRecordByDTCNumber(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_ReportSupportedDTC(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
/* 22 */
extern FUNC(void,DCM_CODE) App_Read0x7400(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7401(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7402(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7403(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7404(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7405(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7406(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7407(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7408(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7409(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x740A(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x740B(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x740C(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x740D(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x740E(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x740F(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7410(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7411(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7412(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7413(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7414(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7415(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7416(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7417(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7418(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7419(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x741A(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x741B(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x741C(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x741D(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x741E(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x741F(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7420(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7421(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7422(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7423(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7424(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7425(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7426(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7427(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7428(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7429(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x742A(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x742B(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x742C(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x742D(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x742E(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x742F(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7430(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7431(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7432(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7433(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7434(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7435(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7436(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7437(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7438(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7439(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x743A(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x743B(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x743C(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x743D(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x743E(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x743F(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7440(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7441(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7442(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7443(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7501(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7502(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0x7503(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF180(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF181(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF182(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF183(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF184(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF185(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF187(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF18A(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF18B(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF18C(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF190(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF193(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Read0xF195(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
/* 23 */
/* 27 */
extern VAR(uint8, DCM_VARIABLE)   gSecurityAcessSequence[KIND_OF_SECURITY_LEVEL];
extern FUNC(void,DCM_CODE) App_Request_Seed_L1(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Send_Key_L1(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Request_Seed_L2(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Send_Key_L2(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
/* 28 */
extern uint8 gUds_CanRxAppFlag ;
extern uint8 gUds_CanTxAppFlag ;
extern void App_CommunicationCtrl(uint8 CtrlType,uint8 CommType);
extern FUNC(void,DCM_CODE) App_EnableRxAndTx(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_EnableRxAndDisableTx(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_DisableRxAndEnableTx(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_DisableRxAndTx(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
/* 2E */
extern FUNC(void,DCM_CODE) App_Write0x7443(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Write0x7501(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Write0x7502(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Write0x7503(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Write0xF183(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Write0xF184(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Write0xF185(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Write0xF190(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_Write0xF195(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
/* 2F */
#if(DCM_SERVICE_2F_ENABLED==STD_ON)
extern void App_ReturnControlToEcu0x740E(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x740E(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x740F(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x740F(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7410(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7410(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7411(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7411(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7412(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7412(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7413(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7413(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7414(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7414(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7415(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7415(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7416(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7416(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7417(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7417(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7418(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7418(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7419(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7419(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x741A(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x741A(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x741B(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x741B(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x741C(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x741C(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x741D(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x741D(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x741E(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x741E(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x741F(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x741F(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7420(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7420(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7421(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7421(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7422(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7422(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7423(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7423(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7424(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7424(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7425(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7425(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7426(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7426(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7427(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7427(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7428(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7428(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7429(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7429(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x742A(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x742A(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x742B(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x742B(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x742C(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x742C(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x742D(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x742D(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x742E(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x742E(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x742F(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x742F(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7430(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7430(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7431(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7431(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7432(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7432(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7433(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7433(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7434(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7434(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7435(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7435(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7436(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7436(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7437(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7437(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7438(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7438(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7439(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7439(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x743A(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x743A(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x743B(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x743B(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x743C(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x743C(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x743D(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x743D(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x743E(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x743E(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x743F(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x743F(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7440(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7440(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7441(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7441(Dcm_MsgContextType* pMsgContext);
extern void App_ReturnControlToEcu0x7442(Dcm_MsgContextType* pMsgContext);
extern void App_ShortTermAdjustment0x7442(Dcm_MsgContextType* pMsgContext);
#endif
/* 85 */
#define NUM_OF_DTC                153

#define DTCStatusAvailabilityMask           0x09

extern VAR(uint8, DCM_VARIABLE) gDTCRecordDiagControl;
extern VAR(uint8, DCM_VARIABLE) DTCStatus[NUM_OF_DTC];
extern uint32 SupportedDTC[NUM_OF_DTC];
extern FUNC(void,DCM_CODE) App_DTCRecordOn(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_DTCRecordOff(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_DTCRecordOn(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);
extern FUNC(void,DCM_CODE) App_DTCRecordOff(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_APPL_DATA) pMsgContext);




#endif
