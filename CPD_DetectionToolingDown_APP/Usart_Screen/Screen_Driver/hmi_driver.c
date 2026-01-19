/************************************閿熸枻鎷锋潈閿熸枻鎷烽敓鏂ゆ嫹********************************************
**                             閿熸枻鎷烽敓鎹疯揪鎷蜂娇閿熸枻鎷疯悕閿熸枻鎷烽敓鏂ゆ嫹钖伴敓鍓匡拷
**                             http://www.gz-dc.com
**-----------------------------------閿熶茎纭锋嫹閿熸枻鎷锋伅--------------------------------------------
** 閿熶茎纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹:   hmi_driver.c
** 閿熺潾闈╂嫹鏃堕敓鏂ゆ嫹:   2018-05-18
** 閿熶茎纭锋嫹璇撮敓鏂ゆ嫹:   閿熺煫浼欐嫹MCU閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
** 閿熸枻鎷烽敓鏂ゆ嫹鏀敓琛楋綇鎷�  Tel: 020-82186683  Email: hmi@gz-dc.com Web:www.gz-dc.com
--------------------------------------------------------------------------------------
----------------------------------------------------------------------------------------*/
#include "hmi_driver.h"
//#include <cstdint>
#include <stdint.h>
#include "ulitity.h"

#include "hmi_user_uart.h"
#include <unistd.h>

#define TX_8(P1) SEND_DATA((P1)&0xFF)                    //閿熸枻鎷烽敓閰电鎷烽敓鏂ゆ嫹閿熻鏂ゆ嫹
#define TX_8N(P,N) SendNU8((uint8 *)P,N)                 //閿熸枻鎷烽敓鏂ゆ嫹N閿熸枻鎷烽敓琛楁枻鎷�
#define TX_16(P1) TX_8((P1)>>8);TX_8(P1)                 //閿熸枻鎷烽敓鏂ゆ嫹16浣嶉敓鏂ゆ嫹閿熸枻鎷�
#define TX_16N(P,N) SendNU16((uint16 *)P,N)              //閿熸枻鎷烽敓鏂ゆ嫹N閿熸枻鎷�16浣嶉敓鏂ゆ嫹閿熸枻鎷�
#define TX_32(P1) TX_16((P1)>>16);TX_16((P1)&0xFFFF)     //閿熸枻鎷烽敓鏂ゆ嫹32浣嶉敓鏂ゆ嫹閿熸枻鎷�


#if(CRC16_ENABLE)    //CRC16_ENABLE

static uint16 _crc16 = 0xffff;
/*! 
*  \brief
*  \param buffer
*  \param n
*  \param pcrc
*/

#if 0   ////
void AddCRC16(uint8 *buffer,uint16 n,uint16 *pcrc)
{
    uint16 i,j,carry_flag,a;

    for (i=0; i<n; i++)
    {
        *pcrc=*pcrc^buffer[i];
        for (j=0; j<8; j++)
        {
            a=*pcrc;
            carry_flag=a&0x0001;
            *pcrc=*pcrc>>1;
            if (carry_flag==1)
                *pcrc=*pcrc^0xa001;
        }
    }
}
/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹娆犻敓鏂ゆ嫹閿熸枻鎷稢RC16鏍￠敓鏂ゆ嫹
*  \param buffer 閿熸枻鎷锋牎閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷疯崺閿熶茎鈹鎷峰ú顢㏑C16
*  \param n 閿熸枻鎷烽敓鎹风鎷烽敓楗猴綇鎷烽敓鏂ゆ嫹閿熸枻鎷稢RC16
*  \return 鏍￠敓鏂ゆ嫹閫氶敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹1閿熸枻鎷烽敓鏂ゆ嫹閿熸触杩斾紮鎷�0
*/

uint16 CheckCRC16(uint8 *buffer,uint16 n)
{
    uint16 crc0 = 0x0;
    uint16 crc1 = 0xffff;

    if(n>=2)
    {
        crc0 = ((buffer[n-2]<<8)|buffer[n-1]);
        AddCRC16(buffer,n-2,&crc1);
    }

    return (crc0==crc1);
}

#endif
/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹涓�閿熸枻鎷烽敓琛楁枻鎷�
*  \param  c 
*/
void SEND_DATA(uint8 c)
{
    AddCRC16(&c,1,&_crc16);   //enable 2020.09.28
    SendChar(c);
}
/*! 
*  \brief  甯уご
*/
void BEGIN_CMD()
{
    TX_8(0XEE);
    _crc16 = 0XFFFF;                      //閿熸枻鎷峰閿熸枻鎷烽敓鏂ゆ嫹CRC16
}
/*! 
*  \brief  甯у熬
*/
void END_CMD()
{
    uint16 crc16 = _crc16;  //2020.09.27  Cancel the efficacy
    TX_16(crc16);                  //enable 2020.09.28
    TX_32(0XFFFCFFFF);
}

#else//NO CRC16

#define SEND_DATA(P) SendChar(P)          //閿熸枻鎷烽敓鏂ゆ嫹涓�閿熸枻鎷烽敓琛楁枻鎷�
#define BEGIN_CMD() TX_8(0XEE)            //甯уご
#define END_CMD() TX_32(0XFFFCFFFF)       //甯у熬

