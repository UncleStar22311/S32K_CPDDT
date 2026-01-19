
#define LIN_SOURCE
/**********************************************************************************************************************
 *  MISRA
 *********************************************************************************************************************/
/* Disable the following MISRA warnings because they would appear too often for individual suppression.
   See justification at the end of file */

/* PRQA S 0303 EOF */ /* MD_LIN_0303 */
/* PRQA S 0779 EOF */ /* MD_MSR_5.1_779 */

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/

#include "Lin.h"
//#include "EcuM_Cbk.h"
#include "LinIf_Cbk.h"

#if ( LIN_DEV_ERROR_REPORT == STD_ON )
# include "Det.h"
#endif

#if ( LIN_E_TIMEOUT_TYPE_DET == STD_OFF )
//# include "Dem.h"
#endif

#if ( LIN_RUNTIME_MEASUREMENT_SUPPORT == STD_ON )
# include "Rtm.h"
#endif

#if ( LIN_USE_ECUM_BSW_ERROR_HOOK == STD_ON )
# include "EcuM_Error.h"
#endif

/**********************************************************************************************************************
 *  VERSION CHECK
 *********************************************************************************************************************/

#if ( LIN_SW_MAJOR_VERSION != 6 )
# error "Source and Header are inconsistent (LIN_SW_MAJOR_VERSION)!"
#endif
#if ( LIN_SW_MINOR_VERSION != 1 )
# error "Source and Header are inconsistent (LIN_SW_MINOR_VERSION)!"
#endif
#if ( LIN_SW_PATCH_VERSION != 0 )
# error "Source and Header are inconsistent (LIN_SW_PATCH_VERSION)!"
#endif

#if ( LIN_TPS_MAJOR_VERSION != LIN_SW_MAJOR_VERSION )
# error "Source and Types Header are inconsistent (LIN_TPS_MAJOR_VERSION)!"
#endif
#if ( LIN_TPS_MINOR_VERSION != LIN_SW_MINOR_VERSION )
# error "Source and Types Header are inconsistent (LIN_TPS_MINOR_VERSION)!"
#endif
#if ( LIN_TPS_PATCH_VERSION != LIN_SW_PATCH_VERSION )
# error "Source and Types Header are inconsistent (LIN_TPS_PATCH_VERSION)!"
#endif

/**********************************************************************************************************************
 *  CONFIGURATION CHECK
 **********************************************************************************************************************/

#if   ( LIN_CONFIGURATION_VARIANT != LIN_CONFIGURATION_VARIANT_PRECOMPILE ) && \
      ( LIN_CONFIGURATION_VARIANT != LIN_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE )
# error "LIN_CONFIGURATION_VARIANT not in valid range, check settings in generation tool!"
#endif

#if ( LIN_HL_GENERATORMSR_IMPLEMENTATION != LIN_HL_GENERATORMSR_COMPATIBILITY_VERSION )
# error "Version of the Hl generator is not consistent with the implementation!"
#endif

#if ( LIN_LL_GENERATORMSR_IMPLEMENTATION != LIN_LL_GENERATORMSR_COMPATIBILITY_VERSION )
# error "Version of the LL generator is not consistent with the implementation!"
#endif

/**********************************************************************************************************************
 *  LOCAL CONSTANT MACROS
 **********************************************************************************************************************/

/* Baud Rate Register (LPUARTx_BAUD) */
#define BAUD_OSRx16     0x0F000000u
#define BAUD_OSRx24		0x17000000u
#define BAUD_LBKDIE     0x00008000u
#define BAUD_SBNS       0x00002000u

/* Status Register (LPUARTx_STAT) */
#define STAT_RDRF       0x00200000u
#define STAT_LBKDE      0x02000000u
#define STAT_BRK13      0x04000000u
#define STAT_LBKDIF     0x80000000u

#define STAT_VALID_BYTE 0x002F0000u

/* Control Register (LPUARTx_CTRL) */
#define CTRL_RIE        0x00200000u
#define CTRL_TE         0x00080000u
#define CTRL_RE         0x00040000u
#define CTRL_M          0x00000010u

#define CTRL_DISABLE    (CTRL_TE | CTRL_RE)
#define CTRL_ENABLE     (CTRL_RIE | CTRL_RE | CTRL_TE)
#define CTRL_SLEEP      (CTRL_RIE | CTRL_RE)

/**********************************************************************************************************************
 *  LOCAL FUNCTION MACROS
 **********************************************************************************************************************/

/* DET Report Handling */
/* PRQA S 3453 1 */ /* MD_MSR_19.7 */
#define Lin_Det_ReportError( Lin_ApiId, Lin_ErrorCode) (Det_ReportError(LIN_MODULE_ID, 0, (Lin_ApiId), (Lin_ErrorCode)))

/* RTM Support */
#if ( LIN_RUNTIME_MEASUREMENT_SUPPORT == STD_ON )
  /* PRQA S 3453, 342 2 */ /* MD_MSR_19.7, MD_MSR_19.13 */
# define Lin_Rtm_Start(RtmMeasurementPoint_id)  Rtm_Start( RtmConf_RtmMeasurementPoint_##RtmMeasurementPoint_id )
# define Lin_Rtm_Stop(RtmMeasurementPoint_id)   Rtm_Stop( RtmConf_RtmMeasurementPoint_##RtmMeasurementPoint_id )
#else
# define Lin_Rtm_Start(RtmMeasurementPoint_id)
# define Lin_Rtm_Stop(RtmMeasurementPoint_id)
#endif

/**********************************************************************************************************************
 *  LOCAL DATA TYPES AND STRUCTURES
 **********************************************************************************************************************/

/* Define if not already defined */
#if !defined (LIN_LOCAL)                                                                                                /* COV_LIN_COMPATIBILITY */
# define LIN_LOCAL static
#endif

#if !defined (LIN_LOCAL_INLINE)                                                                                         /* COV_LIN_COMPATIBILITY */
# define LIN_LOCAL_INLINE LOCAL_INLINE
#endif

/**********************************************************************************************************************
 *  LOCAL DATA PROTOTYPES
 **********************************************************************************************************************/

/*! Return values of Lin_TriggerLinController() */
typedef enum Lin_TriggerStatusTypeTag
{
  LIN_CTRL_BUSY,           /*<! Controller in process */
  LIN_CTRL_HEADER_ERROR,   /*<! Error in header, controller operation is stopped */
  LIN_CTRL_RESPONSE_ERROR, /*<! Error in response, controller operation is stopped */
  LIN_CTRL_DONE            /*<! Frame complete, controller operation is stopped, on RX data buffer is updated */
}Lin_TriggerStatusTyp;

/*! Return values of Lin_CtrlDetermineStatus() */
typedef enum Lin_CtrlStatusTypeTag
{
  LIN_CTRL_STATUS_BYTE_DONE,  /*<! A byte is received */
  LIN_CTRL_STATUS_ERROR,      /*<! The following error is occurred:
                                     - framing error (only on RX bytes)
                                     - bit error (only on TX bytes)*/
  LIN_CTRL_STATUS_INIT        /*<! Reset/Init LIN Controller (start with break field) */
}Lin_CtrlStatusTyp;

#if (LIN_USE_INIT_POINTER == STD_ON)

# define LIN_START_SEC_VAR_NOINIT_UNSPECIFIED
# include "MemMap.h"                                                                                                    /* PRQA S 5087 */ /* MD_MSR_19.1 */

/* Pointer to Global Configuration */
LIN_LOCAL P2CONST(Lin_ConfigType, LIN_VAR_NOINIT, LIN_PBCFG) Lin_ConfigDataPtr;

# define LIN_STOP_SEC_VAR_NOINIT_UNSPECIFIED
# include "MemMap.h"                                                                                                    /* PRQA S 5087 */ /* MD_MSR_19.1 */

#endif

#if ( LIN_DEV_ERROR_DETECT == STD_ON )
# define LIN_DEV_UNINITVALUE                              ((uint8)0x00u)
# define LIN_DEV_INITVALUE                                ((uint8)0xA5u)

# define LIN_START_SEC_VAR_ZERO_INIT_8BIT
# include "MemMap.h"                                                                                                    /* PRQA S 5087 */ /* MD_MSR_19.1 */

/* Variable Lin_Dev_InitDetect must be initialized after reset for working debug check */
LIN_LOCAL VAR(uint8, LIN_VAR_ZERO_INIT) Lin_Dev_InitDetect = LIN_DEV_UNINITVALUE;
# define LIN_STOP_SEC_VAR_ZERO_INIT_8BIT
# include "MemMap.h"                                                                                                    /* PRQA S 5087 */ /* MD_MSR_19.1 */
#endif

