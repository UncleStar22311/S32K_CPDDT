

/* Includes */
/******************************************************************************/
#include "J1939Dcm_Cfg.h"
#include "J1939Dcm_App.h"
#include "J1939Rm.h"
/*************************************************************/
/* Databuffer for receive objects
 * DM01:閹碉拷娴肩姾鎻惃鍕繆閹垯绮庨梽鎰艾瑜版挸澧犲┑锟藉ú鑽ゆ畱閺佸懘娈扮拠濠冩焽閻緤绱濈拠銉︽櫊闂呮粏鐦栭弬顓犵垳閸撳秹娼伴張澶庣槚閺傤厾浼呴悩鑸碉拷锟�,閺佺増宓侀崠鍛儓閻忣垳濮搁幀浣告嫲瑜版挸澧犲┑锟藉ú鑽ゆ畱鐠囧﹥鏌囬弫鍛存閻ㄥ嫯鐦栭弬顓濆敩閻礁鎷伴崣鎴犳晸濞嗏剝鏆�
 * DM02:   */

/*************************************************************/
 
const J1939Dcm_DmReqManageType J1939Dcm_DmReqPgnTable[J1939DCM_REQPGNSUPPORTNUM] =
{
    {0xFECAu,APP_J1939Dcm_DM01ReqHandle,1000,APP_J1939Dcm_DM01Trigger},
};

const J1939Dcm_DmReqManageType J1939Dcm_DmReqCmdTable[J1939DCM_REQCMDSUPPORTNUM] =
{
};

const J1939Dcm_DmTxPduIdType J1939Dcm_DmTxPduIdTable[J1939DCM_RESSUPPORTNUM] =
{
    {0,255},//DM01 for broadcast
};