#endif
/*! 
*  \brief  閿熸枻鎷锋椂
*  \param  n 閿熸枻鎷锋椂鏃堕敓鏂ゆ嫹(閿熸枻鎷烽敓璇崟浣�)
*/
void DelayMS(unsigned int n) 
{
    int i,j;  
    for(i = n;i>0;i--)
        for(j=1000;j>0;j--) ; 
}
/*! 
*  \brief  閿熸枻鎷烽敓鑺傚嚖鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓琛楀嚖鎷烽敓鏂ゆ嫹
*  \param  閿熻鍑ゆ嫹閿熸枻鎷�
*/
void SendStrings(uint8 *str)
{
    while(*str)
    {
        TX_8(*str);
        str++;
    }
}
/*! 
*  \brief  閿熸枻鎷烽敓鑺傚嚖鎷烽敓鏂ゆ嫹閿熸枻鎷種閿熸枻鎷烽敓琛楁枻鎷�
*  \param  閿熸枻鎷烽敓鏂ゆ嫹
*/
void SendNU8(uint8 *pData,uint16 nDataLen)
{
    uint16 i = 0;
    for (;i<nDataLen;++i)
    {
        TX_8(pData[i]);
    }
}
/*! 
*  \brief  閿熸枻鎷烽敓鑺傚嚖鎷烽敓鏂ゆ嫹閿熸枻鎷種閿熸枻鎷�16浣嶉敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  閿熸枻鎷烽敓鏂ゆ嫹
*/
void SendNU16(uint16 *pData,uint16 nDataLen)
{
    uint16 i = 0;
    for (;i<nDataLen;++i)
    {
        TX_16(pData[i]);
    }
}
/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void SetHandShake()
{
    BEGIN_CMD();
    TX_8(0x04);
    END_CMD();
}

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹鍓嶉敓鏂ゆ嫹鑹�
*  \param  color 鍓嶉敓鏂ゆ嫹鑹�
*/
void SetFcolor(uint16 color)
{
    BEGIN_CMD();
    TX_8(0x41);
    TX_16(color);
    END_CMD();
}
/*! 
*  \brief  閿熸枻鎷烽敓鐭唻鎷烽敓鏂ゆ嫹鑹�
*  \param  color 閿熸枻鎷烽敓鏂ゆ嫹鑹�
*/
void SetBcolor(uint16 color)
{
    BEGIN_CMD();
    TX_8(0x42);
    TX_16(color);
    END_CMD();
}
/*! 
*  \brief 閿熸枻鎷峰彇
*  \param  color 閿熸枻鎷烽敓鏂ゆ嫹鑹�
*/
void ColorPicker(uint8 mode, uint16 x,uint16 y)
{
    BEGIN_CMD();
    TX_8(0xA3);
    TX_8(mode);
    TX_16(x);
    TX_16(y);
    END_CMD();
}
/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*/
void GUI_CleanScreen()
{
    BEGIN_CMD();
    TX_8(0x01);
    END_CMD();
}
/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓琛楃》鎷烽敓锟�
*  \param  x_w 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  y_w 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void SetTextSpace(uint8 x_w, uint8 y_w)
{
    BEGIN_CMD();
    TX_8(0x43);
    TX_8(x_w);
    TX_8(y_w);
    END_CMD();
}
/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷风ず閿熸枻鎷烽敓鏂ゆ嫹
*  \param  enable 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  width 閿熸枻鎷烽敓锟�
*  \param  height 閿熺璁规嫹
*/
void SetFont_Region(uint8 enable,uint16 width,uint16 height)
{
    BEGIN_CMD();
    TX_8(0x45);
    TX_8(enable);
    TX_16(width);
    TX_16(height);
    END_CMD();
}
/*! 
*  \brief  閿熸枻鎷烽敓鐭櫢鎷烽敓鏂ゆ嫹鑹�
*  \param  fillcolor_dwon 閿熸枻鎷疯壊閿熼摪鏂ゆ嫹
*  \param  fillcolor_up 閿熸枻鎷疯壊閿熻緝鏂ゆ嫹
*/
void SetFilterColor(uint16 fillcolor_dwon, uint16 fillcolor_up)
{
    BEGIN_CMD();
    TX_8(0x44);
    TX_16(fillcolor_dwon);
    TX_16(fillcolor_up);
    END_CMD();
}

