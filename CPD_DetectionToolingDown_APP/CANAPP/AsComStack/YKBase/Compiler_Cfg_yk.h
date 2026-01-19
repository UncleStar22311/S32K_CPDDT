/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: Compiler_Cfg.h
************************************************************************************************
*   Project/Product @: 
*   Title           @: 
*   Author          @: zhongliang.Yang 
************************************************************************************************
*   Description     @: AUTOSAR Compiler config file 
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

#ifndef _COMPILER_CFG_YK_H_
#define _COMPILER_CFG_YK_H_



/*******************************************************************************
*   CAN Driver START 
*******************************************************************************/
#define CAN_PUBLIC_CODE                /* API functions                       */
#define CAN_PUBLIC_CONST               /* API constants                       */

#define CAN_PRIVATE_CODE               /* Internal functions                  */

#define CAN_PRIVATE_DATA               /* Module internal data                */
#define CAN_PRIVATE_CONST              /* Internal ROM Data                   */

#define CAN_APPL_CODE                  /* callbacks of the Application        */
#define CAN_APPL_CONST                 /* Applications' ROM Data              */
#define CAN_APPL_DATA                  /* Applications' RAM Data              */
#define CAN_FAST_DATA                  /* 'Near' RAM Data                     */


#define CAN_CONFIG_CONST               /* Desc. Tables -> Config-dependent    */
#define CAN_CONFIG_DATA                /* Config. dependent (reg. size) data  */

#define CAN_INIT_DATA                  /* Data which is initialized during
                                          Startup                             */
#define CAN_NOINIT_DATA                /* Data which is not initialized during
                                          Startup                             */
#define CAN_CONST                      /* Data Constants                      */
/*******************************************************************************
*   CAN Driver END 
*******************************************************************************/
 
/*******************************************************************************
*   CAN Interface START 
*******************************************************************************/
#define CANIF_PUBLIC_CODE                /* API functions                     */
#define CANIF_PUBLIC_CONST               /* API constants                     */

#define CANIF_PRIVATE_CODE               /* Internal functions                */

#define CANIF_PRIVATE_DATA               /* Module internal data              */
#define CANIF_PRIVATE_CONST              /* Internal ROM Data                 */

#define CANIF_APPL_CODE                  /* callbacks of the Application      */
#define CANIF_APPL_CONST                 /* Applications' ROM Data            */
#define CANIF_APPL_DATA                  /* Applications' RAM Data            */
#define CANIF_FAST_DATA                  /* 'Near' RAM Data                   */


#define CANIF_CONFIG_CONST               /* Desc. Tables -> Config-dependent  */
#define CANIF_CONFIG_DATA                /* Config. dependent (reg. size) data*/

#define CANIF_INIT_DATA                  /* Data which is initialized during
                                          Startup                             */
#define CANIF_NOINIT_DATA                /* Data which is not initialized during
                                          Startup                             */
#define CANIF_CONST                      /* Data Constants                    */
/*******************************************************************************
*   CAN Interface END 
*******************************************************************************/



/*******************************************************************************
*   COM START 
*******************************************************************************/
#define COM_PUBLIC_CODE                /* API functions                     */
#define COM_PUBLIC_CONST               /* API constants                     */

#define COM_PRIVATE_CODE               /* Internal functions                */

#define COM_PRIVATE_DATA               /* Module internal data              */
#define COM_PRIVATE_CONST              /* Internal ROM Data                 */

#define COM_APPL_CODE                  /* callbacks of the Application      */
#define COM_APPL_CONST                 /* Applications' ROM Data            */
#define COM_APPL_DATA                  /* Applications' RAM Data            */
#define COM_FAST_DATA                  /* 'Near' RAM Data                   */


#define COM_CONFIG_CONST               /* Desc. Tables -> Config-dependent  */
#define COM_CONFIG_DATA                /* Config. dependent (reg. size) data*/

#define COM_INIT_DATA                  /* Data which is initialized during
                                          Startup                             */
#define COM_NOINIT_DATA                /* Data which is not initialized during
                                          Startup                             */
#define COM_CONST            const     /* Data Constants                    */
#define COM_AUTOMOTIVE                 /* Automotive                    */
/*******************************************************************************
*   COM END 
*******************************************************************************/


/*******************************************************************************
*	CCP START
*******************************************************************************/
#define CCP_PUBLIC_CODE                /* API functions                     */
#define CCP_PUBLIC_CONST               /* API constants                     */

#define CCP_PRIVATE_CODE               /* Internal functions                */

#define CCP_PRIVATE_DATA               /* Module internal data              */
#define CCP_PRIVATE_CONST              /* Internal ROM Data                 */

#define CCP_APPL_CODE                  /* callbacks of the Application      */
#define CCP_APPL_CONST                 /* Applications' ROM Data            */
#define CCP_APPL_DATA                  /* Applications' RAM Data            */
#define CCP_FAST_DATA                  /* 'Near' RAM Data                   */


#define CCP_CONFIG_CONST               /* Desc. Tables -> Config-dependent  */
#define CCP_CONFIG_DATA                /* Config. dependent (reg. size) data*/