/**********************************************************************************************************************
 *  GLOBAL DATA
 **********************************************************************************************************************/
/* none */

/**********************************************************************************************************************
 *  LOCAL FUNCTION PROTOTYPES
 **********************************************************************************************************************/

#define LIN_START_SEC_CODE
#include "MemMap.h"                                                                                                     /* PRQA S 5087 */ /* MD_MSR_19.1 */

/***********************************************************************************************************************
 *  Lin_CheckIrqWakeupEvent
 **********************************************************************************************************************/
/*! \brief      Checks an wake up event.
 *  \details    If the channel has a EcuM Wakeup Source ID the wake up event are set and EcuM_CheckWakeup() are called.
 *  \param[in]  ChannelConfigIdx Channel index of configuration.
 *  \pre        -
 *  \context    ANY
 **********************************************************************************************************************/
LIN_LOCAL_INLINE FUNC(void, LIN_CODE) Lin_CheckIrqWakeupEvent( Lin_ChannelConfigIdxOfChannelHwType ChannelConfigIdx );

/***********************************************************************************************************************
 *  Lin_SetSleep
 **********************************************************************************************************************/
/*! \brief      Set sleep.
 *  \details    Set the hardware and software state to sleep.
 *  \param[in]  ChannelConfigIdx  Channel index of configuration.
 *  \param[in]  ApiId             Lin Service ID, needed only for some hardware.
 *  \pre        -
 *  \context    ANY
 **********************************************************************************************************************/
LIN_LOCAL_INLINE FUNC(void, LIN_CODE) Lin_SetSleep( Lin_ChannelConfigIdxOfChannelHwType ChannelConfigIdx,
                                                    uint8 ApiId );

/* --- Platform specific local function prototypes() ---------------------------------------------------------------- */

/***********************************************************************************************************************
 *  Lin_SetHardwareWake
 **********************************************************************************************************************/
/*! \brief      Set hardware to operational.
 *  \details    Set the hardware to operational without sending a wake-up-frame. Software state does not change.
 *  \param[in]  ChannelConfigIdx  Channel index of configuration.
 *  \pre        -
 *  \context    ANY
 **********************************************************************************************************************/
LIN_LOCAL_INLINE FUNC(void, LIN_CODE) Lin_SetHardwareWake( Lin_ChannelConfigIdxOfChannelHwType ChannelConfigIdx );

/***********************************************************************************************************************
 *  Lin_CtrlDetermineStatus
 **********************************************************************************************************************/
/*! \brief      Determine the status of LIN hardware.
 *  \details    Reading the hardware status bits and software LIN Controller and return the calculated status.
 *  \param[in]  ChannelBaseAddress: Base address of hardware channel to check
 *  \param[in]  ChannelConfigIdx Channel index of configuration.
 *  \return     See enumeration of Lin_CtrlStatusType.
 *  \pre        -
 *  \context    ANY
 **********************************************************************************************************************/
LIN_LOCAL_INLINE FUNC(Lin_CtrlStatusTyp, LIN_CODE) Lin_CtrlDetermineStatus( Lin_ChannelConfigIdxOfChannelIdType ChannelConfigIdx,
                                                                            Lin_RegisterStruct* const ChannelBaseAddress );

/***********************************************************************************************************************
 *  Lin_TriggerLinController
 **********************************************************************************************************************/
/*! \brief      Software implementation of an Lin Controller.
 *  \details    If frame processing is needed (RX, TX, Sleep) this function must called on every interrupt.
 *  \param[in]  ChannelConfigIdx Channel index of configuration.
 *  \param[in]  CtrlStatus: Return value of Lin_CtrlDetermineStatus() or LIN_CTRL_STATUS_INIT for restart state machine.
 *  \return     See enumeration of Lin_TriggerStatusTyp.
 *  \pre        -
 *  \context    ANY
 **********************************************************************************************************************/
LIN_LOCAL_INLINE FUNC(Lin_TriggerStatusTyp, LIN_CODE) Lin_TriggerLinController( Lin_ChannelConfigIdxOfChannelIdType ChannelConfigIdx,
                                                                                Lin_CtrlStatusTyp CtrlStatus );
/* ------------------------------------------------------------------------------------------------------------------ */

#define LIN_STOP_SEC_CODE
#include "MemMap.h"                                                                                                     /* PRQA S 5087 */ /* MD_MSR_19.1 */

/**********************************************************************************************************************
 *  FUNCTIONS
 **********************************************************************************************************************/

#define LIN_START_SEC_CODE_ISR
#include "MemMap.h"                                                                                                     /* PRQA S 5087 */ /* MD_MSR_19.1 */

/***********************************************************************************************************************
 *  Lin_Interrupt
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 *
 */
FUNC(void, LIN_CODE_ISR) Lin_Interrupt( uint8 ChannelHw )
{
  VAR(Lin_ChannelConfigIdxOfChannelIdType, AUTOMATIC) ChannelConfigIdx;
  VAR(uint8, AUTOMATIC) ErrorId = LIN_E_NO_ERROR;
  P2VAR(Lin_RegisterStruct, AUTOMATIC, LIN_VAR_REGS) ChannelBaseAddress;
  VAR(Lin_CtrlStatusTyp, AUTOMATIC) CtrlStatus;

  /* Runtime Measurement start */
  Lin_Rtm_Start(Lin_Interrupt)

  /* #10 Check hardware channel parameter validity against configuration */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
  if ( Lin_GetSizeOfChannelHw() <= ChannelHw )
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# if( LIN_INVALIDHNDOFCHANNELHW == STD_ON )
  else if ( Lin_IsInvalidHndOfChannelHw( ChannelHw ) )                                                                  /* PRQA S 3325 */ /* MD_MSR_14.1 */
  { /* A gap in the indirection could only occur if a channel not present on selected variant */                        /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# endif
  else
#endif
  {
    ChannelConfigIdx = Lin_GetChannelConfigIdxOfChannelHw( ChannelHw );

/* --- Platform specific implementation of Lin_Interrupt() ---------------------------------------------------------- */
    ChannelBaseAddress = Lin_GetChannelBaseAddressOfChannelConfig( ChannelConfigIdx );

    /* #20 Read hardware status flags to determine hardware status and reset flags */
    CtrlStatus = Lin_CtrlDetermineStatus( ChannelConfigIdx, ChannelBaseAddress );                                       /* SBSW_LIN_PTR_CALL */

    /* #30 Handling current channel state according DSGN-Lin23401 */
    switch( Lin_GetInternalStateOfChannelData( ChannelConfigIdx ) )
    {
      case LIN_ONSLEEP_INTERNALSTATEOFCHANNELDATA:
        Lin_CheckIrqWakeupEvent( ChannelConfigIdx );                                                                    /* PRQA S 3109 */ /* MD_MSR_14.3 */
        break;

      case LIN_ONSLEEP_PENDING_INTERNALSTATEOFCHANNELDATA:
        (void)Lin_TriggerLinController( ChannelConfigIdx, CtrlStatus );
        break;

      case LIN_ONWAKEUP_PENDING_INTERNALSTATEOFCHANNELDATA:
        Lin_SetHardwareWake( ChannelConfigIdx );
        Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONWAKE_INTERNALSTATEOFCHANNELDATA );                   /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
        break;

      case LIN_ONTX_BUSY_INTERNALSTATEOFCHANNELDATA:
      case LIN_ONS2S_BUSY_INTERNALSTATEOFCHANNELDATA:
        switch( Lin_TriggerLinController( ChannelConfigIdx, CtrlStatus ) )
        {
          case LIN_CTRL_DONE: /* TX message successful transmitted */
            Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONTX_OK_INTERNALSTATEOFCHANNELDATA );              /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
            break;

          case LIN_CTRL_RESPONSE_ERROR: /* No successful TX message but header was successful transmitted */
            Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONTX_ERROR_INTERNALSTATEOFCHANNELDATA );           /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
            break;

          case LIN_CTRL_HEADER_ERROR: /* No successful TX message and no header was successful transmitted */
            Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONTX_HEADER_ERROR_INTERNALSTATEOFCHANNELDATA );    /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
            break;

          case LIN_CTRL_BUSY:
          default: /* Software SciCtrl transitions occured  */
          break;
        }
        break;

      case LIN_ONRX_BUSY_INTERNALSTATEOFCHANNELDATA:
        switch( Lin_TriggerLinController( ChannelConfigIdx, CtrlStatus ) )
        {
          case LIN_CTRL_DONE: /* Response successfully received */
            Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONRX_OK_INTERNALSTATEOFCHANNELDATA );              /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
            break;

          case LIN_CTRL_HEADER_ERROR: /* no header was successful transmitted */
            Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONTX_HEADER_ERROR_INTERNALSTATEOFCHANNELDATA );    /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
            break;

          case LIN_CTRL_RESPONSE_ERROR: /* response partly received */
            Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONRX_ERROR_INTERNALSTATEOFCHANNELDATA );           /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
            break;

          case LIN_CTRL_BUSY:
          default: /* Software SciCtrl transitions occured  */
          break;
        }
        break;

      default:
        /* Ignore any interrupts if driver in other state than above */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
        ErrorId = LIN_E_STATE_TRANSITION;
