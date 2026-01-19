/*
 * Downloader_hmi_cmd_queue.c
 *
 *  Created on: 2020年11月14日
 *      Author: $liangzhixing
 */
#include "Downloader_hmi_cmd_queue.h"

#include <stdbool.h>
#include "SEGGER_RTT.h"
#include "SEGGER_RTT_Conf.h"

#define Downloader_CMD_HEAD 0XEE                                               //
#define Downloader_CMD_TAIL 0XFFFCFFFF
#define Downloader_QUEUE_MAX_SIZE 512

typedef struct _QUEUE
{
	Downloadersize _head;                                                       //
	Downloadersize _tail;                                                       //
	Downloaderdata _data[Downloader_QUEUE_MAX_SIZE];

}Downloader_QUEUE;

static Downloader_QUEUE que = {0,0,{0}};  //  {0,0,{0}}                          //
static uint32 cmd_state = 0;                                             //
static Downloadersize cmd_pos = 0;                                              //

/*!
*  \brief
*/

//int HexToAscii(unsigned char *pHexStr,unsigned char *pAscStr)
//{
//	char Nibble[2];
//	unsigned char Buffer[2048];
//	int i = 0;
//	int j = 0;
//	int Len=strlen(pHexStr);
//
//	for(i=0;i<Len;i++)
//	{
//		Nibble[0]=pHexStr[i] >> 4 & 0X0F;
//		Nibble[1]=pHexStr[i] & 0x0F;
//		for(j=0;j<2;j++)
//		{
//			if(Nibble[j]<10)
//			{
//				Nibble[j]=Nibble[j]+0x30;
//			}
//			else if(Nibble[j]<16)
//			{
//				Nibble[j]=Nibble[j]-10+'A';
//			}
//			else
//			{
//				return 0;
//			}
//		}
//		memcpy(Buffer+i*2,Nibble,2);
//	}
//	Buffer[2*Len]=0x00;
//	memcpy(pAscStr,Buffer,2*Len);
//	pAscStr[2*Len]=0x00;
//	return 1;
//}
//
//char  AsciiToHex(unsigned char * pAscii, unsigned char * pHex)
//{
//	int nLen=strlen(pAscii);
//
//	int nHexLen = nLen / 2;
//	unsigned char Nibble[2] = {0};
//	int i = 0;
//	int j = 0;
//
//	if (nLen%2)
//	{
//		return 1;
//	}
//
//	for (i = 0; i < nHexLen; i ++)
//	{
//		Nibble[0] = *pAscii ++;
//		Nibble[1] = *pAscii ++;
//		for (j = 0; j < 2; j ++)
//		{
//			if (Nibble[j] <= 'F' && Nibble[j] >= 'A')
//				Nibble[j] = Nibble[j] - 'A' + 10;
//			else if (Nibble[j] <= 'f' && Nibble[j] >= 'a')
//				Nibble[j] = Nibble[j] - 'a' + 10;
//			else if (Nibble[j] >= '0' && Nibble[j] <= '9')
//				Nibble [j] = Nibble[j] - '0';
//			else
//				return 1;//Nibble[j] = Nibble[j] - 'a' + 10;
//
//		}	// for (int j = ...)
//		pHex[i] = Nibble[0] << 4;	// Set the high nibble
//		pHex[i] |= Nibble[1];	//Set the low nibble
//	}	// for (int i = ...)
//	return 0;
//}




void Downloader_queue_reset()
{
    que._head = que._tail = 0;
    cmd_pos = cmd_state = 0;
}
/*!
* \brief
* \detial 
*  \param  _data
*/
void Downloader_queue_push(Downloaderdata _data)
{
	Downloadersize pos = (que._head+1)%Downloader_QUEUE_MAX_SIZE;
    if(pos!=que._tail)                                                //閿熸枻鎷烽敓鏂ゆ嫹鐘舵��
    {
        que._data[que._head] = _data;
        que._head = pos;
    }
}

//
static void Downloader_queue_pop(Downloaderdata* _data)
{
    if(que._tail!=que._head)
    {
        *_data = que._data[que._tail];
        que._tail = (que._tail+1)%Downloader_QUEUE_MAX_SIZE;
    }
}

//
static Downloadersize Downloader_queue_size()
{
    return ((que._head+Downloader_QUEUE_MAX_SIZE-que._tail)%Downloader_QUEUE_MAX_SIZE);
}
/*!
*  \brief
*  \param  cmd
*  \param  buf_len
*  \return
*/