#define CCP_INIT_DATA                  /* Data which is initialized during
                                          Startup                             */
#define CCP_NOINIT_DATA                /* Data which is not initialized during
                                          Startup                             */
#define CCP_CONST                      /* Data Constants                    */
/*******************************************************************************
*	CCP END
*******************************************************************************/


/*******************************************************************************
*   FOR DIAGNOSTIC 
*******************************************************************************/
/*******************************************************************************
*   CANTP START 
*******************************************************************************/
#define CANTP_CODE
#define CANTP_PUBLIC_CODE                /* API functions                     */
#define CANTP_PUBLIC_CONST               /* API constants                     */

#define CANTP_PRIVATE_CODE               /* Internal functions                */

#define CANTP_PRIVATE_DATA               /* Module internal data              */
#define CANTP_PRIVATE_CONST              /* Internal ROM Data                 */

#define CANTP_APPL_CODE                  /* callbacks of the Application      */
#define CANTP_APPL_CONST                 /* Applications' ROM Data            */
#define CANTP_APPL_DATA                  /* Applications' RAM Data            */
#define CANTP_FAST_DATA                  /* 'Near' RAM Data                   */


#define CANTP_CONFIG_CONST               /* Desc. Tables -> Config-dependent  */
#define CANTP_CONFIG_DATA                /* Config. dependent (reg. size) data*/

#define CANTP_INIT_DATA                  /* Data which is initialized during
                                          Startup                             */
#define CANTP_NOINIT_DATA                /* Data which is not initialized during
                                          Startup                             */
#define CANTP_CONST                      /* Data Constants                    */
/*******************************************************************************
*   CANTP END 
*******************************************************************************/

/*******************************************************************************
*   PDUR START 
*******************************************************************************/
#define PDUR_CODE
#define PDUR_PUBLIC_CODE                /* API functions                     */
#define PDUR_PUBLIC_CONST               /* API constants                     */

#define PDUR_PRIVATE_CODE               /* Internal functions                */

#define PDUR_PRIVATE_DATA               /* Module internal data              */
#define PDUR_PRIVATE_CONST              /* Internal ROM Data                 */

#define PDUR_APPL_CODE                  /* callbacks of the Application      */
#define PDUR_APPL_CONST                 /* Applications' ROM Data            */
#define PDUR_APPL_DATA                  /* Applications' RAM Data            */
#define PDUR_FAST_DATA                  /* 'Near' RAM Data                   */


#define PDUR_CONFIG_CONST               /* Desc. Tables -> Config-dependent  */
#define PDUR_CONFIG_DATA                /* Config. dependent (reg. size) data*/

#define PDUR_INIT_DATA                  /* Data which is initialized during
                                          Startup                             */
#define PDUR_NOINIT_DATA                /* Data which is not initialized during
                                          Startup                             */
#define PDUR_CONST                      /* Data Constants                    */
/*******************************************************************************
*   PDUR END 
*******************************************************************************/

/*******************************************************************************
*   DCM START 
*******************************************************************************/
#define DCM_CODE                       /* FOR CONFIG DOCUMENT                 */
#define DCM_VARIABLE                   /* FOR CONFIG DOCUMENT                 */
#define DCM_PUBLIC_CODE                /* API functions                       */
#define DCM_PUBLIC_CONST               /* API constants                       */

#define DCM_PRIVATE_CODE               /* Internal functions                  */

#define DCM_PRIVATE_DATA               /* Module internal data                */
#define DCM_PRIVATE_CONST              /* Internal ROM Data                   */

#define DCM_APPL_CODE                  /* callbacks of the Application        */
#define DCM_APPL_CONST                 /* Applications' ROM Data              */
#define DCM_APPL_DATA                  /* Applications' RAM Data              */

#define DCM_CONFIG_CONST               /* Desc. Tables -> Config-dependent    */
#define DCM_CONFIG_DATA                /* Config. dependent (reg. size) data  */

#define DCM_INIT_DATA                  /* Data which is initialized during
                                          Startup                             */
#define DCM_NOINIT_DATA                /* Data which is not initialized during
                                          Startup                             */
#define DCM_CONST                      /* Data Constants                      */
/*******************************************************************************
*   DCM END 
*******************************************************************************/

/*******************************************************************************
*   LIN Communication Stack START
*******************************************************************************/

/*******************************************************************************
*   LIN Driver START 
*******************************************************************************/
#define LIN_PUBLIC_CODE                /* API functions                       */
#define LIN_PUBLIC_CONST               /* API constants                       */

#define LIN_PRIVATE_CODE               /* Internal functions                  */

#define LIN_PRIVATE_DATA               /* Module internal data                */
#define LIN_PRIVATE_CONST              /* Internal ROM Data                   */

#define LIN_APPL_CODE                  /* callbacks of the Application        */
#define LIN_APPL_CONST                 /* Applications' ROM Data              */
#define LIN_APPL_DATA                  /* Applications' RAM Data              */
#define LIN_FAST_DATA                  /* 'Near' RAM Data                     */