#endif
        break;
    }
/* ------------------------------------------------------------------------------------------------------------------ */
  }

#if ( LIN_DEV_ERROR_REPORT == STD_ON )
  if( ErrorId != LIN_E_NO_ERROR )
  {
    Lin_Det_ReportError( LIN_SID_INTERRUPT_ID, ErrorId );
  }
#else
  LIN_DUMMY_STATEMENT(ErrorId);
#endif

  /* Runtime Measurement stop */
  Lin_Rtm_Stop(Lin_Interrupt)
}                                                                                                                       /* PRQA S 6030, 6080 */ /* MD_MSR_STCYC, MD_MSR_STMIF */

#define LIN_STOP_SEC_CODE_ISR
#include "MemMap.h"                                                                                                     /* PRQA S 5087 */ /* MD_MSR_19.1 */

#define LIN_START_SEC_CODE
#include "MemMap.h"                                                                                                     /* PRQA S 5087 */ /* MD_MSR_19.1 */

/***********************************************************************************************************************
 *  Lin_SendFrame
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 */
FUNC(Std_ReturnType, LIN_CODE) Lin_SendFrame( uint8 Channel,
                                              P2VAR(Lin_PduType, AUTOMATIC, LIN_APPL_VAR) PduInfoPtr )                  /* PRQA S 3673 */ /* MD_LIN_HL_16.7 */
{
  VAR(Lin_ChannelConfigIdxOfChannelIdType, AUTOMATIC) ChannelConfigIdx;
  VAR(Std_ReturnType, AUTOMATIC) RetTmp = E_NOT_OK;
  VAR(uint8, AUTOMATIC) ErrorId = LIN_E_NO_ERROR;
  P2VAR(Lin_DataBufferType, AUTOMATIC, LIN_VAR_REGS) CtrlData;
  VAR(uint8, AUTOMATIC) i;

  /* #10 Check if component is initialized */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
  if ( Lin_Dev_InitDetect != LIN_DEV_INITVALUE )
  {
    ErrorId = LIN_E_UNINIT;
  }
  /* #20 Check PduInfoPtr parameter for NULL pointer */
  else if ( (void*)PduInfoPtr == NULL_PTR )
  {
    ErrorId = LIN_E_PARAM_POINTER;
  }
  /* #30 Check Channel parameter validity against configuration */
  else if ( Lin_GetSizeOfChannelId() <= Channel )
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# if( LIN_INVALIDHNDOFCHANNELID == STD_ON )
  else if ( Lin_IsInvalidHndOfChannelId( Channel ) )                                                                    /* PRQA S 3325 */ /* MD_MSR_14.1 */
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# endif
  else
#endif
  {
    /* Get channel RAM/ROM array index of Channel ID */
    ChannelConfigIdx = Lin_GetChannelConfigIdxOfChannelId( Channel );

    /* #35 Check if data length parameter is in range (1-8 data bytes) */
    if( (PduInfoPtr->Dl == 0) || (PduInfoPtr->Dl > 8)  )
    {
      ErrorId = LIN_E_PARAM_VALUE;
    }
    /* #40 Check if channel state not on sleep */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
    else if( (Lin_GetInternalStateOfChannelData( ChannelConfigIdx ) & 0x0F) == LIN_ONSLEEP_INTERNALSTATEOFCHANNELDATA )
    {
      ErrorId = LIN_E_STATE_TRANSITION;
    }
#endif
    else
    {
      RetTmp = E_OK;

/* --- Platform specific implementation of Lin_SendFrame() ---------------------------------------------------------- */
      CtrlData = &(Lin_GetDataBufferOfChannelData( ChannelConfigIdx ));

      /* #50 Stop any ongoing transmission on channel (reset hardware, clear hardware status flags) */
      /* Due tro hardware limitations, this step cannot be performed */

      /* #60 Set hardware configuration according PDU values */
      CtrlData->Data[0] = 0x00u;                                                                                        /* SBSW_LIN_BUFFER_WRITE */
      CtrlData->Data[1] = 0x55u; /* Sync Field */                                                                       /* SBSW_LIN_BUFFER_WRITE */
      CtrlData->Data[2] = PduInfoPtr->Pid; /* PID */                                                                    /* SBSW_LIN_BUFFER_WRITE */
      CtrlData->Checksum = (uint8)(((PduInfoPtr->Cs) == LIN_ENHANCED_CS) ? PduInfoPtr->Pid : 0 );                       /* SBSW_LIN_BUFFER_WRITE */
      CtrlData->LastIndex = LIN_CTRL_DATA_RESP_INDEX + PduInfoPtr->Dl; /* Set up data length (last index) */            /* SBSW_LIN_BUFFER_WRITE */

      /* #70 Set state according DSGN-Lin23162 */
      switch( PduInfoPtr->Drc )
      {
        case (Lin_FrameResponseType)LIN_MASTER_RESPONSE:
          Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONTX_BUSY_INTERNALSTATEOFCHANNELDATA );              /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */

          /* Setup the Tx data and wrap the frame */
          for( i = 0; i < PduInfoPtr->Dl; i++ )
          {
            /* Store tx data */
            CtrlData->Data[i+LIN_CTRL_DATA_RESP_INDEX] = PduInfoPtr->SduPtr[i];                                         /* SBSW_LIN_BUFFER_WRITE */

            /* Accumulate checksum */
            CtrlData->Checksum = ((CtrlData->Checksum + PduInfoPtr->SduPtr[i]) > 0xFFu) ?                               /* SBSW_LIN_BUFFER_WRITE */
                                 ((CtrlData->Checksum + PduInfoPtr->SduPtr[i]) - 0xFFu) :
                                  (CtrlData->Checksum + PduInfoPtr->SduPtr[i]);
          }
          CtrlData->Data[CtrlData->LastIndex] = (uint8)(CtrlData->Checksum ^ 0xFFu); /* Store checksum */               /* SBSW_LIN_BUFFER_WRITE */
          break;

        case (Lin_FrameResponseType)LIN_SLAVE_RESPONSE:
          Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONRX_BUSY_INTERNALSTATEOFCHANNELDATA );              /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
          break;

        default: /* S2S frame type */
          Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONS2S_BUSY_INTERNALSTATEOFCHANNELDATA );             /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
          CtrlData->LastIndex = LIN_CTRL_DATA_RESP_INDEX - 1; /* set up length (last index) */                          /* SBSW_LIN_BUFFER_WRITE */
          break;
      }

      /* #80 Set hardware to start transmission of the LIN frame (including configure intern interrupt flags) */
      (void)Lin_TriggerLinController( ChannelConfigIdx, LIN_CTRL_STATUS_INIT );
/* ------------------------------------------------------------------------------------------------------------------ */
    }
  }
#if ( LIN_DEV_ERROR_REPORT == STD_ON )
  if( ErrorId != LIN_E_NO_ERROR )
  {
    Lin_Det_ReportError( LIN_SID_SENDFRAME_ID, ErrorId );
  }
#else
  LIN_DUMMY_STATEMENT(ErrorId);
#endif

  LIN_DUMMY_STATEMENT(Channel);

  return(RetTmp);
}                                                                                                                       /* PRQA S 6030, 6080 */ /* MD_MSR_STCYC, MD_MSR_STMIF */

