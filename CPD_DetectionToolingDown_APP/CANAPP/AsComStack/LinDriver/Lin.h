

#if !defined (LIN_H)
#define LIN_H

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "Lin_Cfg.h"
#include "S32K148.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/

/* Component version information (decimal version of ALM implementation package) */
#define LIN_SW_MAJOR_VERSION 6
#define LIN_SW_MINOR_VERSION 1
#define LIN_SW_PATCH_VERSION 0

/* Vendor and module identification */
#define LIN_VENDOR_ID 0x001Eu       /*!< Vendor ID: Vector Informatik GmbH. */
#define LIN_MODULE_ID ((uint16)82)  /*!< Module ID: DrvLin */

/* AUTOSAR Software specification version information */
#define LIN_AR_RELEASE_MAJOR_VERSION 0x04u
#define LIN_AR_RELEASE_MINOR_VERSION 0x00u
#define LIN_AR_RELEASE_PATCH_VERSION 0x03u

/* API service IDs */
#define LIN_SID_INIT_ID              0x00u /*!< Service ID: Lin_Init() */
#define LIN_SID_GETVERSIONINFO_ID    0x01u /*!< Service ID: Lin_GetVersionInfo() */
#define LIN_SID_SENDFRAME_ID         0x04u /*!< Service ID: Lin_SendFrame() */
#define LIN_SID_GOTOSLEEP_ID         0x06u /*!< Service ID: Lin_GoToSleep() */
#define LIN_SID_WAKEUP_ID            0x07u /*!< Service ID: Lin_Wakeup() */
#define LIN_SID_GETSTATUS_ID         0x08u /*!< Service ID: Lin_GetStatus() */
#define LIN_SID_GOTOSLEEPINTERNAL_ID 0x09u /*!< Service ID: Lin_GoToSleepInternal() */
#define LIN_SID_CHECKWAKEUP_ID       0x0Au /*!< Service ID: Lin_CheckWakeup() */
#define LIN_SID_WAKEUPINTERNAL_ID    0x0Bu /*!< Service ID: Lin_WakeupInternal() */
#define LIN_SID_INTERRUPT_ID         0x90u /*!< Service ID: Lin_Interrupt() */

/* Generator compatibility version */
#define LIN_HL_GENERATORMSR_COMPATIBILITY_VERSION 0x1400U /*!< Compatibilitiy version of base Generator */
#define LIN_LL_GENERATORMSR_COMPATIBILITY_VERSION 0x1400U /*!< Compatibilitiy version of platform Generator */

/* Error codes */
#define LIN_E_NO_ERROR         0xFFu /*!< No error. */
#define LIN_E_UNINIT           0x00u /*!< API service used without module initialization. */
#define LIN_E_INVALID_CHANNEL  0x02u /*!< API service used with an invalid or inactive channel parameter. */
#define LIN_E_INVALID_POINTER  0x03u /*!< API service called with invalid configuration pointer. */
#define LIN_E_STATE_TRANSITION 0x04u /*!< Invalid state transition for the current state. */
#define LIN_E_PARAM_POINTER    0x05u /*!< API service called with a NULL pointer. */
#define LIN_E_PARAM_VALUE      0x06u /*!< API service called with invalid parameter value. */


/**********************************************************************************************************************
 *  GLOBAL FUNCTION PROTOTYPES
 *********************************************************************************************************************/

#define LIN_START_SEC_CODE_ISR
#include "MemMap.h"
/***********************************************************************************************************************
 *  Lin_Interrupt
 **********************************************************************************************************************/
/*! \brief       Interrupt processing function.
 *  \details     Handles the internal state machine.
 *  \param[in]   ChanneHw ChannelHw index (not Channel ID) of configuration from where the interrupt occurred.
 *  \pre         -
 *  \context     TASK|ISR1|ISR2
 *  \reentrant   TRUE for different LIN channels
 *  \synchronous FALSE
 *  \note        The user should not call this function directly.
 *  \trace       CREQ-208, CREQ-209, CREQ-211, CREQ-217, CREQ-224, DSGN-Lin23162, DSGN-Lin22334
 **********************************************************************************************************************/
FUNC(void, LIN_CODE_ISR) Lin_Interrupt( uint8 ChannelHw );
#define LIN_STOP_SEC_CODE_ISR
#include "MemMap.h"


#define LIN_START_SEC_CODE
#include "MemMap.h"
/***********************************************************************************************************************
 *  Lin_InitMemory
 **********************************************************************************************************************/