/*! 
*  \brief  閿熸枻鎷烽敓鐭櫢鎷烽敓鏂ゆ嫹鑹�
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  back 閿熸枻鎷疯壊閿熻緝鏂ゆ嫹
*  \param  font 閿熸枻鎷烽敓鏂ゆ嫹
*  \param  strings 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void DisText(uint16 x, uint16 y,uint8 back,uint8 font,uint8 *strings )
{
    BEGIN_CMD();
    TX_8(0x20);
    TX_16(x);
    TX_16(y);
    TX_8(back);
    TX_8(font);
    SendStrings(strings);
    END_CMD();
}
/*! 
*  \brief    閿熸枻鎷风ず閿熸枻鎷烽敓锟�
*  \param  enable 閿熻鍑ゆ嫹閿熸枻鎷风ず
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  width 閿熸枻鎷烽敓锟�
*  \param  height 閿熺璁规嫹
*/
void DisCursor(uint8 enable,uint16 x, uint16 y,uint8 width,uint8 height )
{
    BEGIN_CMD();
    TX_8(0x21);
    TX_8(enable);
    TX_16(x);
    TX_16(y);
    TX_8(width);
    TX_8(height);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷风ず鍏ㄩ敓鏂ゆ嫹鍥剧墖
*  \param  image_id 鍥剧墖閿熸枻鎷烽敓鏂ゆ嫹
*  \param  masken 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閫忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void DisFull_Image(uint16 image_id,uint8 masken)
{
    BEGIN_CMD();
    TX_8(0x31);
    TX_16(image_id);
    TX_8(masken);
    END_CMD();
}
/*! 
*  \brief      鎸囬敓鏂ゆ嫹浣嶉敓鏂ゆ嫹閿熸枻鎷风ず鍥剧墖
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  image_id 鍥剧墖閿熸枻鎷烽敓鏂ゆ嫹
*  \param  masken 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閫忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void DisArea_Image(uint16 x,uint16 y,uint16 image_id,uint8 masken)
{
    BEGIN_CMD();
    TX_8(0x32);
    TX_16(x);
    TX_16(y);
    TX_16(image_id);
    TX_8(masken);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷风ず閿熺煫纭锋嫹鍥剧墖
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  image_id 鍥剧墖閿熸枻鎷烽敓鏂ゆ嫹
*  \param  image_x 鍥剧墖閿熺煫纭锋嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  image_y 鍥剧墖閿熺煫纭锋嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  image_l 鍥剧墖閿熺煫纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  image_w 鍥剧墖閿熺煫纭锋嫹閿熺璁规嫹
*  \param  masken 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閫忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void DisCut_Image(uint16 x,uint16 y,uint16 image_id,uint16 image_x,uint16 image_y,uint16 image_l, uint16 image_w,uint8 masken)
{
    BEGIN_CMD();
    TX_8(0x33);
    TX_16(x);
    TX_16(y);
    TX_16(image_id);
    TX_16(image_x);
    TX_16(image_y);
    TX_16(image_l);
    TX_16(image_w);
    TX_8(masken);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷风ずGIF閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  flashimage_id 鍥剧墖閿熸枻鎷烽敓鏂ゆ嫹
*  \param  enable 閿熻鍑ゆ嫹閿熸枻鎷风ず
*  \param  playnum 閿熸枻鎷烽敓鑴氳揪鎷烽敓鏂ゆ嫹
*/
void DisFlashImage(uint16 x,uint16 y,uint16 flashimage_id,uint8 enable,uint8 playnum)
{
    BEGIN_CMD();
    TX_8(0x80);
    TX_16(x);
    TX_16(y);
    TX_16(flashimage_id);
    TX_8(enable);
    TX_8(playnum);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_Dot(uint16 x,uint16 y)
{
    BEGIN_CMD();
    TX_8(0x50);
    TX_16(x);
    TX_16(y);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_Line(uint16 x0, uint16 y0, uint16 x1, uint16 y1)
{
    BEGIN_CMD();
    TX_8(0x51);
    TX_16(x0);
    TX_16(y0);
    TX_16(x1);
    TX_16(y1);
    END_CMD();
}

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  mode 妯″紡
*  \param  dot 閿熸枻鎷烽敓鎹风鎷�
*  \param  dot_cnt 閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_ConDots(uint8 mode,uint16 *dot,uint16 dot_cnt)
{
    BEGIN_CMD();
    TX_8(0x63);
    TX_8(mode);
    TX_16N(dot,dot_cnt*2);
    END_CMD();
}

/*! 
*  \brief   x閿熸枻鎷烽敓鏂ゆ嫹鏌撻敓缁炵櫢鎷烽敓瑙掑府鎷烽敓缂搭偓鎷烽敓鏂ゆ嫹閿燂拷
*  \param  x 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  x_space 閿熸枻鎷烽敓鏂ゆ嫹
*  \param  dot_y  涓�閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  dot_cnt  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿燂拷
*/
void GUI_ConSpaceDots(uint16 x,uint16 x_space,uint16 *dot_y,uint16 dot_cnt)
{
    BEGIN_CMD();
    TX_8(0x59);
    TX_16(x);
    TX_16(x_space);
    TX_16N(dot_y,dot_cnt);
    END_CMD();
}
/*! 
*  \brief   閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍋忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍓嶉敓鏂ゆ嫹鑹查敓鏂ゆ嫹閿熸枻鎷�
*  \param  x 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  y 閿熸嵎鎾呮嫹閿熸枻鎷�
*  \param  dot_offset  鍋忛敓鏂ゆ嫹閿熸枻鎷�
*  \param  dot_cnt  鍋忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void GUI_FcolorConOffsetDots(uint16 x,uint16 y,uint16 *dot_offset,uint16 dot_cnt)
{
    BEGIN_CMD();
    TX_8(0x75);
    TX_16(x);
    TX_16(y);
    TX_16N(dot_offset,dot_cnt);
    END_CMD();
}
/*! 
*  \brief   閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍋忛敓鏂ゆ嫹閿熸枻鎷烽敓鐭唻鎷烽敓鏂ゆ嫹鑹查敓鏂ゆ嫹閿熸枻鎷�
*  \param  x 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  y 閿熸嵎鎾呮嫹閿熸枻鎷�
*  \param  dot_offset  鍋忛敓鏂ゆ嫹閿熸枻鎷�
*  \param  dot_cnt  鍋忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void GUI_BcolorConOffsetDots(uint16 x,uint16 y,uint8 *dot_offset,uint16 dot_cnt)
{
    BEGIN_CMD();
    TX_8(0x76);
    TX_16(x);
    TX_16(y);
    TX_16N(dot_offset,dot_cnt);
    END_CMD();
}
/*! 
*  \brief  閿熺殕璁规嫹閿熸枻鎷烽敓鑺傛唻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  enable 浣块敓鏂ゆ嫹
*  \param  bl_off_level 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  bl_on_level  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  bl_on_time  鍋忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void SetPowerSaving(uint8 enable, uint8 bl_off_level, uint8 bl_on_level, uint8  bl_on_time)
{
    BEGIN_CMD();
    TX_8(0x77);
    TX_8(enable);
    TX_8(bl_off_level);
    TX_8(bl_on_level);
    TX_8(bl_on_time);
    END_CMD();
}
/*! 
*  \brief  閿熸枻鎷烽敓鐙¤鎷烽敓渚ヨ鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰墠閿熸枻鎷疯壊閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  dot  閿熸枻鎷烽敓鏂ゆ嫹閿燂拷
*  \param  dot_cnt  鍋忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void GUI_FcolorConDots(uint16 *dot,uint16 dot_cnt)
{
    BEGIN_CMD();
    TX_8(0x68);
    TX_16N(dot,dot_cnt*2);
    END_CMD();
}
/*! 
*  \brief  閿熸枻鎷烽敓鐙¤鎷烽敓渚ヨ鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熺煫鎲嬫嫹閿熸枻鎷疯壊閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  dot  閿熸枻鎷烽敓鏂ゆ嫹閿燂拷
*  \param  dot_cnt  鍋忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void GUI_BcolorConDots(uint16 *dot,uint16 dot_cnt)
{
    BEGIN_CMD();
    TX_8(0x69);
    TX_16N(dot,dot_cnt*2);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰渾
*  \param  x0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  r 閿熻寰�
*/
void GUI_Circle(uint16 x, uint16 y, uint16 r)
{
    BEGIN_CMD();
    TX_8(0x52);
    TX_16(x);
    TX_16(y);
    TX_16(r);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷峰疄閿熸枻鎷峰渾
*  \param  x0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  r 閿熻寰�
*/
void GUI_CircleFill(uint16 x, uint16 y, uint16 r)
{
    BEGIN_CMD();
    TX_8(0x53);
    TX_16(x);
    TX_16(y);
    TX_16(r);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  x0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  r 閿熻寰�
*  \param  sa 閿熸枻鎷峰閿熻璁规嫹
*  \param  ea 閿熸枻鎷锋閿熻璁规嫹
*/
void GUI_Arc(uint16 x,uint16 y, uint16 r,uint16 sa, uint16 ea)
{
    BEGIN_CMD();
    TX_8(0x67);
    TX_16(x);
    TX_16(y);
    TX_16(r);
    TX_16(sa);
    TX_16(ea);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熶茎鎾呮嫹閿熸枻鎷�
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_Rectangle(uint16 x0, uint16 y0, uint16 x1,uint16 y1 )
{
    BEGIN_CMD();
    TX_8(0x54);
    TX_16(x0);
    TX_16(y0);
    TX_16(x1);
    TX_16(y1);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷峰疄閿熶茎鎾呮嫹閿熸枻鎷�
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_RectangleFill(uint16 x0, uint16 y0, uint16 x1,uint16 y1 )
{
    BEGIN_CMD();
    TX_8(0x55);
    TX_16(x0);
    TX_16(y0);
    TX_16(x1);
    TX_16(y1);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍦�
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_Ellipse(uint16 x0, uint16 y0, uint16 x1,uint16 y1 )
{
    BEGIN_CMD();
    TX_8(0x56);
    TX_16(x0);
    TX_16(y0);
    TX_16(x1);
    TX_16(y1);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷峰疄閿熸枻鎷烽敓鏂ゆ嫹鍦�
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_EllipseFill(uint16 x0, uint16 y0, uint16 x1,uint16 y1 )
{
    BEGIN_CMD();
    TX_8(0x57);
    TX_16(x0);
    TX_16(y0);
    TX_16(x1);
    TX_16(y1);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void SetBackLight(uint8 light_level)
{
    BEGIN_CMD();
    TX_8(0x60);
    TX_8(light_level);
    END_CMD();
}

/*! 
*  \brief   閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \time  time 閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鏂ゆ嫹(閿熸枻鎷烽敓璇崟浣�)
*/
void SetBuzzer(uint8 time)
{
    BEGIN_CMD();
    TX_8(0x61);
    TX_8(time);
    END_CMD();
}

void GUI_AreaInycolor(uint16 x0, uint16 y0, uint16 x1,uint16 y1 )
{
    BEGIN_CMD();
    TX_8(0x65);
    TX_16(x0);
    TX_16(y0);
    TX_16(x1);
    TX_16(y1);
    END_CMD();
}
/*! 
*  \brief   閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param enable 閿熸枻鎷烽敓鏂ゆ嫹浣块敓鏂ゆ嫹
*  \param beep_on 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param work_mode 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹妯″紡閿熸枻鎷�0閿熸枻鎷烽敓閾版拝鎷烽敓杈冭揪鎷烽敓鏂ゆ嫹1閿熺即鍖℃嫹閿熸枻鎷烽敓杈冭揪鎷烽敓鏂ゆ嫹2閿熸枻鎷烽敓鏂ゆ嫹閿熻緝杈炬嫹閿熸枻鎷烽敓鏂ゆ嫹鍊奸敓鏂ゆ嫹3閿熸枻鎷烽敓閾扮尨鎷烽敓缂村尅鎷烽敓鏂ゆ嫹閿熻緝杈炬嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param press_calibration 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿燂拷20閿熸枻鎷锋牎鍑嗛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�0閿熸枻鎷烽敓鐭綇鎷�1閿熸枻鎷烽敓鏂ゆ嫹
*/
void SetTouchPaneOption(uint8 enbale,uint8 beep_on,uint8 work_mode,uint8 press_calibration)
{
    uint8 options = 0;

    if(enbale)
        options |= 0x01;
    if(beep_on)
        options |= 0x02;
    if(work_mode)
        options |= (work_mode<<2);
    if(press_calibration)
        options |= (press_calibration<<5);

    BEGIN_CMD();
    TX_8(0x70);
    TX_8(options);
    END_CMD();
}
/*! 
*  \brief   鏍″噯閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void CalibrateTouchPane()
{
    BEGIN_CMD();
    TX_8(0x72);
    END_CMD();
}
/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void TestTouchPane()
{
    BEGIN_CMD();
    TX_8(0x73);
    END_CMD();
}

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熷�熷閿熸枻鎷烽敓鐭綇鎷烽敓鏂ゆ嫹閿熸枻鎷蜂箣閿熸枻鎷烽敓鏂ゆ嫹瑕侀敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熺潾鏀硅鎷烽敓鏂ゆ嫹閿熺粸鈽呮嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹寮�
*/
void LockDeviceConfig(void)
{
    BEGIN_CMD();
    TX_8(0x09);
    TX_8(0xDE);
    TX_8(0xED);
    TX_8(0x13);
    TX_8(0x31);
    END_CMD();
}

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熷�熷閿熸枻鎷烽敓鏂ゆ嫹
*/
void UnlockDeviceConfig(void)
{
    BEGIN_CMD();
    TX_8(0x08);
    TX_8(0xA5);
    TX_8(0x5A);
    TX_8(0x5F);
    TX_8(0xF5);
    END_CMD();
}
/*! 
*  \brief    閿熺潾鏀硅揪鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓渚ヨ鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \details  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽�夐敓绛嬭寖鍥碵0~14]閿熸枻鎷烽敓鏂ゆ嫹搴斿疄閿熺粸璇ф嫹閿熸枻鎷烽敓鏂ゆ嫹
{1200,2400,4800,9600,19200,38400,57600,115200,1000000,2000000,218750,437500,875000,921800,2500000}
*  \param  option 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽�夐敓鏂ゆ嫹
*/
void SetCommBps(uint8 option)
{
    BEGIN_CMD();
    TX_8(0xA0);
    TX_8(option);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鐭鎷峰墠鍐欓敓鏂ゆ嫹鍥鹃敓鏂ゆ嫹
*  \details  涓�閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰疄閿熸枻鎷峰弻閿熸枻鎷烽敓鏂ゆ嫹鏁堥敓鏂ゆ嫹(閿熸枻鎷峰浘鏃堕敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鐑�)閿熸枻鎷�
*  \details  uint8 layer = 0;
*  \details  WriteLayer(layer);   閿熸枻鎷烽敓鏂ゆ嫹鍐欓敓鏂ゆ嫹閿燂拷
*  \details  ClearLayer(layer);   浣垮浘閿熸枻鎷烽敓閰甸潻鎷烽敓锟�
*  \details  閿熸枻鎷烽敓鎻箤纰夋嫹璋㈤敓閰佃淳闈╂嫹閿燂拷
*  \details  DisText(100,100,0,4,"hello hmi!!!");
*  \details  DisplyLayer(layer);  閿熷彨浼欐嫹閿熸枻鎷风ず閿熸枻鎷�
*  \details  layer = (layer+1)%2; 鍙岄敓鏂ゆ嫹閿熸枻鎷烽敓鍙紮鎷�
*  \see DisplyLayer
*  \see ClearLayer
*  \param  layer 鍥鹃敓鏂ゆ嫹閿熸枻鎷�
*/
void WriteLayer(uint8 layer)
{
    BEGIN_CMD();
    TX_8(0xA1);
    TX_8(layer);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鐭鎷峰墠閿熸枻鎷风ず鍥鹃敓鏂ゆ嫹
*  \param  layer 鍥鹃敓鏂ゆ嫹閿熸枻鎷�
*/
void DisplyLayer(uint8 layer)
{
    BEGIN_CMD();
    TX_8(0xA2);
    TX_8(layer);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹鍥鹃敓鏂ゆ嫹
*  \param  src_layer 鍘熷鍥鹃敓鏂ゆ嫹
*  \param  dest_layer 鐩敓鏂ゆ嫹鍥鹃敓鏂ゆ嫹
*/
void CopyLayer(uint8 src_layer,uint8 dest_layer)
{
    BEGIN_CMD();
    TX_8(0xA4);
    TX_8(src_layer);
    TX_8(dest_layer);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓閰电》鎷锋倴顑ラ泧纭锋嫹閿熸枻鎷烽敓閰甸潻鎷烽敓锟�
*  \param  layer 鍥鹃敓鏂ゆ嫹閿熸枻鎷�
*/
void ClearLayer(uint8 layer)
{
    BEGIN_CMD();
    TX_8(0x05);
    TX_8(layer);
    END_CMD();
}

void GUI_DispRTC(uint8 enable,uint8 mode,uint8 font,uint16 color,uint16 x,uint16 y)
{
    BEGIN_CMD();
    TX_8(0x85);
    TX_8(enable);
    TX_8(mode);
    TX_8(font);
    TX_16(color);
    TX_16(x);
    TX_16(y);
    END_CMD();
}
/*! 
*  \brief  鍐欓敓鏂ゆ嫹閿熸嵎纰夋嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐭紮鎷烽敓鑺ュ偍閿熸枻鎷�
*  \param  startAddress 閿熸枻鎷峰閿熸枻鎷峰潃
*  \param  length 閿熻鏂ゆ嫹閿熸枻鎷�
*  \param  _data 閿熸枻鎷峰啓閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*/
void WriteUserFlash(uint32 startAddress,uint16 length,uint8 *_data)
{
    BEGIN_CMD();
    TX_8(0x87);
    TX_32(startAddress);
    TX_8N(_data,length);
    END_CMD();
}
/*! 
*  \brief  閿熸帴杈炬嫹閿熸枻鎷烽敓鏂ゆ嫹閿熺煫浼欐嫹閿熻姤鍌ㄩ敓鏂ゆ嫹閿熸枻鎷峰彇閿熸枻鎷烽敓鏂ゆ嫹
*  \param  startAddress 閿熸枻鎷峰閿熸枻鎷峰潃
*  \param  length 閿熻鏂ゆ嫹閿熸枻鎷�
*/
void ReadUserFlash(uint32 startAddress,uint16 length)
{
    BEGIN_CMD();
    TX_8(0x88);
    TX_32(startAddress);
    TX_16(length);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷峰彇閿熸枻鎷峰墠閿熸枻鎷烽敓鏂ゆ嫹
*/
void GetScreen(uint16 screen_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x01);
    TX_16(screen_id);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鐭鎷峰墠閿熸枻鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*/
void SetScreen(uint16 screen_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x00);
    TX_16(screen_id);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹\閿熸枻鎷烽敓鐭紮鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*  \details 閿熸枻鎷烽敓鏂ゆ嫹\閿熸枻鎷烽敓鏂ゆ嫹涓�閿熸枻鎷峰暐閿熺粸鐧告嫹鑼敓鏂ゆ嫹閿熸枻鎷疯瘨閿熸枻鎷烽敓鏂ゆ嫹閿熷壙闈╂嫹閿熸枻鎷烽敓鏂ゆ嫹鍒烽敓鏂ゆ嫹閿熷姭璁规嫹
*  \details 閿熺煫鍑ゆ嫹閿熸枻鎷�
*	\details SetScreenUpdateEnable(0);//閿熸枻鎷锋閿熸枻鎷烽敓鏂ゆ嫹
*	\details 涓�绯婚敓鍙潻鎷烽敓閾颁紮鎷烽敓鏂ゆ嫹閿熻闈╂嫹閿燂拷
*	\details SetScreenUpdateEnable(1);//閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  enable 0閿熸枻鎷烽敓鐭綇鎷�1閿熸枻鎷烽敓鏂ゆ嫹
*/
void SetScreenUpdateEnable(uint8 enable)
{
    BEGIN_CMD();
    TX_8(0xB3);
    TX_8(enable);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鐭帶纭锋嫹閿熸枻鎷烽敓璇劍閿熸枻鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  focus 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷疯櫌鐧告嫹閿燂拷
*/
void SetControlFocus(uint16 screen_id,uint16 control_id,uint8 focus)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x02);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(focus);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷风ず\閿熸枻鎷烽敓鎴帶纭锋嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  visible 閿熻鍑ゆ嫹閿熸枻鎷风ず
*/
void SetControlVisiable(uint16 screen_id,uint16 control_id,uint8 visible)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x03);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(visible);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鐭揪鎷烽敓鏂ゆ嫹閿熸埅纭锋嫹浣块敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  enable 閿熸埅纭锋嫹閿熻鍑ゆ嫹浣块敓鏂ゆ嫹
*/
void SetControlEnable(uint16 screen_id,uint16 control_id,uint8 enable)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x04);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(enable);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鐭府鎷烽挳鐘舵��
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷烽挳鐘舵��
*/
void SetButtonValue(uint16 screen_id,uint16 control_id,uint8 state)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(state);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熶茎鎲嬫嫹鍊�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  str 閿熶茎鎲嬫嫹鍊�
*/
void SetTextValue(uint16 screen_id,uint16 control_id, uint8 *str)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    SendStrings(str);
    END_CMD();
}

#if FIRMWARE_VER>=908
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熶茎鎲嬫嫹涓洪敓鏂ゆ嫹閿熸枻鎷峰�奸敓鏂ゆ嫹瑕侀敓鏂ゆ嫹FIRMWARE_VER>=908
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熶茎鎲嬫嫹閿熸枻鎷峰��
*  \param  sign 0-閿熺潾鍑ゆ嫹閿熻剼锝忔嫹1-閿熷彨鍑ゆ嫹閿熸枻鎷�
*  \param  fill_zero 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷锋椂閿熸枻鎷峰棖鐧告嫹閿燂拷
*/
void SetTextInt32(uint16 screen_id,uint16 control_id,uint32 value,uint8 sign,uint8 fill_zero)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x07);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(sign?0X01:0X00);
    TX_8((fill_zero&0x0f)|0x80);
    TX_32(value);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熶茎鎲嬫嫹閿熸枻鎷烽敓鏂ゆ嫹閿熼ズ闈╂嫹閿熸枻鎷峰�奸敓鏂ゆ嫹瑕侀敓鏂ゆ嫹FIRMWARE_VER>=908
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熶茎鎲嬫嫹閿熸枻鎷峰��
*  \param  precision 灏忛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹
*  \param  show_zeros 涓�1鏃堕敓鏂ゆ嫹閿熸枻鎷风ず鏈熬0
*/
void SetTextFloat(uint16 screen_id,uint16 control_id,float value,uint8 precision,uint8 show_zeros)
{
    uint8 i = 0;

    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x07);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(0x02);
    TX_8((precision&0x0f)|(show_zeros?0x80:0x00));

    for (i=0;i<4;++i)
    {
	 //閿熸枻鎷疯閿熸枻鎷烽敓琛楄揪鎷峰皬閿熸枻鎷�
#if(0)
		TX_8(((uint8 *)&value)[i]);
#else
		TX_8(((uint8 *)&value)[3-i]);
#endif
    }

    END_CMD();
}

#endif
/*! 
*  \brief      閿熸枻鎷烽敓鐭枻鎷烽敓鏂ゆ嫹鍊�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void SetProgressValue(uint16 screen_id,uint16 control_id,uint32 value)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    TX_32(value);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熻鎲嬫嫹鍊�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void SetMeterValue(uint16 screen_id,uint16 control_id,uint32 value)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    TX_32(value);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熻鎲嬫嫹鍊�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 鍥剧墖閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void Set_picMeterValue(uint16 screen_id,uint16 control_id,uint16 value)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    TX_16(value);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鐭紮鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/

void SetSliderValue(uint16 screen_id,uint16 control_id,uint32 value)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    TX_32(value);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閫夐敓鏂ゆ嫹涓堕敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  item 閿熸枻鎷峰墠閫夐敓鏂ゆ嫹
*/
void SetSelectorValue(uint16 screen_id,uint16 control_id,uint8 item)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(item);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷峰彇閿熸埅纭锋嫹鍊�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void GetControlValue(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x11);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}

/*! 
*  \brief      閿熸枻鎷峰閿熸枻鎷烽敓鑴氳鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void AnimationStart(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x20);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}

/*! 
*  \brief      鍋滄閿熸枻鎷烽敓鑴氳鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void AnimationStop(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x21);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
/*! 
*  \brief      閿熸枻鎷峰仠閿熸枻鎷烽敓鑴氳鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void AnimationPause(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x22);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熺嫛璁规嫹甯�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  frame_id 甯D
*/
void AnimationPlayFrame(uint16 screen_id,uint16 control_id,uint8 frame_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x23);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(frame_id);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷蜂竴甯�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void AnimationPlayPrev(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x24);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷蜂竴甯�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void AnimationPlayNext(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x25);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓绔帶纭锋嫹-閿熸枻鎷烽敓閰殿煉鎷烽敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*  \param  color 閿熸枻鎷疯壊
*/
void GraphChannelAdd(uint16 screen_id,uint16 control_id,uint8 channel,uint16 color)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x30);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(channel);
    TX_16(color);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓绔帶纭锋嫹-鍒犻敓鏂ゆ嫹閫氶敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void GraphChannelDel(uint16 screen_id,uint16 control_id,uint8 channel)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x31);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(channel);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓绔帶纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*  \param  pData 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  nDataLen 閿熸枻鎷烽敓鎹烽潻鎷烽敓鏂ゆ嫹
*/
void GraphChannelDataAdd(uint16 screen_id,uint16 control_id,uint8 channel,uint8 *pData,uint16 nDataLen)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x32);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(channel);
    TX_16(nDataLen);
    TX_8N(pData,nDataLen);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓绔帶纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void GraphChannelDataClear(uint16 screen_id,uint16 control_id,uint8 channel)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x33);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(channel);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓绔帶纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰浘閿熸枻鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  x_offset 姘村钩鍋忛敓鏂ゆ嫹
*  \param  x_mul 姘村钩閿熸枻鎷烽敓鏂ゆ嫹绯婚敓鏂ゆ嫹
*  \param  y_offset 閿熸枻鎷风洿鍋忛敓鏂ゆ嫹
*  \param  y_mul 閿熸枻鎷风洿閿熸枻鎷烽敓鏂ゆ嫹绯婚敓鏂ゆ嫹
*/
void GraphSetViewport(uint16 screen_id,uint16 control_id,int16 x_offset,uint16 x_mul,int16 y_offset,uint16 y_mul)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x34);
    TX_16(screen_id);
    TX_16(control_id);
    TX_16(x_offset);
    TX_16(x_mul);
    TX_16(y_offset);
    TX_16(y_mul);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷峰閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*/
void BatchBegin(uint16 screen_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x12);
    TX_16(screen_id);
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓閾板府鎷烽挳閿熸埅纭锋嫹
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void BatchSetButtonValue(uint16 control_id,uint8 state)
{
    TX_16(control_id);
    TX_16(1);
    TX_8(state);
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓閾版枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鎴》鎷�
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void BatchSetProgressValue(uint16 control_id,uint32 value)
{
    TX_16(control_id);
    TX_16(4);
    TX_32(value);
}

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓閾颁紮鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鎴》鎷�
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void BatchSetSliderValue(uint16 control_id,uint32 value)
{
    TX_16(control_id);
    TX_16(4);
    TX_32(value);
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熻鎲嬫嫹涓堕敓锟�
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void BatchSetMeterValue(uint16 control_id,uint32 value)
{
    TX_16(control_id);
    TX_16(4);
    TX_32(value);
}
/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
uint32 GetStringLen(uint8 *str)
{
    uint8 *p = str;
    while(*str)
    {
        str++;
    }

    return (str-p);
} 
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熶茎鎲嬫嫹閿熸埅纭锋嫹
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  strings 閿熻鍑ゆ嫹閿熸枻鎷�
*/
void BatchSetText(uint16 control_id,uint8 *strings)
{
    TX_16(control_id);
    TX_16(GetStringLen(strings));
    SendStrings(strings);
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓閾拌鎷烽敓鏂ゆ嫹\鍥鹃敓鏂ゆ嫹涓堕敓锟�
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  frame_id 甯D
*/
void BatchSetFrame(uint16 control_id,uint16 frame_id)
{
    TX_16(control_id);
    TX_16(2);
    TX_16(frame_id);
}

#if FIRMWARE_VER>=908

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐭帶纭锋嫹閿熺即纭锋嫹
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  visible 甯D
*/
void BatchSetVisible(uint16 control_id,uint8 visible)
{
    TX_16(control_id);
    TX_8(1);
    TX_8(visible);
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐭帶纭锋嫹浣块敓鏂ゆ嫹
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  enable 甯D
*/
void BatchSetEnable(uint16 control_id,uint8 enable)
{
    TX_16(control_id);
    TX_8(2);
    TX_8(enable);
}

#endif
/*! 
*  \brief    閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void BatchEnd()
{
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鐭鎷烽敓鏂ゆ嫹鏃堕敓鎴》鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  timeout 閿熸枻鎷烽敓鏂ゆ嫹鏃�(閿熸枻鎷�)
*/
void SeTimer(uint16 screen_id,uint16 control_id,uint32 timeout)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x40);
    TX_16(screen_id);
    TX_16(control_id);
    TX_32(timeout);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鎴》鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void StartTimer(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x41);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
/*! 
*  \brief     鍋滄閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鎴》鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void StopTimer(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x42);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷峰仠閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鎴》鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void PauseTimer(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x44);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鐭帶纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹鑹�
*  \details  鏀敓琛楁帶纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓渚ユ唻鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  color 閿熸枻鎷烽敓鏂ゆ嫹鑹�
*/
void SetControlBackColor(uint16 screen_id,uint16 control_id,uint16 color)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x18);
    TX_16(screen_id);
    TX_16(control_id);
    TX_16(color);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鐭帶纭锋嫹鍓嶉敓鏂ゆ嫹鑹�
* \details  鏀敓琛楁帶纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  color 鍓嶉敓鏂ゆ嫹鑹�
*/
void SetControlForeColor(uint16 screen_id,uint16 control_id,uint16 color)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x19);
    TX_16(screen_id);
    TX_16(control_id);
    TX_16(color);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷风ず\閿熸枻鎷烽敓鎴鎷烽敓鏂ゆ嫹閿熷壙纰夋嫹閿熸埅纭锋嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  show 閿熻鍑ゆ嫹閿熸枻鎷风ず閿熸枻鎷蜂负0鏃秄ocus_control_id閿熸枻鎷锋晥
*  \param  focus_control_id 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓渚ユ唻鎷烽敓鎴》鎷�(閿熷壙纰夋嫹閿熸埅纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹璋嬮敓鏂ゆ嫹涓堕敓锟�)
*/
void ShowPopupMenu(uint16 screen_id,uint16 control_id,uint8 show,uint16 focus_control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x13);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(show);
    TX_16(focus_control_id);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷风ず\閿熸枻鎷烽敓鏂ゆ嫹绯荤粺閿熸枻鎷烽敓鏂ゆ嫹
*  \param  show 0閿熸枻鎷烽敓鎴綇鎷�1閿熸枻鎷风ず
*  \param  x 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷风ず浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷风ず浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  type 0灏忛敓鏂ゆ嫹閿熸暀锝忔嫹1鍏ㄩ敓鏂ゆ嫹閿熸枻鎷�
*  \param  option 0閿熸枻鎷烽敓鏂ゆ嫹閿熻鍑ゆ嫹閿熸枻鎷�1閿熸枻鎷烽敓璇紝2鏃堕敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  max_len 閿熸枻鎷烽敓鏂ゆ嫹褰曢敓鏂ゆ嫹閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void ShowKeyboard(uint8 show,uint16 x,uint16 y,uint8 type,uint8 option,uint8 max_len)
{
    BEGIN_CMD();
    TX_8(0x86);
    TX_8(show);
    TX_16(x);
    TX_16(y);
    TX_8(type);
    TX_8(option);
    TX_8(max_len);
    END_CMD();
}

#if FIRMWARE_VER>=921
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  ui_lang 閿熺煫浼欐嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹0~9
*  \param  sys_lang 绯荤粺閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹-0閿熸枻鎷烽敓渚ワ綇鎷�1鑻遍敓鏂ゆ嫹
*/
void SetLanguage(uint8 ui_lang,uint8 sys_lang)
{
    uint8 lang = ui_lang;
    if(sys_lang)    lang |= 0x80;

    BEGIN_CMD();
    TX_8(0xC1);
    TX_8(lang);
    TX_8(0xC1+lang);//鏍￠敓浠嬶紝閿熸枻鎷锋閿熸枻鎷烽敓鏂ゆ嫹閿熺潾闈╂嫹閿熸枻鎷烽敓鏂ゆ嫹
    END_CMD();
}
#endif


#if FIRMWARE_VER>=921
/*! 
*  \brief     閿熸枻鎷峰閿熸枻鎷烽敓鏂ゆ嫹涓堕敓鏂ゆ嫹閿熻纰夋嫹閿熺唇LASH
*  \param  version 閿熸枻鎷烽敓鎹风増鏈敓鑴氾綇鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鎸囬敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹16浣嶄负閿熸枻鎷烽敓鑺ユ湰閿熻剼锝忔嫹閿熸枻鎷�16浣嶄负閿熻娇鐗堟湰閿熸枻鎷�
*  \param  address 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐭紮鎷烽敓鑺ュ偍閿熸枻鎷烽敓渚ヨ揪鎷疯閿熻鍑ゆ嫹閿熼樁顫嫹閿熸枻鎷锋閿熸枻鎷峰潃閿熸埅纰夋嫹閿熸枻鎷烽敓鏂ゆ嫹绐�
*/
void FlashBeginSaveControl(uint32 version,uint32 address)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0xAA);
    TX_32(version);
    TX_32(address);
}

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹鏌愰敓鏂ゆ嫹閿熸埅纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹鍊奸敓鏂ゆ嫹FLASH
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void FlashSaveControl(uint16 screen_id,uint16 control_id)
{
    TX_16(screen_id);
    TX_16(control_id);
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹鏌愰敓鏂ゆ嫹閿熸埅纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹鍊奸敓鏂ゆ嫹FLASH
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void FlashEndSaveControl()
{
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷稦LASH閿熷彨鎭㈤潻鎷烽敓鎴》鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  version 閿熸枻鎷烽敓鎹风増鏈敓鑴氾綇鎷烽敓鏂ゆ嫹閿熻姤鏈敓鑴氭唻鎷烽敓鏂ゆ嫹閿熸枻鎷峰ú鈶瑰竵浼欐嫹鎷㈤敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓缁炑嶆嫹閿燂拷
*  \param  address 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐭紮鎷烽敓鑺ュ偍閿熸枻鎷烽敓渚ヨ揪鎷疯閿熻锟�
*/
void FlashRestoreControl(uint32 version,uint32 address)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0xAB);
    TX_32(version);
    TX_32(address);
    END_CMD();
}

#endif

#if FIRMWARE_VER>=921
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓绔鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍊�(閿熸枻鎷烽敓琛楄妭锝忔嫹uint8閿熸枻鎷穒nt8)
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void HistoryGraph_SetValueInt8(uint16 screen_id,uint16 control_id,uint8 *value,uint8 channel)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x60);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8N(value,channel);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓绔鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍊�(鍙岄敓琛楄妭锝忔嫹uint16閿熸枻鎷穒nt16)
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void HistoryGraph_SetValueInt16(uint16 screen_id,uint16 control_id,uint16 *value,uint8 channel)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x60);
    TX_16(screen_id);
    TX_16(control_id);
    TX_16N(value,channel);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓绔鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍊�(閿熸枻鎷烽敓琛楄妭锝忔嫹uint32閿熸枻鎷穒nt32)
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void HistoryGraph_SetValueInt32(uint16 screen_id,uint16 control_id,uint32 *value,uint8 channel)
{
    uint8 i = 0;

    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x60);
    TX_16(screen_id);
    TX_16(control_id);

    for (;i<channel;++i)
    {
        TX_32(value[i]);
    }

    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓绔鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍊�(閿熸枻鎷烽敓鏂ゆ嫹閿熼ズ闈╂嫹閿熸枻鎷烽敓鏂ゆ嫹)
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void HistoryGraph_SetValueFloat(uint16 screen_id,uint16 control_id,float *value,uint8 channel)
{
    uint8 i = 0;
    uint32 tmp = 0;

    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x60);
    TX_16(screen_id);
    TX_16(control_id);

    for (;i<channel;++i)
    {
        tmp = *(uint32 *)(value+i);
        TX_32(tmp);
    }

    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷锋閿熸枻鎷峰彶閿熸枻鎷烽敓绔鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  enable 0-閿熸枻鎷锋閿熸枻鎷�1-閿熸枻鎷烽敓鏂ゆ嫹
*/
void HistoryGraph_EnableSampling(uint16 screen_id,uint16 control_id,uint8 enable)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x61);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(enable);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷风ず閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍙查敓鏂ゆ嫹閿熸枻鎷烽�氶敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*  \param  show 0-閿熸枻鎷烽敓鎴綇鎷�1-閿熸枻鎷风ず
*/
void HistoryGraph_ShowChannel(uint16 screen_id,uint16 control_id,uint8 channel,uint8 show)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x62);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(channel);
    TX_8(show);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鎴掗暱閿熸枻鎷�(閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�)
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  sample_count 涓�閿熸枻鎷烽敓鏂ゆ嫹绀洪敓渚ヨ鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void HistoryGraph_SetTimeLength(uint16 screen_id,uint16 control_id,uint16 sample_count)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x63);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(0x00);
    TX_16(sample_count);
    END_CMD();
}