/***********************************************************************************************************************
 *  Lin_GetStatus
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 */
FUNC(Lin_StatusType, LIN_CODE) Lin_GetStatus( uint8 Channel,
                                              P2VAR(Lin_u8PtrType, AUTOMATIC, LIN_APPL_VAR) Lin_SduPtr )
{
  VAR(Lin_ChannelConfigIdxOfChannelIdType, AUTOMATIC) ChannelConfigIdx;
  VAR(Lin_StatusType, AUTOMATIC) RetTmp = LIN_NOT_OK;
  VAR(uint8, AUTOMATIC) ErrorId = LIN_E_NO_ERROR;
  P2VAR(Lin_RegisterStruct, AUTOMATIC, LIN_VAR_REGS) ChannelBaseAddress;
  P2VAR(Lin_DataBufferType, AUTOMATIC, LIN_VAR_REGS) CtrlData;
  /* #10 Check if component is initialized */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
  if ( Lin_Dev_InitDetect != LIN_DEV_INITVALUE )
  {
    ErrorId = LIN_E_UNINIT;
  }
  /* #20 Check Lin_SduPtr parameter for NULL pointer */
  else if ( (void*)Lin_SduPtr == NULL_PTR )
  {
    ErrorId = LIN_E_PARAM_POINTER;
  }
  /* #30 Check Channel parameter validity against configuration */
  else if ( Lin_GetSizeOfChannelId() <= Channel )
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# if( LIN_INVALIDHNDOFCHANNELID == STD_ON )
  else if ( Lin_IsInvalidHndOfChannelId( Channel ) )                                                                    /* PRQA S 3325 */ /* MD_MSR_14.1 */
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# endif
  else
#endif
  {
    ChannelConfigIdx = Lin_GetChannelConfigIdxOfChannelId( Channel );
/* --- Platform specific implementation of Lin_GetStatus() ---------------------------------------------------------- */
    /* #40 Handle hardware specific behaviour */
    ChannelBaseAddress = Lin_GetChannelBaseAddressOfChannelConfig( ChannelConfigIdx );
    CtrlData = &(Lin_GetDataBufferOfChannelData( ChannelConfigIdx ));

    switch( Lin_GetInternalStateOfChannelData( ChannelConfigIdx ) )
    {
      case LIN_ONSLEEP_PENDING_INTERNALSTATEOFCHANNELDATA:
        /* Set Sleep on frame error or frame done */
        Lin_SetSleep( ChannelConfigIdx, LIN_SID_GETSTATUS_ID );
        break;

      case LIN_ONWAKEUP_PENDING_INTERNALSTATEOFCHANNELDATA:
        Lin_SetHardwareWake( ChannelConfigIdx );
        Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONWAKE_INTERNALSTATEOFCHANNELDATA );                   /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
        break;

      case LIN_ONRX_BUSY_INTERNALSTATEOFCHANNELDATA:
        if( CtrlData->Pos == LIN_CTRL_DATA_RESP_INDEX )
        {
          /* No response case */
          ChannelBaseAddress->lCtrl = CTRL_DISABLE; /* stop receiving */                                                /* SBSW_LIN_PTR_HW */
          Lin_SetInternalStateOfChannelData(ChannelConfigIdx, LIN_ONRX_NO_RESPONSE_INTERNALSTATEOFCHANNELDATA);         /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
        }
        break;

        case LIN_ONRX_OK_INTERNALSTATEOFCHANNELDATA:
        *Lin_SduPtr = &(Lin_GetDataBufferOfChannelData( ChannelConfigIdx ).Data[LIN_CTRL_DATA_RESP_INDEX]);             /* SBSW_LIN_PTR */
        break;
        
      default:
        break;
    }

    RetTmp = (Lin_StatusType)(Lin_GetInternalStateOfChannelData( ChannelConfigIdx ) & 0x0F);
/* ------------------------------------------------------------------------------------------------------------------ */
  }

#if ( LIN_DEV_ERROR_REPORT == STD_ON )
  if( ErrorId != LIN_E_NO_ERROR )
  {
    Lin_Det_ReportError( LIN_SID_GETSTATUS_ID, ErrorId );
  }
#else
  LIN_DUMMY_STATEMENT(ErrorId);
#endif

  LIN_DUMMY_STATEMENT(Channel);

  return(RetTmp);
}                                                                                                                       /* PRQA S 6030, 6080 */ /* MD_MSR_STCYC, MD_MSR_STMIF */

/***********************************************************************************************************************
 *  Lin_CheckWakeup
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 *
 *
 *
 */
FUNC(Std_ReturnType, LIN_CODE) Lin_CheckWakeup( uint8 Channel )
{
#if( LIN_LEAST_ONE_CHANNEL_WAKEUP_SUPPORT_ENABLED == STD_ON )

  VAR(Lin_ChannelConfigIdxOfChannelIdType, AUTOMATIC) ChannelConfigIdx;
  VAR(Std_ReturnType, AUTOMATIC) RetTmp = E_NOT_OK;
  VAR(uint8, AUTOMATIC) ErrorId = LIN_E_NO_ERROR;
  /* #10 Check if component is initialized */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
  if ( Lin_Dev_InitDetect != LIN_DEV_INITVALUE )
  {
    ErrorId = LIN_E_UNINIT;
  }
  /* #20 Check Channel parameter validity against configuration */
  else if ( Lin_GetSizeOfChannelId() <= Channel )
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# if( LIN_INVALIDHNDOFCHANNELID == STD_ON )
  else if ( Lin_IsInvalidHndOfChannelId( Channel ) )                                                                    /* PRQA S 3325 */ /* MD_MSR_14.1 */
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# endif
  else
#endif
  {
    RetTmp = E_OK;
    ChannelConfigIdx = Lin_GetChannelConfigIdxOfChannelId( Channel );

    /* #30 Check if a wakeup event occurred */
    if ( Lin_GetInternalStateOfChannelData( ChannelConfigIdx ) == LIN_ONWAKEUP_EXTERNAL_INTERNALSTATEOFCHANNELDATA )
    {
      /* #40 Set channel state to operational (according DSGN-Lin22334) */
      Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONSLEEP_INTERNALSTATEOFCHANNELDATA );                    /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */

      /* #50 Inform EcuM and LinIf about wakeup */
#if 0
      EcuM_SetWakeupEvent( Lin_GetEcuMWakeupSourceOfChannelConfig( ChannelConfigIdx ) );
      LinIf_WakeupConfirmation( Lin_GetEcuMWakeupSourceOfChannelConfig( ChannelConfigIdx ) );
#endif

    }
  }

#if ( LIN_DEV_ERROR_REPORT == STD_ON )
  if( ErrorId != LIN_E_NO_ERROR )
  {
    Lin_Det_ReportError( LIN_SID_CHECKWAKEUP_ID, ErrorId );
  }
#else
  LIN_DUMMY_STATEMENT(ErrorId);
#endif

  LIN_DUMMY_STATEMENT(Channel);

  return(RetTmp);
#else
  return E_OK;
#endif
}

/***********************************************************************************************************************
 *  Lin_Wakeup
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 *
 *
 *
 */
FUNC(Std_ReturnType, LIN_CODE) Lin_Wakeup( uint8 Channel )
{
  VAR(Lin_ChannelConfigIdxOfChannelIdType, AUTOMATIC) ChannelConfigIdx;
  VAR(Std_ReturnType, AUTOMATIC) RetTmp = E_NOT_OK;
  VAR(uint8, AUTOMATIC) ErrorId = LIN_E_NO_ERROR;
  P2VAR(Lin_RegisterStruct, AUTOMATIC, LIN_VAR_REGS) ChannelBaseAddress;

  /* #10 Check if component is initialized */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
  if ( Lin_Dev_InitDetect != LIN_DEV_INITVALUE )
  {
    ErrorId = LIN_E_UNINIT;
  }
  /* #20 Check Channel parameter validity against configuration */
  else if ( Lin_GetSizeOfChannelId() <= Channel )
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# if( LIN_INVALIDHNDOFCHANNELID == STD_ON )
  else if ( Lin_IsInvalidHndOfChannelId( Channel ) )                                                                    /* PRQA S 3325 */ /* MD_MSR_14.1 */
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# endif
  else
#endif
  {
    ChannelConfigIdx = Lin_GetChannelConfigIdxOfChannelId( Channel );

    /* #30 Check if channel state on sleep */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
    if( (Lin_GetInternalStateOfChannelData( ChannelConfigIdx ) & 0x0F) != LIN_ONSLEEP_INTERNALSTATEOFCHANNELDATA )
    {
      ErrorId = LIN_E_STATE_TRANSITION;
    }
    else
#endif
    {
      RetTmp = E_OK;

      /* #40 Set channel state to wakeup pending (according DSGN-Lin22334) */
      Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONWAKEUP_PENDING_INTERNALSTATEOFCHANNELDATA );           /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
/* --- Platform specific implementation of Lin_Wakeup() ------------------------------------------------------------- */
      /* #50 Set hardware to operational and transmit a wakeup frame (including configure intern interrupt flags) */
      ChannelBaseAddress = Lin_GetChannelBaseAddressOfChannelConfig( ChannelConfigIdx );
      /* Send 0xF0 byte (as wakeup) */
      ChannelBaseAddress->lCtrl = CTRL_ENABLE;                                                                          /* SBSW_LIN_PTR_HW */
      ChannelBaseAddress->lData = (uint32) (0xE0);                                                                      /* SBSW_LIN_PTR_HW */
/* ------------------------------------------------------------------------------------------------------------------ */
    }
  }