/**
 *分解长度数据、帧头和命令
 * ***/
ReturnCommandMsg Downloader_queue_find_cmd(Downloaderdata *buffer,Downloadersize buf_len)
{
	//Downloadersize cmd_size = 0;
	Downloaderdata _data = 0;
	Downloaderdata Cmd_length=Downloader_queue_size();
	Downloaderdata Cmd_Callength=0;
	Downloaderdata Cmd_Cal_Pos=0;
	Downloaderdata Cmd_Record_Pos=2;  //记录指令长度的位置，第一个指令长度在第二个字符
	Downloaderdata Cmd_Record_frequency=0;
	bool Record_enable=false;

	ReturnCommandMsg DownRetrnMsg;


    while(Downloader_queue_size()>0)
    {

    	//SEGGER_RTT_printf(0,"Downloader_queue_find_cmd Cmd_length Ls %d !\n\n",Cmd_length);  //数据基本正确不需要再打印

    	Downloader_queue_pop(&_data);      //出栈一个数据
    	Cmd_Cal_Pos++;

//        if(cmd_pos==0&&_data!=Downloader_CMD_HEAD)
//        {
//            continue;
//        }
        //    LED2_ON;
        if(cmd_pos<buf_len)
        {
            buffer[cmd_pos++] = _data;
        }

        //cmd_state = ((cmd_state<<8)|_data);

        if(Cmd_Cal_Pos==Cmd_Record_Pos)    //读第二个字节，判断指令长度
        {
        	Cmd_Callength= _data;
        	Record_enable=true;
        	Cmd_Record_frequency++;

        	DownRetrnMsg.ReturnCommand[Cmd_Record_frequency-1].StartPoint=Cmd_Record_Pos-2;
        	DownRetrnMsg.ReturnCommand[Cmd_Record_frequency-1].CmdSize=(int)Cmd_Callength;

        	//SEGGER_RTT_printf(0,"DownCmd_Record_frequency_num=%d Cmd_Callength Ls %d Cmd_Record_Pos=%d!\n\n!\n",Cmd_Record_frequency,Cmd_Callength,Cmd_Record_Pos);
        }

        if(Cmd_length>Cmd_Callength&&Record_enable==true)   //栈中元素的长度如果大于算出的第一个字符串长度
        {
        	Record_enable=false;
        	Cmd_Record_Pos+=Cmd_Callength;
        }


#if 0
        if(cmd_state==Downloader_CMD_TAIL)
        {
            //LED2_ON;
            cmd_size = cmd_pos;
            cmd_state = 0;
            cmd_pos = 0;

#if(CRC16_ENABLE==1)  //CRC16_ENABLE
            if(!CheckCRC16(buffer+1,cmd_size-5))                      //CRC
                return 0;

            cmd_size -= 2;                                            //
#endif
            return cmd_size;
        }
#endif

    }

    if(Cmd_Record_frequency>0)  //如果计数频率大于0，才更新当前返回值，防止值被误初始化
    {
    	 DownRetrnMsg.CmdAmout=Cmd_Record_frequency;
    }

    return DownRetrnMsg;
}








/**备份**/
//Downloadersize Downloader_queue_find_cmd(Downloaderdata *buffer,Downloadersize buf_len)
//{
//	Downloadersize cmd_size = 0;
//	Downloaderdata _data = 0;
//
//    while(Downloader_queue_size()>0)
//    {
//        //
//    	Downloader_queue_pop(&_data);      //出栈一个数据
//
//        if(cmd_pos==0&&_data!=Downloader_CMD_HEAD)
//        {
//            continue;
//        }
//        //    LED2_ON;
//        if(cmd_pos<buf_len)
//            buffer[cmd_pos++] = _data;
//
//        cmd_state = ((cmd_state<<8)|_data);
//
//
//#if 1
//        if(cmd_state==Downloader_CMD_TAIL)
//        {
//            //LED2_ON;
//            cmd_size = cmd_pos;
//            cmd_state = 0;
//            cmd_pos = 0;
//
//#if(CRC16_ENABLE==1)  //CRC16_ENABLE
//            if(!CheckCRC16(buffer+1,cmd_size-5))                      //CRC
//                return 0;
//
//            cmd_size -= 2;                                            //
//#endif
//            return cmd_size;
//        }
//#endif
//    }
//    return 0;
//}