/*! 
*  \brief     閿熸枻鎷峰彶閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鑴氱鎷峰叏閿熸枻鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void HistoryGraph_SetTimeFullScreen(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x63);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(0x01);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鑴氭唻鎷烽敓鏂ゆ嫹绯婚敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  zoom 閿熸枻鎷烽敓鑴氱櫨鍒嗘唻鎷�(zoom>100%鏃舵按骞抽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹灏忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熻剼杈炬嫹)
*  \param  max_zoom 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐙★綇鎷蜂竴閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓缁炴拝鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿燂拷
*  \param  min_zoom 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐙★綇鎷蜂竴閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹绀洪敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void HistoryGraph_SetTimeZoom(uint16 screen_id,uint16 control_id,uint16 zoom,uint16 max_zoom,uint16 min_zoom)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x63);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(0x02);
    TX_16(zoom);
    TX_16(max_zoom);
    TX_16(min_zoom);
    END_CMD();
}

#endif

#if SD_FILE_EN
/*! 
*  \brief     閿熸枻鎷烽敓绲奃閿熸枻鎷烽敓瑙掑嚖鎷烽敓鏂ゆ嫹閿燂拷
*/
void SD_IsInsert(void)
{
    BEGIN_CMD();
    TX_8(0x36);
    TX_8(0x01);
    END_CMD();
}
/*! 
*  \brief     閿熸触寮�鎴栧垱鏂ゆ嫹閿熶茎纭锋嫹
*  \param  filename 閿熶茎纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹(閿熸枻鎷稟SCII閿熸枻鎷烽敓鏂ゆ嫹)
*  \param  mode 妯″紡閿熸枻鎷烽敓鏂ゆ嫹閫夐敓鏂ゆ嫹閿熶茎锛枻鎷烽敓鏂ゆ嫹閿熺唇A_XXXX
*/
void SD_CreateFile(uint8 *filename,uint8 mode)
{
    BEGIN_CMD();
    TX_8(0x36);
    TX_8(0x05);
    TX_8(mode);
    SendStrings(filename);
    END_CMD();
}
/*! 
*  \brief     閿熺殕纰夋嫹鍓嶆椂閿熸垝鍒涢敓鏂ゆ嫹閿熶茎纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�:20161015083000.txt
*  \param  ext 閿熶茎纭锋嫹閿熸枻鎷风紑閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷� txt
*/
void SD_CreateFileByTime(uint8 *ext)
{
    BEGIN_CMD();
    TX_8(0x36);
    TX_8(0x02);
    SendStrings(ext);
    END_CMD();
}
/*! 
*  \brief     閿熻妭纰夋嫹鍓嶉敓渚ョ》鎷锋湯灏惧啓閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  buffer 閿熸枻鎷烽敓鏂ゆ嫹
*  \param  dlc 閿熸枻鎷烽敓鎹风鎷烽敓鏂ゆ嫹
*/
void SD_WriteFile(uint8 *buffer,uint16 dlc)
{
    BEGIN_CMD();
    TX_8(0x36);
    TX_8(0x03);
    TX_16(dlc);
    TX_8N(buffer,dlc);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷峰彇閿熸枻鎷峰墠閿熶茎纭锋嫹
*  \param  offset 閿熶茎纭锋嫹浣嶉敓鏂ゆ嫹鍋忛敓鏂ゆ嫹
*  \param  dlc 閿熸枻鎷烽敓鎹风鎷烽敓鏂ゆ嫹
*/
void SD_ReadFile(uint32 offset,uint16 dlc)
{
    BEGIN_CMD();
    TX_8(0x36);
    TX_8(0x07);
    TX_32(offset);
    TX_16(dlc);
    END_CMD();
}

/*! 
*  \brief     閿熸枻鎷峰彇閿熸枻鎷峰墠閿熶茎纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void SD_GetFileSize()
{
    BEGIN_CMD();
    TX_8(0x36);
    TX_8(0x06);
    END_CMD();
}
/*! 
*  \brief     閿熸埅闂鎷峰墠閿熶茎纭锋嫹
*/
void SD_CloseFile()
{
    BEGIN_CMD();
    TX_8(0x36);
    TX_8(0x04);
    END_CMD();
}

#endif//SD_FILE_EN
/*! 
*  \brief     閿熸枻鎷峰綍閿熸埅纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熻姤璀﹀��
*  \param  time 閿熻姤璀﹂敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鎴掞紝涓�0鏃朵娇閿熸枻鎷烽敓鏂ゆ嫹骞曢敓鑺傝鎷锋椂閿熸枻鎷�
*/
void Record_SetEvent(uint16 screen_id,uint16 control_id,uint16 value,uint8 *time)
{
    uint8 i  = 0;

    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x50);
    TX_16(screen_id);
    TX_16(control_id);
    TX_16(value);

    if(time)
    {
        for(i=0;i<7;++i)
            TX_8(time[i]);
    }

    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷峰綍閿熸埅纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熻姤璀﹀��
*  \param  time 閿熻姤璀﹂敓鏂ゆ嫹閿熸枻鎷烽敓缁炴唻鎷锋磳顑╋拷0鏃朵娇閿熸枻鎷烽敓鏂ゆ嫹骞曢敓鑺傝鎷锋椂閿熸枻鎷�
*/
void Record_ResetEvent(uint16 screen_id,uint16 control_id,uint16 value,uint8 *time)
{
    uint8 i  = 0;

    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x51);
    TX_16(screen_id);
    TX_16(control_id);
    TX_16(value);

    if(time)
    {
        for(i=0;i<7;++i)
            TX_8(time[i]);
    }

    END_CMD();
}
/*! 
*  \brief    閿熸枻鎷峰綍閿熸埅纭锋嫹- 閿熸枻鎷锋槧閿熸枻鎷烽敓鏂ゆ嫹褰�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  record 涓�閿熸枻鎷烽敓鏂ゆ嫹褰�(閿熻鍑ゆ嫹閿熸枻鎷�)閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽�氶敓鏂ゆ嫹閿熻鍙烽潻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熺晫锛氶敓鏂ゆ嫹涓�閿熸枻鎷�;閿熻妭璁规嫹閿熸枻鎷�;閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�;
*/
void Record_Add(uint16 screen_id,uint16 control_id,uint8 *record)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x52);
    TX_16(screen_id);
    TX_16(control_id);

    SendStrings(record);

    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷峰綍閿熸埅纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熼摪纭锋嫹閿熸枻鎷烽敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void Record_Clear(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x53);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷峰綍閿熸埅纭锋嫹-閿熸枻鎷烽敓鐭》鎷峰綍閿熸枻鎷风ず鍋忛敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  offset 閿熸枻鎷风ず鍋忛敓鐙★綇鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹
*/
void Record_SetOffset(uint16 screen_id,uint16 control_id,uint16 offset)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x54);
    TX_16(screen_id);
    TX_16(control_id);
    TX_16(offset);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷峰綍閿熸埅纭锋嫹-閿熸枻鎷峰彇閿熸枻鎷峰墠閿熸枻鎷峰綍閿熸枻鎷风洰
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void Record_GetCount(uint16 screen_id,uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x55);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
/*! 
*  \brief     閿熸枻鎷峰彇閿熸枻鎷峰箷RTC鏃堕敓鏂ゆ嫹
*/
void ReadRTC(void)
{
    BEGIN_CMD();
    TX_8(0x82);
    END_CMD();
}

/*! 
*  \brief   閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param   buffer 鍗侀敓鏂ゆ嫹閿熸枻鎷烽敓鐙＄鎷烽敓鏂ゆ嫹閿熸枻鎷疯矾閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void PlayMusic(uint8 *buffer)
{
    uint8 i  = 0;

    BEGIN_CMD();
    if(buffer)
    {
        for(i=0;i<19;++i)
            TX_8(buffer[i]);
    }
    END_CMD();
}