#if ( LIN_DEV_ERROR_REPORT == STD_ON )
  if( ErrorId != LIN_E_NO_ERROR )
  {
    Lin_Det_ReportError( LIN_SID_WAKEUP_ID, ErrorId );
  }
#else
  LIN_DUMMY_STATEMENT(ErrorId);
#endif

  LIN_DUMMY_STATEMENT(Channel);

  return(RetTmp);
}

/***********************************************************************************************************************
 *  Lin_GoToSleep
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 *
 *
 */
FUNC(Std_ReturnType, LIN_CODE) Lin_GoToSleep( uint8 Channel )
{
  VAR(Lin_ChannelConfigIdxOfChannelIdType, AUTOMATIC) ChannelConfigIdx;
  VAR(Std_ReturnType, AUTOMATIC) RetTmp = E_NOT_OK;
  VAR(uint8, AUTOMATIC) ErrorId = LIN_E_NO_ERROR;
  VAR(Lin_PduType, AUTOMATIC) PduTmp;
  VAR(uint8, AUTOMATIC) DataTmp[8];

  /* #10 Check if component is initialized */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
  if ( Lin_Dev_InitDetect != LIN_DEV_INITVALUE )
  {
    ErrorId = LIN_E_UNINIT;
  }
  /* #20 Check Channel parameter validity against configuration */
  else if ( Lin_GetSizeOfChannelId() <= Channel )
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# if( LIN_INVALIDHNDOFCHANNELID == STD_ON )
  else if ( Lin_IsInvalidHndOfChannelId( Channel ) )                                                                    /* PRQA S 3325 */ /* MD_MSR_14.1 */
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# endif
  else
#endif
  {
    ChannelConfigIdx = Lin_GetChannelConfigIdxOfChannelId( Channel );

    /* #30 Set-up and transmit a go-to-sleep frame */
    PduTmp.Cs        = LIN_CLASSIC_CS;
    PduTmp.Dl        = 8;
    PduTmp.Drc       = LIN_MASTER_RESPONSE;
    PduTmp.Pid       = 0x3Cu;
    PduTmp.SduPtr    = DataTmp;
    PduTmp.SduPtr[0] = 0x00u;                                                                                           /* SBSW_LIN_BUFFER_WRITE */
    PduTmp.SduPtr[1] = 0xFFu;                                                                                           /* SBSW_LIN_BUFFER_WRITE */
    PduTmp.SduPtr[2] = 0xFFu;                                                                                           /* SBSW_LIN_BUFFER_WRITE */
    PduTmp.SduPtr[3] = 0xFFu;                                                                                           /* SBSW_LIN_BUFFER_WRITE */
    PduTmp.SduPtr[4] = 0xFFu;                                                                                           /* SBSW_LIN_BUFFER_WRITE */
    PduTmp.SduPtr[5] = 0xFFu;                                                                                           /* SBSW_LIN_BUFFER_WRITE */
    PduTmp.SduPtr[6] = 0xFFu;                                                                                           /* SBSW_LIN_BUFFER_WRITE */
    PduTmp.SduPtr[7] = 0xFFu;                                                                                           /* SBSW_LIN_BUFFER_WRITE */

    RetTmp = Lin_SendFrame( Channel, &PduTmp );                                                                         /* SBSW_LIN_PTR_CALL */

    /* #40 Set channel state to sleep pending (according DSGN-Lin22334) */
    Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONSLEEP_PENDING_INTERNALSTATEOFCHANNELDATA );              /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
  }

#if ( LIN_DEV_ERROR_REPORT == STD_ON )
  if( ErrorId != LIN_E_NO_ERROR )
  {
    Lin_Det_ReportError( LIN_SID_GOTOSLEEP_ID, ErrorId );
  }
#else
  LIN_DUMMY_STATEMENT(ErrorId);
#endif

  LIN_DUMMY_STATEMENT(Channel);

  return(RetTmp);
}

/***********************************************************************************************************************
 *  Lin_GoToSleepInternal
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 *
 */
FUNC(Std_ReturnType, LIN_CODE) Lin_GoToSleepInternal( uint8 Channel )
{
  VAR(Lin_ChannelConfigIdxOfChannelIdType, AUTOMATIC) ChannelConfigIdx;
  VAR(Std_ReturnType, AUTOMATIC) RetTmp = E_NOT_OK;
  VAR(uint8, AUTOMATIC) ErrorId = LIN_E_NO_ERROR;

  /* #10 Check if component is initialized */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
  if ( Lin_Dev_InitDetect != LIN_DEV_INITVALUE )
  {
    ErrorId = LIN_E_UNINIT;
  }
  /* #20 Check Channel parameter validity against configuration */
  else if ( Lin_GetSizeOfChannelId() <= Channel )
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# if( LIN_INVALIDHNDOFCHANNELID == STD_ON )
  else if ( Lin_IsInvalidHndOfChannelId( Channel ) )                                                                    /* PRQA S 3325 */ /* MD_MSR_14.1 */
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# endif
  else
#endif
  {
    RetTmp = E_OK;
    ChannelConfigIdx = Lin_GetChannelConfigIdxOfChannelId( Channel );
    /* #30 Set hardware and software state to sleep */
    Lin_SetSleep( ChannelConfigIdx, LIN_SID_GOTOSLEEPINTERNAL_ID );
  }

#if ( LIN_DEV_ERROR_REPORT == STD_ON )
  if( ErrorId != LIN_E_NO_ERROR )
  {
    Lin_Det_ReportError( LIN_SID_GOTOSLEEPINTERNAL_ID, ErrorId );
  }
#else
  LIN_DUMMY_STATEMENT(ErrorId);
#endif

  return(RetTmp);
}

/***********************************************************************************************************************
 *  Lin_WakeupInternal
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 *
 *
 *
 */
FUNC(Std_ReturnType, LIN_CODE) Lin_WakeupInternal( uint8 Channel )
{
  VAR(Lin_ChannelConfigIdxOfChannelIdType, AUTOMATIC) ChannelConfigIdx;
  VAR(Std_ReturnType, AUTOMATIC) RetTmp = E_NOT_OK;
  VAR(uint8, AUTOMATIC) ErrorId = LIN_E_NO_ERROR;

  /* #10 Check if component is initialized */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
  if ( Lin_Dev_InitDetect != LIN_DEV_INITVALUE )
  {
    ErrorId = LIN_E_UNINIT;
  }
  /* #20 Check Channel parameter validity against configuration */
  else if ( Lin_GetSizeOfChannelId() <= Channel )
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# if( LIN_INVALIDHNDOFCHANNELID == STD_ON )
  else if ( Lin_IsInvalidHndOfChannelId( Channel ) )                                                                    /* PRQA S 3325 */ /* MD_MSR_14.1 */
  {                                                                                                                     /* PRQA S 3201 */ /* MD_MSR_14.1 */
    ErrorId = LIN_E_INVALID_CHANNEL;
  }
# endif
  else
#endif
  {
    ChannelConfigIdx = Lin_GetChannelConfigIdxOfChannelId( Channel );
    /* #30 Check if channel state on sleep */
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
    if( (Lin_GetInternalStateOfChannelData( ChannelConfigIdx ) & 0x0F) != LIN_ONSLEEP_INTERNALSTATEOFCHANNELDATA )
    {
      ErrorId = LIN_E_STATE_TRANSITION;
    }
    else
#endif
    {
      RetTmp = E_OK;
      /* #40 Set channel state to operational (according DSGN-Lin22334) */
      Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONWAKE_INTERNALSTATEOFCHANNELDATA );                     /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
/* --- Platform specific implementation of Lin_WakeupInternal() ---------------------------------------------------- */
      /* #50 Set hardware to operational mode (without transmit a wakeup frame) */
      Lin_SetHardwareWake( ChannelConfigIdx );
/* ------------------------------------------------------------------------------------------------------------------ */

    }
  }
#if ( LIN_DEV_ERROR_REPORT == STD_ON )
  if( ErrorId != LIN_E_NO_ERROR )
  {
    Lin_Det_ReportError( LIN_SID_WAKEUPINTERNAL_ID, ErrorId );
  }
#else
  LIN_DUMMY_STATEMENT(ErrorId);
