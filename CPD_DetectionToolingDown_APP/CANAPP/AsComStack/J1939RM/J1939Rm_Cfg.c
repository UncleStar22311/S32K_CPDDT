

/* Includes */
/******************************************************************************/
#include "J1939Rm_Cfg.h"

/*************************************************************/
/* Databuffer for receive objects
 * DM01:
 * DM02:   */

/*************************************************************/

CONST(J1939Rm_PgnTableType, J1939TP_CONST) J1939Rm_RxPgnTable[J1939RM_RXPGNNUM]=
{
  {0xFECA}, //DM01
};


CONST(J1939Rm_RxPgnMapType, J1939TP_CONST) J1939Rm_RxPgnMap[J1939RM_RXOBJTNUM] =
{
	/*27*/  {0,0xff,J1939Tp_SPECIFIC,0}, //request PGN 59904,support DM02,DM03,DM11
	/*28*/  {0,0xff,J1939Tp_GLOABLE,0},
};

