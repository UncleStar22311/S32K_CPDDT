/************************************閿熸枻鎷锋潈閿熸枻鎷烽敓鏂ゆ嫹********************************************
**                             閿熸枻鎷烽敓鎹疯揪鎷蜂娇閿熸枻鎷疯悕閿熸枻鎷烽敓鏂ゆ嫹钖伴敓鍓匡拷
**                             http://www.gz-dc.com
**-----------------------------------閿熶茎纭锋嫹閿熸枻鎷锋伅--------------------------------------------
** 閿熶茎纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹:   cmd_queue.c
** 閿熺潾闈╂嫹鏃堕敓鏂ゆ嫹:   2018-05-18
** 閿熶茎纭锋嫹璇撮敓鏂ゆ嫹:   閿熺煫浼欐嫹MCU閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
** 閿熸枻鎷烽敓鏂ゆ嫹鏀敓琛楋綇鎷�  Tel: 020-82186683  Email: hmi@gz-dc.com Web:www.gz-dc.com
--------------------------------------------------------------------------------------

--------------------------------------------------------------------------------------
浣块敓鐭繀璁规嫹
cmd_queue.c閿熷彨鐧告嫹5閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓琛楅潻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓绲╱eue_reset()閿熸枻鎷烽敓鎺ヨ揪鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓琛楅潻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓绲╱eue_push()閿熸枻鎷�
閿熸帴璁规嫹閿熸枻鎷烽敓鏂ゆ嫹鍙栦竴閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷穛ueue_pop().閿熸枻鎷峰彇閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鏁堥敓鏂ゆ嫹閿熸嵎闈╂嫹閿熸枻鎷穛ueue_size()閿熸枻鎷烽敓鏂ゆ嫹鎸囬敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熼ズ鈽呮嫹閿熸彮浼欐嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓琛楅潻鎷烽敓绲╱eue_find_cmd閿熸枻鎷烽敓鏂ゆ嫹
閿熸枻鎷烽敓鏂ゆ嫹妞嶉敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹骞冲彴閿熸枻鎷烽敓鏂ゆ嫹瑕侀敓鐫敼搴曡鎷锋媷閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�,閿熸枻鎷烽敓鏂ゆ嫹姝㈤敓鐫敼鐚存嫹閿熸枻鎷烽敓鏂ゆ嫹閿熺嫛锝忔嫹閿熸枻鎷烽敓鏂ゆ嫹閿熺潾鍑ゆ嫹閿熸枻鎷稨MI閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�(hmi_driver.c)鍖归敓鎴掋��
--------------------------------------------------------------------------------------
----------------------------------------------------------------------------------------*/
#include "cmd_queue.h"
//#include "ulitity.h"     //閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓杞胯揪鎷烽敓鏂ゆ嫹

#define CMD_HEAD 0XEE                                                  //甯уご
#define CMD_TAIL 0XFFFCFFFF


typedef struct _QUEUE                                             
{                                                                 
    qsize _head;                                                       //
    qsize _tail;                                                       //
    qdata _data[QUEUE_MAX_SIZE];                                       //

}QUEUE;                                                           

static QUEUE que = {0,0,{0}};  //閿熸枻鎷烽敓鏂ゆ嫹   {0,0,{0}}                  //
static uint32 cmd_state = 0;                                             //
static qsize cmd_pos = 0;                                              //

/*! 
*  \brief  閿熸枻鎷烽敓琛楅潻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*/
void Screen_queue_reset()
{
    que._head = que._tail = 0;
    cmd_pos = cmd_state = 0;
}
/*! 
* \brief  閿熸枻鎷烽敓琛楅潻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
* \detial 閿熸枻鎷烽敓鑺傛枻鎷烽敓绉哥鎷烽敓鏂ゆ嫹閿熸嵎锝忔嫹閫氶敓鏂ゆ嫹閿熷壙鐚存嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷锋寚閿熸枻鎷烽敓鏂ゆ嫹閿燂拷
*  \param  _data 鎸囬敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void queue_push(qdata _data)
{
    qsize pos = (que._head+1)%QUEUE_MAX_SIZE;
    if(pos!=que._tail)                                                //
    {
        que._data[que._head] = _data;
        que._head = pos;
    }
}

//
static void queue_pop(qdata* _data)
{
    if(que._tail!=que._head)
    {
        *_data = que._data[que._tail];
        que._tail = (que._tail+1)%QUEUE_MAX_SIZE;
    }
}

//
static qsize queue_size()
{
    return ((que._head+QUEUE_MAX_SIZE-que._tail)%QUEUE_MAX_SIZE);
}
/*! 
*  \brief
*  \param  cmd
*  \param  buf_len
*  \return
*/

/**
 * 时间：2020、12.03
 * 接收分析栈里的命令
 * 离线烧写器分为栈头、数据长度、编号、数据包和效验位
 *
 * **/
qsize queue_find_cmd(qdata *buffer,qsize buf_len)
{
    qsize cmd_size = 0;
    qdata _data = 0;

    while(queue_size()>0)
    {
        //
        queue_pop(&_data);

        if(cmd_pos==0&&_data!=CMD_HEAD)
        {
            continue;
        }
        //    LED2_ON;
        if(cmd_pos<buf_len)
            buffer[cmd_pos++] = _data;

        cmd_state = ((cmd_state<<8)|_data);


#if 1
        if(cmd_state==CMD_TAIL)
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
    return 0;
}