#endif

  LIN_DUMMY_STATEMENT(Channel);

  return(RetTmp);
}

#if ( LIN_VERSION_INFO_API == STD_ON )
/***********************************************************************************************************************
 *  Lin_GetVersionInfo
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 */
FUNC(void, LIN_CODE) Lin_GetVersionInfo( P2VAR(Std_VersionInfoType, AUTOMATIC, LIN_APPL_VAR) versioninfo )
{
  VAR(uint8, AUTOMATIC) ErrorId = LIN_E_NO_ERROR;

# if ( LIN_DEV_ERROR_DETECT == STD_ON )
  /* #10 Check versioninfo for NULL pointer */
  if ( versioninfo == (P2VAR(Std_VersionInfoType, AUTOMATIC, LIN_APPL_VAR))NULL_PTR )
  {
    ErrorId = LIN_E_PARAM_POINTER;
  }
  else
# endif
  {
    /* #20 Set versioninfo with corresponding macros from component header */
    versioninfo->vendorID           = LIN_VENDOR_ID;                                                                    /* SBSW_LIN_PTR */
    versioninfo->moduleID           = LIN_MODULE_ID;                                                                    /* SBSW_LIN_PTR */
    versioninfo->sw_major_version   = LIN_SW_MAJOR_VERSION;                                                             /* SBSW_LIN_PTR */
    versioninfo->sw_minor_version   = LIN_SW_MINOR_VERSION;                                                             /* SBSW_LIN_PTR */
    versioninfo->sw_patch_version   = LIN_SW_PATCH_VERSION;                                                             /* SBSW_LIN_PTR */
  }

#if ( LIN_DEV_ERROR_REPORT == STD_ON )
  if( ErrorId != LIN_E_NO_ERROR )
  {
    Lin_Det_ReportError( LIN_SID_GETVERSIONINFO_ID, ErrorId );
  }
#else
  LIN_DUMMY_STATEMENT(ErrorId);
#endif
}
#endif /* LIN_VERSION_INFO_API == STD_ON */

/***********************************************************************************************************************
 *  Lin_InitMemory
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 */
FUNC(void, LIN_CODE) Lin_InitMemory( void )
{
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
  /* #10 Set state to uninitialized (according DSGN-Lin22334) */
  Lin_Dev_InitDetect = LIN_DEV_UNINITVALUE;
#endif
}

/***********************************************************************************************************************
 *  Lin_Init
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 */
FUNC(void, LIN_CODE) Lin_Init( P2CONST(Lin_ConfigType, AUTOMATIC, LIN_PBCFG) Config )
{
  VAR(Lin_ChannelConfigIdxOfChannelIdType, AUTOMATIC) ChannelConfigIdx;
  VAR(uint8, AUTOMATIC) ErrorId = LIN_E_NO_ERROR;
  P2VAR(Lin_RegisterStruct, AUTOMATIC, LIN_VAR_REGS) ChannelBaseAddress;

 /* Runtime Measurement start */
  Lin_Rtm_Start(Lin_Init)

#if ( LIN_DEV_ERROR_DETECT == STD_ON )
  /* #10 Check if component is uninitialized */
  if ( Lin_Dev_InitDetect == LIN_DEV_INITVALUE )
  {
    ErrorId = LIN_E_STATE_TRANSITION;
  }
  else
#endif
  {

#if (LIN_USE_INIT_POINTER == STD_ON)
    /* #20 Check Config parameter for NULL pointer */
    if ( Config == NULL_PTR )
    {
# if ( LIN_DEV_ERROR_DETECT == STD_ON )
      ErrorId = LIN_E_INVALID_POINTER;
# endif

# if( LIN_USE_ECUM_BSW_ERROR_HOOK == STD_ON )
      EcuM_BswErrorHook((uint16) LIN_MODULE_ID, ECUM_BSWERROR_NULLPTR);
# endif
    }
    else
#endif
    {

#if (LIN_USE_INIT_POINTER == STD_ON)
      Lin_ConfigDataPtr = Config;
#else
      LIN_DUMMY_STATEMENT( Config );
#endif

#if( LIN_USE_ECUM_BSW_ERROR_HOOK == STD_ON )
      /* #30 Check Generator compatibility version */
      if (Lin_GetHLGeneratorCompatibilityVersion() != (uint16) LIN_HL_GENERATORMSR_COMPATIBILITY_VERSION)
      {
        EcuM_BswErrorHook((uint16) LIN_MODULE_ID, ECUM_BSWERROR_COMPATIBILITYVERSION);
      }
      else if (Lin_GetLLGeneratorCompatibilityVersion() != (uint16) LIN_LL_GENERATORMSR_COMPATIBILITY_VERSION)
      {
        EcuM_BswErrorHook((uint16) LIN_MODULE_ID, ECUM_BSWERROR_COMPATIBILITYVERSION);
      }
      /* #40 Check version and magic number */
      else if (Lin_GetFinalMagicNumber() != LIN_FINAL_MAGIC_NUMBER)
      {
        EcuM_BswErrorHook((uint16) LIN_MODULE_ID, ECUM_BSWERROR_MAGICNUMBER);
      }
      else
#endif
      {
#if ( LIN_DEV_ERROR_DETECT == STD_ON )
        /* #50 Set state to initialized (according DSGN-Lin22334) */
        Lin_Dev_InitDetect = LIN_DEV_INITVALUE;
#endif

/* --- Platform specific implementation of Lin_Init() --------------------------------------------------------------- */
        /* #60 Set channel independent hardware configuration (if applicable) */

/* ------------------------------------------------------------------------------------------------------------------ */

        /* #70 Loop over all configured hardware channels */
        for (ChannelConfigIdx = 0x00u; ChannelConfigIdx < Lin_GetSizeOfChannelConfig(); ChannelConfigIdx++)
        {
          /* #80 Set channel state to operational (according DSGN-Lin22334) */
          Lin_SetInternalStateOfChannelData(  ChannelConfigIdx, LIN_ONWAKE_INTERNALSTATEOFCHANNELDATA );                /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
/* --- Platform specific implementation of Lin_Init() - Channel loop - ---------------------------------------------- */
          /* #90 Set channel dependent hardware configuration (baud rate, break field length, ...) */
          ChannelBaseAddress = Lin_GetChannelBaseAddressOfChannelConfig( ChannelConfigIdx );

          /* Configure UART
           * Set baudrate and oversampling x16
           * Set SynchBreak length to 13
           * Enable transmitter and receiver */
          //ChannelBaseAddress->lGlobal = 0x00000002u;     /* reset */                                                    /* SBSW_LIN_PTR_HW */
          ChannelBaseAddress->lGlobal = 0x00000000u;                                                                    /* SBSW_LIN_PTR_HW */
          ChannelBaseAddress->lBaud = (BAUD_OSRx16 | BAUD_LBKDIE | Lin_GetSBROfChannelConfig(ChannelConfigIdx));        /* SBSW_LIN_PTR_HW */
          ChannelBaseAddress->lStat = STAT_BRK13;                                                                       /* SBSW_LIN_PTR_HW */
          ChannelBaseAddress->lCtrl = CTRL_DISABLE;                                                                     /* SBSW_LIN_PTR_HW */
/* ------------------------------------------------------------------------------------------------------------------ */
        }
      }
    }
  }

#if ( LIN_DEV_ERROR_REPORT == STD_ON )
  if( ErrorId != LIN_E_NO_ERROR )
  {
    Lin_Det_ReportError( LIN_SID_INIT_ID, ErrorId );
  }
#else
  LIN_DUMMY_STATEMENT(ErrorId);
#endif

  /* Runtime Measurement stop */
  Lin_Rtm_Stop(Lin_Init)
}                                                                                                                       /* PRQA S 6080 */ /* MD_MSR_STMIF */

/***********************************************************************************************************************
 *  Lin_CheckIrqWakeupEvent
 **********************************************************************************************************************/
 /*!
 * Internal comment removed.
 *
 *
 *
 *
 */
LIN_LOCAL_INLINE FUNC(void, LIN_CODE) Lin_CheckIrqWakeupEvent( Lin_ChannelConfigIdxOfChannelHwType ChannelConfigIdx )
{
  /* #10 If channel has a EcuM Wakeup Source ID */
#if( LIN_LEAST_ONE_CHANNEL_WAKEUP_SUPPORT_ENABLED == STD_ON )
# if( LIN_LEAST_ONE_CHANNEL_WAKEUP_SUPPORT_DISABLED == STD_ON )                                                         /* COV_LIN_DERIVATIVE */
  if ( Lin_GetEcuMWakeupSourceOfChannelConfig( ChannelConfigIdx ) != 0 )
# endif
  {
    /* #20 Set channel state to external wakeup pending (according DSGN-Lin22334) */
    Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONWAKEUP_EXTERNAL_INTERNALSTATEOFCHANNELDATA );            /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
    /* #30 Call EcuM_CheckWakeup() to inform EcuM about wakeup event */
#if 0
    EcuM_CheckWakeup( Lin_GetEcuMWakeupSourceOfChannelConfig( ChannelConfigIdx ) );
#endif
  }