/*! \brief       Initializes the module memory.
 *  \details     Sets the module state to uninitialized. Must be called in case LIN_VAR_ZERO_INIT variables are not
 *               initialized with 0 after reset.
 *  \pre         -
 *  \context     TASK
 *  \reentrant   FALSE
 *  \synchronous TRUE
 *  \note        This service function has to be called before Lin_Init() function.
 *  \trace       CREQ-216, DSGN-Lin22334
 **********************************************************************************************************************/
FUNC(void, LIN_CODE) Lin_InitMemory( void );

/***********************************************************************************************************************
 *  Lin_Init
 **********************************************************************************************************************/
/*! \brief       Initializes the Lin Driver.
 *  \details     Initializes the LIN module channel hardware and sets the state to initialize.
 *  \param[in]   Config: Pointer to a selected configuration structure.
 *  \pre         Lin interrupts must be locked.
 *  \context     TASK
 *  \reentrant   FALSE
 *  \synchronous TRUE
 *  \trace       CREQ-216, DSGN-Lin22334
 **********************************************************************************************************************/
FUNC(void, LIN_CODE) Lin_Init( P2CONST(Lin_ConfigType, AUTOMATIC, LIN_PBCFG) Config );

#if ( LIN_VERSION_INFO_API == STD_ON )
/***********************************************************************************************************************
 *  Lin_GetVersionInfo
 **********************************************************************************************************************/
/*! \brief       Returns the version information.
 *  \details     Returns the version information of this module as decimal numbers.
 *  \param[in]   versioninfo: Pointer to where to store the version information of this module. The version information
 *                            are in decimal.
 *  \pre         -
 *  \context     ANY
 *  \reentrant   TRUE
 *  \synchronous TRUE
 *  \trace       CREQ-214
 *  \note        Configuration parameter LinVersionInfoApi must be enabled.
 **********************************************************************************************************************/
FUNC(void, LIN_CODE) Lin_GetVersionInfo( P2VAR(Std_VersionInfoType, AUTOMATIC, LIN_APPL_VAR) versioninfo );
#endif

/***********************************************************************************************************************
 *  Lin_SendFrame
 **********************************************************************************************************************/
/*! \brief       Generates a LIN frame.
 *  \details     Generates a LIN frame on the addressed LIN channel.
 *  \param[in]   Channel: LIN Channel ID of hardware channel to be addressed.
 *  \param[in]   PduInfoPtr: Pointer to PDU containing the PID, Checksum model, Response type, Dl and SDU data pointer.
 *  \return      E_OK: send command has been accepted.
 *  \return      E_NOT_OK: send command has not been accepted, development or production error occurred.
 *  \pre         LIN interrupts for hardware channel of Channel must be locked.
 *  \context     TASK
 *  \reentrant   TRUE for different LIN channels
 *  \synchronous FALSE
 *  \trace       CREQ-208, DSGN-Lin23162
 **********************************************************************************************************************/
FUNC(Std_ReturnType, LIN_CODE) Lin_SendFrame( uint8 Channel, P2VAR(Lin_PduType, AUTOMATIC, LIN_APPL_VAR) PduInfoPtr );

/***********************************************************************************************************************
 *  Lin_GoToSleep
 **********************************************************************************************************************/
/*! \brief       Transmits a go-to-sleep command.
 *  \details     Transmits a go-to-sleep command on the addressed LIN channel and sets the channel into sleep mode.
 *  \param[in]   Channel: LIN Channel ID of hardware channel to be addressed.
 *  \return      E_OK: Sleep command has been accepted.
 *  \return      E_NOT_OK: Sleep command has not been accepted, development or production error occurred.
 *  \pre         LIN interrupts for hardware channel of Channel must be locked.
 *  \context     TASK
 *  \reentrant   TRUE for different LIN channels
 *  \synchronous FALSE
 *  \trace       CREQ-209, DSGN-Lin22334
 **********************************************************************************************************************/
FUNC(Std_ReturnType, LIN_CODE) Lin_GoToSleep( uint8 Channel );

/***********************************************************************************************************************
 *  Lin_GoToSleepInternal
 **********************************************************************************************************************/
/*! \brief       Sets the channel to sleep mode.
 *  \details     Sets the channel to sleep mode without sending a go-to-sleep command.
 *  \param[in]   Channel: LIN Channel ID of hardware channel to be addressed.
 *  \return      E_OK: Sleep command has been accepted
 *  \return      E_NOT_OK: Sleep command has not been accepted, development or production error occurred
 *  \pre         LIN interrupts for hardware channel of Channel must be locked.
 *  \context     TASK
 *  \reentrant   TRUE for different LIN channels
 *  \synchronous TRUE
 *  \trace       CREQ-209, DSGN-Lin22334
 **********************************************************************************************************************/
