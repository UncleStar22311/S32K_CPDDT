
#if !defined (LIN_TYPES_H)
#define LIN_TYPES_H

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/

/* Component version information (decimal version of ALM implementation package) */
#define LIN_TPS_MAJOR_VERSION 6
#define LIN_TPS_MINOR_VERSION 1
#define LIN_TPS_PATCH_VERSION 0

/**********************************************************************************************************************
 *  TYPE AND DEFINE DEFINITIONS FOR INTERNAL USE IN LIN DRIVER
 *********************************************************************************************************************/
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
 *
 */
typedef volatile struct Lin_RegisterStructTag /*!< Hardware register layout */
{
  uint32 lVerid;               /* Version ID Register        */
  uint32 lParam;               /* Parameter Register         */
  uint32 lGlobal;              /* Global Register            */
  uint32 lPincfg;              /* Pin Configuration Register */
  uint32 lBaud;                /* Baud Rate Register         */
  uint32 lStat;                /* Status Register            */
  uint32 lCtrl;                /* Control Register           */
  uint32 lData;                /* Data Register              */
  uint32 lMatch;               /* Match Address Register     */
  uint32 lModir;               /* Modem IrDA Register        */
} Lin_RegisterStruct;

/*! Pointer to hardware register base address of channel. */
typedef Lin_RegisterStruct* Lin_RegisterStructPtr;

#define LIN_CTRL_DATA_RESP_INDEX 3 /*!< Indicates the index of first data byte of respons */
#define LIN_CHANNEL_DATA_BUFFER_SIZE  LIN_CTRL_DATA_RESP_INDEX + 9 /*< Size of the data buffer (data + header + checksum) */

/*! Data struct for software Lin Controller simulation.
 *  In case of a UART hardware additional data must be stored.
 *
 *  Layout of Data array (Frame Layout):
 *
 *         Index: [  0    |  1   |  2  | 3  | .. | Dl+3 | Dl+4     ]
 *     Layout TX: [ break | sync | PID | D0 | .. | Dx   | Checksum ]
 *     Layout RX: [ break | sync | PID | not used                  ]
 * Output buffer: [ not used           | D0 | .. | Dx   | -        ] 
 *
*/
typedef struct Lin_SoftwareCtrlStructTag
{
  VAR(uint8, TYPEDEF) Data[LIN_CHANNEL_DATA_BUFFER_SIZE]; /*<! Data Buffer (frame and output data buffer) */
  VAR(uint8, TYPEDEF) Pos;                                /*<! Indicates the byte of frame which was sent */
  VAR(uint8, TYPEDEF) LastIndex;                          /*<! Indicates the bytes to send */
  VAR(uint8, TYPEDEF) RxByte;                             /*<! Buffer holding last received byte */
  VAR(uint16, TYPEDEF) Checksum;                          /*<! Buffer to calculate checksum */
} Lin_SoftwareCtrlStruct;

typedef Lin_SoftwareCtrlStruct Lin_DataBufferType; /*<! Mapping to standard ComStackLib output declarations */

#endif /* LIN_TYPES_H */

/**********************************************************************************************************************
 *  END OF FILE: Lin_Types.h
 *********************************************************************************************************************/

