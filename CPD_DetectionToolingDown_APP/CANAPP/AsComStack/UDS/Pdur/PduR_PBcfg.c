/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @:PduR_PBcfg.c
************************************************************************************************
*   Project/Product @: PduR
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

#include "PduR_Types.h"

static uint8 PduRTxBuffer[8];


const PduRSrcPdu_Type PduRSrcPduHandles[] = 
{
/********************* src Com *********************/
    {  
        0,/* PduRSrcPduHandleId */     //0
        FromComRef,/*  */
    },
    {  
        1,/* PduRSrcPduHandleId */     //1
        FromComRef,/*  */
    },
/********************* src Com End *********************/
/********************* src CanIf Start*********************/
    {  
        0,/* PduRSrcPduHandleId */     //2
        FromCanIfRef,/*  */
    },

    {  
        1,/* PduRSrcPduHandleId */     //3
        FromCanIfRef,/*  */
    },
/********************* src CanIf End *********************/
/********************* src CanTp Start *********************/
    {  
        0,/* PduRSrcPduHandleId */     //4
        FromCanTpRef,/*  */
    },
    {  
        1,/* PduRSrcPduHandleId */     //5
        FromCanTpRef,/*  */
    },

/********************* src CanTp End *********************/
/********************* src Dcm Start *********************/
    {  
        0,/* PduRSrcPduHandleId */     //6
        FromDcmRef,/*  */
    },
    {  
        1,/* PduRSrcPduHandleId */     //7
        FromDcmRef,/*  */
    },
/********************* src Dcm End *********************/
};

const PduRDestPdu_Type  PduRDestPduHandles[] =
{
/* 每个If中的每个PDU都是一个dest(除了TP使用的CanIf handle)*/
/* CANIf dest */
    /*0*/
    {   
        ToCanIfRef,
        PDUR_DIRECT,
        /*
        0,
        PduRTxBuffer, 
        {
            0,
            0
        },    
        */
        0,/* PduRDestPduHandleId , for indication or confirmation */
        0,  
    },
    /*1*/                                                                    
    {  
        ToCanIfRef,
        PDUR_DIRECT,
        /*0,
        PduRTxBuffer, 
        {
            0,
            0
        }, */
        1,/* PduRDestPduHandleId , for indication or confirmation */
        0,  
    },
/* CANTP dest */      
    /*2*/
    {
        ToCanTpRef,
        PDUR_DIRECT,
        /*0,
        PduRTxBuffer, 
        {
            0,
            0
        },  */
        0,/* PduRDestPduHandleId , for indication or confirmation */
        0,  
    },
    /*3*/
    {  
        ToCanTpRef, /*PCAN EMS*/
        PDUR_DIRECT,
        /*0,
        PduRTxBuffer, 
        {
            0,
            0
        }, */
        1,/* PduRDestPduHandleId , for indication or confirmation */
        0,  
    },   
/* Com dest ,指的是Com需要接受的报文，以Com作为dest */
    /*4*/
    {  
        ToComRef,
        PDUR_DIRECT,
        /*0,
        PduRTxBuffer, 
        {
            0,
            0
        },*/
        0,/* PduRDestPduHandleId , for indication or confirmation */
        0,  
    },
    /*5*/
    {  

        ToComRef,
        PDUR_DIRECT,
        /*0,
        PduRTxBuffer, 
        {
            0,
            0
        },*/
        1,/* PduRDestPduHandleId , for indication or confirmation */
        0,  
    },
 /********************** Com dest end************************************/

    /* Dcm dest ,指的是Dcm需要接受的报文，以Dcm作为dest */
    {  

        ToDcmRef,
        PDUR_DIRECT,
        /*0,
        PduRTxBuffer, 
        {
            0,
            0
        },*/
        0,/* PduRDestPduHandleId , for indication or confirmation */
        0,  
    },
    {  

        ToDcmRef,
        PDUR_DIRECT,
        /*0,
        PduRTxBuffer, 
        {
            0,
            0
        },*/
        1,/* PduRDestPduHandleId , for indication or confirmation */
        0,  
    },
 /********************** Dcm dest end************************************/
};

/* Routing Tables */
/* Com Tx --> CanIf/CanTp */
const PduRRoutingTable RoutTblCom_Handle0[1]=
{
    {0,0},
};

const PduRRoutingTable RoutTblCom_Handle1[1]=
{
    {1,1},
};

/* Dcm Tx --> CanTp */
const PduRRoutingTable RoutTblDcm_Handle0[]=
{
    {0,0},
};
const PduRRoutingTable RoutTblDcm_Handle1[]=
{
    {0,1},
};

/* CanIf Rx --> CanIf/Com */
const PduRRoutingTable RoutTblCanIf_Handle0[]=
{
    {0,0},
};

const PduRRoutingTable RoutTblCanIf_Handle1[]=
{
    {1,1},
};

/* CanTp Rx --> Dcm/CanTp/Com */
const PduRRoutingTable RoutTblCanTp_Handle0[]=
{
    {0,0},
};
const PduRRoutingTable RoutTblCanTp_Handle1[]=
{
    {1,1},
};

/* 按照COM Tx(CANIf CanTP ， LINIf LINTP ，FrIf FrTP)顺序*/
const PduRRoutingTableIndexType  PduRComRoutingTableIndex[] = 
{ 
    {1,&RoutTblCom_Handle0[0]},/*To CanIf*/
    {1,&RoutTblCom_Handle1[0]},/*To CanIf*/
};

/* 按照DCM Tx 顺序*/   /*最小路由*/
const PduRRoutingTableIndexType  PduRDcmRoutingTableIndex[] = 
{
    /*To CanTp*/
    {1,&RoutTblDcm_Handle0[0]},
    {1,&RoutTblDcm_Handle1[0]},

};

/* 按照CanIf Rx 顺序*/
const PduRRoutingTableIndexType  PduRCanIfRoutingTableIndex[] = 
{
    {1,&RoutTblCanIf_Handle0[0]},	
};

/* 按照CanTp Rx 顺序*/
const PduRRoutingTableIndexType  PduRCanTpRoutingTableIndex[] = 
{
    {1,&RoutTblCanTp_Handle0[0]},
};


const CanIfConfMapping   CanIfTxPduConf2ComMapping[] = 
{
    /********** CanIf to Com Mapp  *************/ 
    {
        0,ToComRef
    },
    {
        2,ToComRef
    },
};

/*CanTp Tx Conf Or CanTpCopyTxData*/
const CanTpConfMapping   CanTpTxPduConf2UpperMapping[] = 
{
    /********** CanTp to Com Mapp  *************/ 
    {
        0,ToDcmRef
    }, 
};

/*CanTp Rx Ind Or CanTpCopyRxData*/
const CanTpIndMapping   CanTpRxPduInd2UpperMapping[] = 
{
    /********** CanTp to Com Mapp  *************/ 
    {
        0,ToDcmRef
    }, 
};
