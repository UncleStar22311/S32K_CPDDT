
#if !defined(LINIF_GENERALTYPES_H)
#define LINIF_GENERALTYPES_H

/*
 * [LINIF197]
 */
typedef uint8                                LinIf_SchHandleType;  /* schedule table handle type */

#define NULL_SCHEDULE                        ((LinIf_SchHandleType)0x00u)

/*
 * [LINIF629]
 */
typedef VAR(uint8, TYPEDEF)                  LinTp_Mode;           /* communication mode type */

#define LINTP_APPLICATIVE_SCHEDULE           ((LinTp_Mode)0x00u)
#define LINTP_DIAG_REQUEST                   ((LinTp_Mode)0x01u)
#define LINTP_DIAG_RESPONSE                  ((LinTp_Mode)0x02u)


#endif