FUNC(Std_ReturnType, LIN_CODE) Lin_GoToSleepInternal( uint8 Channel );

/***********************************************************************************************************************
 *  Lin_Wakeup
 **********************************************************************************************************************/
/*! \brief       Sends a wakeup frame.
 *  \details     Sends a wakeup frame on the addressed LIN channel.
 *  \param[in]   Channel: LIN Channel ID of hardware channel to be addressed.
 *  \return      E_OK: Wake-up request has been accepted.
 *  \return      E_NOT_OK: Wake-up request has not been accepted, development or production error occurred.
 *  \pre         LIN interrupts for hardware channel of Channel must be locked.
 *  \context     TASK
 *  \reentrant   TRUE for different LIN channels
 *  \synchronous FALSE
 *  \trace       CREQ-211, DSGN-Lin22334
 **********************************************************************************************************************/
FUNC(Std_ReturnType, LIN_CODE) Lin_Wakeup( uint8 Channel );

/***********************************************************************************************************************
 *  Lin_WakeupInternal
 **********************************************************************************************************************/
/*! \brief       Sets the channel state to LIN_CH_OPERATIONAL.
 *  \details     Sets the channel state to LIN_CH_OPERATIONAL without generating a wake up pulse.
 *  \param[in]   Channel: LIN Channel ID of hardware channel to be addressed.
 *  \return      E_OK: Wake-up request has been accepted
 *  \return      E_NOT_OK: Wake-up request has not been accepted, development or production error occurred
 *  \pre         LIN interrupts for hardware channel of Channel must be locked..
 *  \context     TASK
 *  \reentrant   TRUE for different LIN channels
 *  \synchronous TRUE
 *  \trace       CREQ-211, DSGN-Lin22334
 **********************************************************************************************************************/
FUNC(Std_ReturnType, LIN_CODE) Lin_WakeupInternal( uint8 Channel );

/***********************************************************************************************************************
 *  Lin_CheckWakeup
 **********************************************************************************************************************/
/*! \brief       Checks if a wakeup has occurred on the addressed Lin Channel.
 *  \details     Lin_CheckWakeup called by the LIN Interface module to identify the corresponding LIN channel. If a
 *               wakeup occurred on the channel the status are reported to LinIf and EcuM.
 *  \param[in]   Channel: LIN Channel ID of hardware channel to be addressed.
 *  \return      E_OK: No error has occurred during execution of the API
 *  \return      E_NOT_OK:  An error has occurred during execution of the API
 *  \pre         The LIN driver shall have been initialized before this service is called.
 *  \pre         LIN interrupts for hardware channel of Channel must be locked.
 *  \context     TASK
 *  \reentrant   TRUE for different LIN channels
 *  \synchronous TRUE
 *  \trace       CREQ-217, DSGN-Lin22334
 **********************************************************************************************************************/
FUNC(Std_ReturnType, LIN_CODE) Lin_CheckWakeup( uint8 Channel );

/***********************************************************************************************************************
 *  Lin_GetStatus
 **********************************************************************************************************************/
/*! \brief       Returns the Status.
 *  \details     Returns the Status and sets the Status to operational if necessary (wrong or no interrupt occurred).
 *  \param[in]   Channel: LIN channel to be addressed
 *  \param[out]  Lin_SduPtr: Pointer to pointer to shadow buffer or memory mapped LIN Hardware receive buffer
 *  \return      Lin_StatusType: Information about the current message state.
 *  \pre         LIN interrupts for hardware channel of Channel must be locked.
 *  \context     TASK
 *  \reentrant   TRUE for different LIN channels
 *  \synchronous TRUE
 *  \note        Do not poll this function. On some platform calling this function on an ongoing frame
 *               transmission/reception disrupt the frame transmission/reception.
 *  \trace       CREQ-208, CREQ-209, CREQ-211, DSGN-Lin23162, DSGN-Lin22334
 **********************************************************************************************************************/
FUNC(Lin_StatusType, LIN_CODE) Lin_GetStatus( uint8 Channel, P2VAR(Lin_u8PtrType, AUTOMATIC, LIN_APPL_VAR) Lin_SduPtr );
#define LIN_STOP_SEC_CODE
#include "MemMap.h"


#endif /* LIN_H */

/**********************************************************************************************************************
 *  END OF FILE: Lin.h
 *********************************************************************************************************************/