#endif
}

/***********************************************************************************************************************
 *  Lin_SetSleep
 **********************************************************************************************************************/
 /*!
 * Internal comment removed.
 *
 *
 *
 */
LIN_LOCAL_INLINE FUNC(void, LIN_CODE) Lin_SetSleep ( Lin_ChannelConfigIdxOfChannelHwType ChannelConfigIdx,
                                                     uint8 ApiId /* needed only for some hardware */ )
{
/* --- Platform specific implementation of Lin_SetSleep() ----------------------------------------------------------- */
  /* #10 Set hardware to sleep and enable hardware detection of wakeup pulse (over interrupt) */
  P2VAR(Lin_RegisterStruct, AUTOMATIC, LIN_VAR_REGS) ChannelBaseAddress = Lin_GetChannelBaseAddressOfChannelConfig( ChannelConfigIdx );
  P2VAR(Lin_DataBufferType, AUTOMATIC, LIN_VAR_REGS) CtrlData = &(Lin_GetDataBufferOfChannelData( ChannelConfigIdx ));

  /* Disable mute mode
   * Disable Break interrupts
   * Disable receiver interrupts */
  ChannelBaseAddress->lStat = 0;                                                                                        /* SBSW_LIN_PTR_HW */
  ChannelBaseAddress->lCtrl = CTRL_SLEEP;                                                                               /* SBSW_LIN_PTR_HW */
  
  LIN_DUMMY_STATEMENT( ApiId );
/* ------------------------------------------------------------------------------------------------------------------ */

  /* #20 Set channel state to sleep (according DSGN-Lin22334) */
  Lin_SetInternalStateOfChannelData( ChannelConfigIdx, LIN_ONSLEEP_INTERNALSTATEOFCHANNELDATA );                        /* SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID */
}

/* --- Platform specific implementation of internal functions ------------------------------------------------------- */
/***********************************************************************************************************************
 *  Lin_SetHardwareWake
 **********************************************************************************************************************/
 /*!
 * Internal comment removed.
 *
 *
 */
LIN_LOCAL_INLINE FUNC(void, LIN_CODE) Lin_SetHardwareWake( Lin_ChannelConfigIdxOfChannelHwType ChannelConfigIdx )
{
  /* #10 Set hardware to operational (disable detection of wakeup pulse) */
  P2VAR(Lin_RegisterStruct, AUTOMATIC, LIN_VAR_REGS) ChannelBaseAddress = Lin_GetChannelBaseAddressOfChannelConfig( ChannelConfigIdx );
  P2VAR(Lin_DataBufferType, AUTOMATIC, LIN_VAR_REGS) CtrlData = &(Lin_GetDataBufferOfChannelData( ChannelConfigIdx ));

  /* Disable receiver interrupts
   * Disable RX Edge interrupt */
  ChannelBaseAddress->lCtrl = CTRL_DISABLE;                                                                             /* SBSW_LIN_PTR_HW */
}

/***********************************************************************************************************************
 *  Lin_CtrlDetermineStatus
 **********************************************************************************************************************/
/*!
 * Internal comment removed.
 *
 *
 *
 */
LIN_LOCAL_INLINE FUNC(Lin_CtrlStatusTyp, LIN_CODE) Lin_CtrlDetermineStatus( Lin_ChannelConfigIdxOfChannelIdType ChannelConfigIdx,
                                                                            Lin_RegisterStruct* const ChannelBaseAddress )
{
  VAR(uint32, TYPEDEF) InterruptStatus;
  VAR(Lin_CtrlStatusTyp, TYPEDEF) RetTmp = LIN_CTRL_STATUS_ERROR;
  P2VAR(Lin_DataBufferType, AUTOMATIC, LIN_VAR_REGS) CtrlData = &(Lin_GetDataBufferOfChannelData( ChannelConfigIdx ));

  /* #10 Read and reset hardware status flags */
  InterruptStatus = ChannelBaseAddress->lStat;
  ChannelBaseAddress->lStat = InterruptStatus;                                                                          /* SBSW_LIN_PTR_HW */

  if((InterruptStatus & STAT_RDRF) != 0x00000000u)
  {
    CtrlData->RxByte = (uint8)(ChannelBaseAddress->lData & 0x000000FFu );                                               /* SBSW_LIN_BUFFER_WRITE */
  }

  /* #20 Determine and return hardware status */
  if ((CtrlData->Pos == 0) && ((InterruptStatus & STAT_LBKDIF) != 0x00000000u))
  {
    /* SynchBreak sucessful */
    RetTmp = LIN_CTRL_STATUS_BYTE_DONE;
  }
  else if((InterruptStatus & STAT_VALID_BYTE) == STAT_RDRF)
  {
    /* Error-Free Byte reception */
    if((Lin_GetInternalStateOfChannelData(ChannelConfigIdx) == LIN_ONRX_BUSY_INTERNALSTATEOFCHANNELDATA) &&
       (CtrlData->Pos >= LIN_CTRL_DATA_RESP_INDEX))
    {
      /* RX byte done */
      RetTmp = LIN_CTRL_STATUS_BYTE_DONE;
    }
    else if (CtrlData->Data[CtrlData->Pos] == CtrlData->RxByte)
    {
      /* TX byte done */
      RetTmp = LIN_CTRL_STATUS_BYTE_DONE;
    }
    else
    {
      /* Bit disturbance during monitoring */
      RetTmp = LIN_CTRL_STATUS_ERROR;
    }
  }
  else
  {
    /* Error occured */
    RetTmp = LIN_CTRL_STATUS_ERROR;
  }

  return RetTmp;
}

/***********************************************************************************************************************
 *  Lin_TriggerLinController
 **********************************************************************************************************************/
 /*!
 * Internal comment removed.
 *
 *
 */