#define LIN_CONFIG_CONST               /* Desc. Tables -> Config-dependent    */
#define LIN_CONFIG_DATA                /* Config. dependent (reg. size) data  */

#define LIN_INIT_DATA                  /* Data which is initialized during
                                          Startup                             */
#define LIN_NOINIT_DATA                /* Data which is not initialized during
                                          Startup                             */
#define LIN_CONST                      /* Data Constants                      */
/*******************************************************************************
*   LIN Driver END 
*******************************************************************************/

/*******************************************************************************
*   LIN Interface START 
*******************************************************************************/
#define LINIF_PUBLIC_CODE                /* API functions                     */
#define LINIF_PUBLIC_CONST               /* API constants                     */

#define LINIF_PRIVATE_CODE               /* Internal functions                */

#define LINIF_PRIVATE_DATA               /* Module internal data              */
#define LINIF_PRIVATE_CONST              /* Internal ROM Data                 */

#define LINIF_APPL_CODE                  /* callbacks of the Application      */
#define LINIF_APPL_CONST                 /* Applications' ROM Data            */
#define LINIF_APPL_DATA                  /* Applications' RAM Data            */
#define LINIF_FAST_DATA                  /* 'Near' RAM Data                   */


#define LINIF_CONFIG_CONST               /* Desc. Tables -> Config-dependent  */
#define LINIF_CONFIG_DATA                /* Config. dependent (reg. size) data*/

#define LINIF_INIT_DATA                  /* Data which is initialized during
                                            Startup                           */
#define LINIF_NOINIT_DATA                /* Data which is not initialized during
                                            Startup                           */
#define LINIF_CONST                      /* Data Constants                    */
/*******************************************************************************
*   LIN Interface END 
*******************************************************************************/

/*******************************************************************************
*   DEM START
*******************************************************************************/
#define DEM_CODE                        /* FOR CONFIG DOCUMENT*/


/*******************************************************************************
*   DEM END
*******************************************************************************/



#define AUTOSAR_COMSTACKDATA

#define DEM_APPL_DATA
#define DEM_DCM_DATA
#define DEM_NVM_DATA
#define DEM_DCM_DATA
#define DEM_SHARED_DATA
#define DEM_VAR_NOINIT
#define DEM_APPL_CODE
#define DEM_CONST
#define ptrclass
#define DEM_NVM_DATA_NOINIT
#define DEM_VAR_INIT
#if 0
Dem_ClearEventAllowedFPtrType
Dem_GetFDCFPtrType
Dem_EventStatusChangedFPtrType
Dem_DtcStatusChangedFPtrType
Dem_EventDataChangedFPtrType
Dem_InitMonitorForEventFPtrType
Dem_InitMonitorForFuncFPtrType
Dem_ReadDataStandardFPtrType
Dem_ReadDataExtendedFPtrType
Dem_ReadDataFPtrType
#endif


#define J1939TP_CODE
#define J1939TP_CONST
#define J1939TP_APPL_DATA
#define J1939TP_APPL_CONST
#define J1939TP_APPL_CODE
#define J1939TP_CALLOUT_CODE
#define J1939TP_VAR_NOINIT
#define J1939TP_VAR_POWER_ON_INIT
#define J1939TP_VAR_FAST
#define J1939TP_VAR
#define J1939TP_CBK_DRV_VAR

/*******************************************************************************
*   FIM Interface START
*******************************************************************************/

#define FIM_CODE
#define FIM_CONST
#define FIM_APPL_DATA
#define FIM_VAR_NOINIT
#define FIM_VAR_INIT
/*******************************************************************************
*   FIM Interface END
*******************************************************************************/
#define CANNM_PBCFG
#define CANNM_PBCFG_ROOT


#define DET_VAR
//#define DET_CODE                       /* FOR CONFIG DOCUMENT                 */
//#define DET_VARIABLE                   /* FOR CONFIG DOCUMENT                 */
//#define DET_PUBLIC_CODE                /* API functions                       */
//#define DET_PUBLIC_CONST               /* API constants                       */
//
//#define DET_PRIVATE_CODE               /* Internal functions                  */
//
//#define DET_PRIVATE_DATA               /* Module internal data                */
//#define DET_PRIVATE_CONST              /* Internal ROM Data                   */
//
//#define DET_APPL_CODE                  /* callbacks of the Application        */
//#define DET_APPL_CONST                 /* Applications' ROM Data              */
//#define DET_APPL_DATA                  /* Applications' RAM Data              */
//
//#define DET_CONFIG_CONST               /* Desc. Tables -> Config-dependent    */
//#define DET_CONFIG_DATA                /* Config. dependent (reg. size) data  */
//
//#define DET_INIT_DATA                  /* Data which is initialized during
//                                          Startup                             */
//#define DET_NOINIT_DATA                /* Data which is not initialized during
//                                          Startup                             */
//#define DET_CONST                      /* Data Constants                      */
 #endif/* _COMPILER_CFG_H_ */