LIN_LOCAL_INLINE FUNC(Lin_TriggerStatusTyp, LIN_CODE) Lin_TriggerLinController( Lin_ChannelConfigIdxOfChannelIdType ChannelConfigIdx,
                                                                                Lin_CtrlStatusTyp CtrlStatus )
{
  P2VAR(Lin_RegisterStruct, AUTOMATIC, LIN_VAR_REGS) ChannelBaseAddress;
  P2VAR(Lin_DataBufferType, AUTOMATIC, LIN_VAR_REGS) CtrlData;
  VAR(Lin_TriggerStatusTyp, AUTOMATIC) RetTmp = LIN_CTRL_BUSY;

  ChannelBaseAddress = Lin_GetChannelBaseAddressOfChannelConfig( ChannelConfigIdx );
  CtrlData           = &(Lin_GetDataBufferOfChannelData( ChannelConfigIdx ));

  /* #10 Handle frame byte position according DSGN-Lin23162 and DSGN-Lin22334 */
  /* --- Status "Inital" -------------------------------------------------------------------------------------------- */
  if( CtrlStatus == LIN_CTRL_STATUS_INIT )
  {
    /* Transition to "Send break field" --> DSGN-LinCon1821
     * Set position
     * Set mute mode
     * Disable RX interrupt
     * Enable LIN break detection
     * Send SynchBreak ans thus start frame */
    CtrlData->Pos = 0;                                                                                                  /* SBSW_LIN_BUFFER_WRITE */                                                                                          /* SBSW_LIN_BUFFER_WRITE */
    ChannelBaseAddress->lStat = STAT_BRK13 | STAT_LBKDE;                                                                /* SBSW_LIN_PTR_HW */
    ChannelBaseAddress->lCtrl = CTRL_ENABLE | CTRL_M;     /* 9 bit for 14Tbit break */                                  /* SBSW_LIN_PTR_HW */
    /* A current hardware limitation prevents from using the regular SBK bit to send the sync Break.
     * This workaround was proposed to us by NXP, there is no official errata at the moment */
    ChannelBaseAddress->lData = 0x00002000u;                                                                            /* SBSW_LIN_PTR_HW */
  }
  /* --- Status "Send break field" ---------------------------------------------------------------------------------- */
  else if( CtrlData->Pos == 0 )
  {
    if(CtrlStatus == LIN_CTRL_STATUS_BYTE_DONE)
    {
      /* Transition to "Send byte" --> DSGN-LinCon1822
       * Set position
       * Clear mute mode
       * Enable RX interrupt
       * Disable LIN break detection
       * Send next byte */
      CtrlData->Pos = 1;                                                                                                /* SBSW_LIN_BUFFER_WRITE */
      ChannelBaseAddress->lCtrl = CTRL_ENABLE;  /* 8 bit */                                                             /* SBSW_LIN_PTR_HW */
      ChannelBaseAddress->lStat = STAT_BRK13; /* disable break detection */                                             /* SBSW_LIN_PTR_HW */
      ChannelBaseAddress->lData = (uint32) (CtrlData->Data[CtrlData->Pos]);                                             /* SBSW_LIN_PTR_HW */
    }
    else
    {
      /* Ignore unexpected byte interrupts: these might be caused if transmission was ongoing when the synch break was sent */
    }
  }
  /* --- Status "Send byte" ----------------------------------------------------------------------------------------- */
  else if( (CtrlData->Pos < LIN_CTRL_DATA_RESP_INDEX) ||
           (Lin_GetInternalStateOfChannelData( ChannelConfigIdx ) != LIN_ONRX_BUSY_INTERNALSTATEOFCHANNELDATA) )
  {
    /* Transition to "Receive byte" --> DSGN-LinCon1823 */
    if( (CtrlStatus == LIN_CTRL_STATUS_BYTE_DONE) &&
        (Lin_GetInternalStateOfChannelData( ChannelConfigIdx ) == LIN_ONRX_BUSY_INTERNALSTATEOFCHANNELDATA ) &&
        (CtrlData->Pos >= (LIN_CTRL_DATA_RESP_INDEX - 1)) )
    {
      CtrlData->Pos++;                                                                                                  /* SBSW_LIN_BUFFER_WRITE */
    }
    else if( (CtrlStatus == LIN_CTRL_STATUS_BYTE_DONE)  &&
             (CtrlData->Pos < CtrlData->LastIndex) )
    {
      /* Transition to "Send byte" --> DSGN-LinCon1827 */
      CtrlData->Pos++;                                                                                                  /* SBSW_LIN_BUFFER_WRITE */
      ChannelBaseAddress->lData = (uint32) (CtrlData->Data[CtrlData->Pos]);                                             /* SBSW_LIN_BUFFER_WRITE */
    }
    else if( (CtrlStatus == LIN_CTRL_STATUS_BYTE_DONE) )
    {
      /* Transition to "Final" --> DSGN-LinCon1824 */
      CtrlData->Pos++;                                                                                                  /* SBSW_LIN_BUFFER_WRITE */
      RetTmp = LIN_CTRL_DONE;
    }
    else if( CtrlData->Pos < LIN_CTRL_DATA_RESP_INDEX )
    {
      /* Transition to "Final" --> DSGN-LinCon1830 */
      RetTmp = LIN_CTRL_HEADER_ERROR;
    }
    else
    {
      /* Transition to "Final" --> DSGN-LinCon1832 */
      RetTmp = LIN_CTRL_RESPONSE_ERROR;
    }
  }
  /* --- Status "Receive byte" -------------------------------------------------------------------------------------- */
  else
  {
    if( CtrlStatus == LIN_CTRL_STATUS_BYTE_DONE )
    {
      /* Transition to "Final" --> DSGN-LinCon1826 */
      /* Handle received byte */
      if( CtrlData->Pos < CtrlData->LastIndex )
      {
        /* Store data */
        CtrlData->Data[CtrlData->Pos] = CtrlData->RxByte;                                                               /* SBSW_LIN_BUFFER_WRITE */ /* SBSW_LIN_PTR_HW */
        /* Accumulate checksum */
        CtrlData->Checksum = ((CtrlData->Checksum + CtrlData->Data[CtrlData->Pos]) > 0xFFu) ?                           /* SBSW_LIN_BUFFER_WRITE */
                             ((CtrlData->Checksum + CtrlData->Data[CtrlData->Pos]) - 0xFFu) :
                              (CtrlData->Checksum + CtrlData->Data[CtrlData->Pos]);
        CtrlData->Pos++;                                                                                                /* SBSW_LIN_BUFFER_WRITE */
      }
      else if( ((CtrlData->Checksum & 0x00FFu) + (CtrlData->RxByte)) == 0x00FFu )  /* SBSW_LIN_PTR_HW */
      {
        /* Checksum O.K. */
        RetTmp = LIN_CTRL_DONE;
      }
      else
      {
        /* Checksum error */
        RetTmp = LIN_CTRL_RESPONSE_ERROR;
      }
    }
    else
    {
      /* Transition to "Final" --> DSGN-LinCon1834 */
      RetTmp = LIN_CTRL_RESPONSE_ERROR;
    }
  }

  if( RetTmp != LIN_CTRL_BUSY )
  {
    /* Frame done or error detected, disable all */
    ChannelBaseAddress->lCtrl = CTRL_DISABLE;                                                                           /* SBSW_LIN_PTR_HW */
  }

  return RetTmp;
}                                                                                                                       /* PRQA S 6030, 6080 */ /* MD_MSR_STCYC, MD_MSR_STMIF */

/* ------------------------------------------------------------------------------------------------------------------ */

#define LIN_STOP_SEC_CODE
#include "MemMap.h"                                                                                                     /* PRQA S 5087 */ /* MD_MSR_19.1 */

/* module specific MISRA deviations:

   MD_LIN_HL_16.7:
     Reason: API specification given by AUTOSAR and must be kept.
     Risk: N/A
     Prevention: N/A

   MD_LIN_0303:
     Reason: The size of integer required to hold the result of a pointer cast is implementation-defined. This type
             of operation is not uncommon in embedded software applications where memory mapped I/O ports must be
             addressed.
     Risk: Cast a pointer to an integer type or vice versa may be non-portable.
     Prevention: The code inspection and tests on hardware ensure that the memory location referenced contains the
                 registers with the same structure as specified.

*/

/* SBSW_JUSTIFICATION_BEGIN

  \ID SBSW_LIN_PTR_HW
  \DESCRIPTION The function accesses a hardware register using a pointer access.
  \COUNTERMEASURE \T The code inspection and tests on hardware ensure that the memory location
                     referenced contains the registers with the same structure as specified.
                  \S Verify that the values generated match the address of register of the used hardware.

  \ID SBSW_LIN_CSL03_INTERNALSTATE_CHANNELID
  \DESCRIPTION Access to InternalState via indirection over ChannelId.
  \COUNTERMEASURE \N Qualified use-case CSL03 of ComStackLib.

  \ID SBSW_LIN_BUFFER_WRITE
  \DESCRIPTION Write to the array of constant size.
  \COUNTERMEASURE \R The index based access to the array uses constant index values. The buffer is statically allocated
                     with fixed size (e.g. 8 bytes). The size is sufficient for the largest used index value (e.g. 7).

  \ID SBSW_LIN_PTR
  \DESCRIPTION The function writes to the object referenced by parameter.
  \COUNTERMEASURE \N The caller ensures that the pointers passed to the parameter is valid.

  \ID SBSW_LIN_PTR_CALL
  \DESCRIPTION The function call uses a pointer parameter.
  \COUNTERMEASURE \N A local variable is used and Lin_SendFrame copy the data to internal buffer.

SBSW_JUSTIFICATION_END */

/* START_COVERAGE_JUSTIFICATION

  \ID COV_LIN_COMPILER
  \ACCEPT TX
  \ACCEPT XF
  \ACCEPT XX
  \REASON The source code covers different compilers. There is however only a subset of the compilers released for
          safeBSW, therefore the code of the unsupported compilers is not covered.

  \ID COV_LIN_DERIVATIVE
  \ACCEPT TX
  \ACCEPT XF
  \ACCEPT XX
  \REASON The source code covers different derivatives. There is however only a subset of the derivatives released for
          safeBSW, therefore the code of the unsupported derivatives features or existing/not existing erratas is not
          covered.

  \ID COV_LIN_INTEGRATION
  \ACCEPT XF
  \REASON The include of the transceiver types header is not tested in the LIN driver test suite because it is a stub
          test without transceiver driver.

  \ID COV_LIN_COMPATIBILITY
  \ACCEPT TX
  \ACCEPT XF
  \REASON [COV_MSR_COMPATIBILITY]

END_COVERAGE_JUSTIFICATION */

/**********************************************************************************************************************
 *  END OF FILE: Lin.c
 *********************************************************************************************************************/

