/*! 
*  \file hmi_driver.h
*  \brief 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓渚ョ》鎷�
*  \version 1.0
*  \date 2012-2018
*  \copyright 閿熸枻鎷烽敓鎹疯揪鎷蜂娇閿熸枻鎷疯悕閿熸枻鎷烽敓鏂ゆ嫹钖伴敓鍓匡拷
*/

#ifndef _HMI_DRIVER_
#define _HMI_DRIVER_

#define FIRMWARE_VER 921          // 閿熸枻鎷烽敓琛楁鍥虹》鎷烽敓鑺ユ湰閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰疄閿熸枻鎷峰箷涓�閿熼摪锝忔嫹纭敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏉板尅鎷烽敓鏂ゆ嫹
#define CRC16_ENABLE 1            // 閿熸枻鎷烽敓鏂ゆ嫹閿熸彮鐙C16鏍￠敓浠嬪姛閿熸澃锝忔嫹閿熺潾鏀规鐚存嫹涓�1(閿熸枻鎷锋椂閿熸枻鎷疯閿熸枻鎷稸isualTFT閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹CRC鏍￠敓鏂ゆ嫹)
#define CMD_MAX_SIZE 128           // 閿熸枻鎷烽敓鏂ゆ嫹鎸囬敓鏂ゆ嫹閿熷彨鈽呮嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鎻亷鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷蜂箞閿熸彮鎭嶏拷
#define QUEUE_MAX_SIZE 512        // 鎸囬敓鏂ゆ嫹閿熸枻鎷锋爤閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鍙槄鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸彮顏庢嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹涔堥敓鎻亶锟�

#define SD_FILE_EN 0

//#include "hmi_user_uart.h"

//#include "register_usart.h"   //閿熻姤鎹32K閿熶茎杈炬嫹閿熸枻鎷烽敓鏂ゆ嫹閿熺煫鐚存嫹閿熸枻鎷�
//#include "lpuart1.h"
#include <stdint.h>
//#include <cstdint>
#include "ulitity.h"


void SendStrings(uint8 *str);
uint16 CheckCRC16(uint8 *buffer,uint16 n);

/*! 
*  \brief  閿熸枻鎷锋椂
*  \param  n 閿熸枻鎷锋椂鏃堕敓鏂ゆ嫹(閿熸枻鎷烽敓璇崟浣�)
*/
void DelayMS(unsigned int n);

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熷�熷閿熸枻鎷烽敓鐭綇鎷烽敓鏂ゆ嫹閿熸枻鎷蜂箣閿熸枻鎷烽敓鏂ゆ嫹瑕侀敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熺潾鏀硅鎷烽敓鏂ゆ嫹閿熺粸鈽呮嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹寮�
*/
void LockDeviceConfig(void);

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熷�熷閿熸枻鎷烽敓鏂ゆ嫹
*/
void UnlockDeviceConfig(void);

/*! 
*  \brief    閿熺潾鏀硅揪鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓渚ヨ鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \details  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽�夐敓绛嬭寖鍥碵0~14]閿熸枻鎷烽敓鏂ゆ嫹搴斿疄閿熺粸璇ф嫹閿熸枻鎷烽敓鏂ゆ嫹
{1200,2400,4800,9600,19200,38400,57600,115200,1000000,2000000,218750,437500,875000,921800,2500000}
*  \param  option 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽�夐敓鏂ゆ嫹
*/
void SetCommBps(uint8 option);

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void SetHandShake(void);

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹鍓嶉敓鏂ゆ嫹鑹�
*  \param  color 鍓嶉敓鏂ゆ嫹鑹�
*/
void SetFcolor(uint16 color);

/*! 
*  \brief  閿熸枻鎷烽敓鐭唻鎷烽敓鏂ゆ嫹鑹�
*  \param  color 閿熸枻鎷烽敓鏂ゆ嫹鑹�
*/
void SetBcolor(uint16 color);

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*/
void GUI_CleanScreen(void);

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓琛楃》鎷烽敓锟�
*  \param  x_w 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  y_w 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void SetTextSpace(uint8 x_w, uint8 y_w);

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷风ず閿熸枻鎷烽敓鏂ゆ嫹
*  \param  enable 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  width 閿熸枻鎷烽敓锟�
*  \param  height 閿熺璁规嫹
*/
void SetFont_Region(uint8 enable,uint16 width,uint16 height );

/*! 
*  \brief  閿熸枻鎷烽敓鐭櫢鎷烽敓鏂ゆ嫹鑹�
*  \param  fillcolor_dwon 閿熸枻鎷疯壊閿熼摪鏂ゆ嫹
*  \param  fillcolor_up 閿熸枻鎷疯壊閿熻緝鏂ゆ嫹
*/
void SetFilterColor(uint16 fillcolor_dwon, uint16 fillcolor_up);

/*! 
*  \brief  閿熸枻鎷烽敓鐭櫢鎷烽敓鏂ゆ嫹鑹�
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  back 閿熸枻鎷疯壊閿熻緝鏂ゆ嫹
*  \param  font 閿熸枻鎷烽敓鏂ゆ嫹
*  \param  strings 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void DisText(uint16 x, uint16 y,uint8 back,uint8 font,uint8 *strings );

/*! 
*  \brief    閿熸枻鎷风ず閿熸枻鎷烽敓锟�
*  \param  enable 閿熻鍑ゆ嫹閿熸枻鎷风ず
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  width 閿熸枻鎷烽敓锟�
*  \param  height 閿熺璁规嫹
*/
void DisCursor(uint8 enable,uint16 x, uint16 y,uint8 width,uint8 height );

/*! 
*  \brief      閿熸枻鎷风ず鍏ㄩ敓鏂ゆ嫹鍥剧墖
*  \param  image_id 鍥剧墖閿熸枻鎷烽敓鏂ゆ嫹
*  \param  masken 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閫忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void DisFull_Image(uint16 image_id,uint8 masken);

/*! 
*  \brief      鎸囬敓鏂ゆ嫹浣嶉敓鏂ゆ嫹閿熸枻鎷风ず鍥剧墖
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  image_id 鍥剧墖閿熸枻鎷烽敓鏂ゆ嫹
*  \param  masken 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閫忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void DisArea_Image(uint16 x,uint16 y,uint16 image_id,uint8 masken);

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
void DisCut_Image(uint16 x,uint16 y,uint16 image_id,uint16 image_x,uint16 image_y,
				  uint16 image_l, uint16 image_w,uint8 masken);

/*! 
*  \brief      閿熸枻鎷风ずGIF閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  flashimage_id 鍥剧墖閿熸枻鎷烽敓鏂ゆ嫹
*  \param  enable 閿熻鍑ゆ嫹閿熸枻鎷风ず
*  \param  playnum 閿熸枻鎷烽敓鑴氳揪鎷烽敓鏂ゆ嫹
*/
void DisFlashImage(uint16 x,uint16 y,uint16 flashimage_id,uint8 enable,uint8 playnum);

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x 浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_Dot(uint16 x,uint16 y);

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_Line(uint16 x0, uint16 y0, uint16 x1, uint16 y1);

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  mode 妯″紡
*  \param  dot 閿熸枻鎷烽敓鎹风鎷�
*  \param  dot_cnt 閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_ConDots(uint8 mode,uint16 *dot,uint16 dot_cnt);

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰渾
*  \param  x0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  r 閿熻寰�
*/
void GUI_Circle(uint16 x0, uint16 y0, uint16 r);

/*! 
*  \brief      閿熸枻鎷峰疄閿熸枻鎷峰渾
*  \param  x0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  r 閿熻寰�
*/
void GUI_CircleFill(uint16 x0, uint16 y0, uint16 r);

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  x0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 鍦嗛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  r 閿熻寰�
*  \param  sa 閿熸枻鎷峰閿熻璁规嫹
*  \param  ea 閿熸枻鎷锋閿熻璁规嫹
*/
void GUI_Arc(uint16 x,uint16 y, uint16 r,uint16 sa, uint16 ea);

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熶茎鎾呮嫹閿熸枻鎷�
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_Rectangle(uint16 x0, uint16 y0, uint16 x1,uint16 y1 );

/*! 
*  \brief      閿熸枻鎷峰疄閿熶茎鎾呮嫹閿熸枻鎷�
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_RectangleFill(uint16 x0, uint16 y0, uint16 x1,uint16 y1 );

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍦�
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_Ellipse (uint16 x0, uint16 y0, uint16 x1,uint16 y1 );

/*! 
*  \brief      閿熸枻鎷峰疄閿熸枻鎷烽敓鏂ゆ嫹鍦�
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void GUI_EllipseFill (uint16 x0, uint16 y0, uint16 x1,uint16 y1 );

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y0 閿熸枻鎷峰浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  x1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y1 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*/
void SetBackLight(uint8 light_level);

/*! 
*  \brief   閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \time  time 閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鏂ゆ嫹(閿熸枻鎷烽敓璇崟浣�)
*/
void SetBuzzer(uint8 time);

/*! 
*  \brief   閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param enable 閿熸枻鎷烽敓鏂ゆ嫹浣块敓鏂ゆ嫹
*  \param beep_on 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param work_mode 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹妯″紡閿熸枻鎷�0閿熸枻鎷烽敓閾版拝鎷烽敓杈冭揪鎷烽敓鏂ゆ嫹1閿熺即鍖℃嫹閿熸枻鎷烽敓杈冭揪鎷烽敓鏂ゆ嫹2閿熸枻鎷烽敓鏂ゆ嫹閿熻緝杈炬嫹閿熸枻鎷烽敓鏂ゆ嫹鍊奸敓鏂ゆ嫹3閿熸枻鎷烽敓閾扮尨鎷烽敓缂村尅鎷烽敓鏂ゆ嫹閿熻緝杈炬嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param press_calibration 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿燂拷20閿熸枻鎷锋牎鍑嗛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�0閿熸枻鎷烽敓鐭綇鎷�1閿熸枻鎷烽敓鏂ゆ嫹
*/
void SetTouchPaneOption(uint8 enbale,uint8 beep_on,uint8 work_mode,uint8 press_calibration);

/*! 
*  \brief   鏍″噯閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void	CalibrateTouchPane();

/*! 
*  \brief  閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void TestTouchPane();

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
void WriteLayer(uint8 layer);

/*! 
*  \brief      閿熸枻鎷烽敓鐭鎷峰墠閿熸枻鎷风ず鍥鹃敓鏂ゆ嫹
*  \param  layer 鍥鹃敓鏂ゆ嫹閿熸枻鎷�
*/
void DisplyLayer(uint8 layer);

/*! 
*  \brief      閿熸枻鎷烽敓閰电》鎷锋倴顑ラ泧纭锋嫹閿熸枻鎷烽敓閰甸潻鎷烽敓锟�
*  \param  layer 鍥鹃敓鏂ゆ嫹閿熸枻鎷�
*/
void ClearLayer(uint8 layer);

/*! 
*  \brief  鍐欓敓鏂ゆ嫹閿熸嵎纰夋嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐭紮鎷烽敓鑺ュ偍閿熸枻鎷�
*  \param  startAddress 閿熸枻鎷峰閿熸枻鎷峰潃
*  \param  length 閿熻鏂ゆ嫹閿熸枻鎷�
*  \param  _data 閿熸枻鎷峰啓閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*/
void WriteUserFlash(uint32 startAddress,uint16 length,uint8 *_data);

/*! 
*  \brief  閿熸帴杈炬嫹閿熸枻鎷烽敓鏂ゆ嫹閿熺煫浼欐嫹閿熻姤鍌ㄩ敓鏂ゆ嫹閿熸枻鎷峰彇閿熸枻鎷烽敓鏂ゆ嫹
*  \param  startAddress 閿熸枻鎷峰閿熸枻鎷峰潃
*  \param  length 閿熻鏂ゆ嫹閿熸枻鎷�
*/
void ReadUserFlash(uint32 startAddress,uint16 length);

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹鍥鹃敓鏂ゆ嫹
*  \param  src_layer 鍘熷鍥鹃敓鏂ゆ嫹
*  \param  dest_layer 鐩敓鏂ゆ嫹鍥鹃敓鏂ゆ嫹
*/
void CopyLayer(uint8 src_layer,uint8 dest_layer);

/*! 
*  \brief      閿熸枻鎷烽敓鐭鎷峰墠閿熸枻鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*/
void SetScreen(uint16 screen_id);

/*! 
*  \brief      閿熸枻鎷峰彇閿熸枻鎷峰墠閿熸枻鎷烽敓鏂ゆ嫹
*/
void GetScreen(uint16 screen_id);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹\閿熸枻鎷烽敓鐭紮鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*  \details 閿熸枻鎷烽敓鏂ゆ嫹\閿熸枻鎷烽敓鏂ゆ嫹涓�閿熸枻鎷峰暐閿熺粸鐧告嫹鑼敓鏂ゆ嫹閿熸枻鎷疯瘨閿熸枻鎷烽敓鏂ゆ嫹閿熷壙闈╂嫹閿熸枻鎷烽敓鏂ゆ嫹鍒烽敓鏂ゆ嫹閿熷姭璁规嫹
*  \details 閿熺煫鍑ゆ嫹閿熸枻鎷�
*	\details SetScreenUpdateEnable(0);//閿熸枻鎷锋閿熸枻鎷烽敓鏂ゆ嫹
*	\details 涓�绯婚敓鍙潻鎷烽敓閾颁紮鎷烽敓鏂ゆ嫹閿熻闈╂嫹閿燂拷
*	\details SetScreenUpdateEnable(1);//閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  enable 0閿熸枻鎷烽敓鐭綇鎷�1閿熸枻鎷烽敓鏂ゆ嫹
*/
void SetScreenUpdateEnable(uint8 enable);

/*! 
*  \brief     閿熸枻鎷烽敓鐭帶纭锋嫹閿熸枻鎷烽敓璇劍閿熸枻鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  focus 閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷疯櫌鐧告嫹閿燂拷
*/
void SetControlFocus(uint16 screen_id,uint16 control_id,uint8 focus);

/*! 
*  \brief     閿熸枻鎷风ず\閿熸枻鎷烽敓鎴帶纭锋嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  visible 閿熻鍑ゆ嫹閿熸枻鎷风ず
*/
void SetControlVisiable(uint16 screen_id,uint16 control_id,uint8 visible);

/*! 
*  \brief     閿熸枻鎷烽敓鐭揪鎷烽敓鏂ゆ嫹閿熸埅纭锋嫹浣块敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  enable 閿熸埅纭锋嫹閿熻鍑ゆ嫹浣块敓鏂ゆ嫹
*/
void SetControlEnable(uint16 screen_id,uint16 control_id,uint8 enable);

/*! 
*  \brief     閿熸枻鎷峰彇閿熸埅纭锋嫹鍊�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void GetControlValue(uint16 screen_id,uint16 control_id);

/*! 
*  \brief     閿熸枻鎷烽敓鐭府鎷烽挳鐘舵��
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷烽挳鐘舵��
*/
void SetButtonValue(uint16 screen_id,uint16 control_id,uint8 value);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熶茎鎲嬫嫹鍊�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  str 閿熶茎鎲嬫嫹鍊�
*/
void SetTextValue(uint16 screen_id,uint16 control_id,uint8 *str);

#if FIRMWARE_VER>=908

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熶茎鎲嬫嫹涓洪敓鏂ゆ嫹閿熸枻鎷峰�奸敓鏂ゆ嫹瑕侀敓鏂ゆ嫹FIRMWARE_VER>=908
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熶茎鎲嬫嫹閿熸枻鎷峰��
*  \param  sign 0-閿熺潾鍑ゆ嫹閿熻剼锝忔嫹1-閿熷彨鍑ゆ嫹閿熸枻鎷�
*  \param  fill_zero 閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷锋椂閿熸枻鎷峰棖鐧告嫹閿燂拷
*/
void SetTextInt32(uint16 screen_id,uint16 control_id,uint32 value,uint8 sign,uint8 fill_zero);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熶茎鎲嬫嫹閿熸枻鎷烽敓鏂ゆ嫹閿熼ズ闈╂嫹閿熸枻鎷峰�奸敓鏂ゆ嫹瑕侀敓鏂ゆ嫹FIRMWARE_VER>=908
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熶茎鎲嬫嫹閿熸枻鎷峰��
*  \param  precision 灏忛敓鏂ゆ嫹浣嶉敓鏂ゆ嫹
*  \param  show_zeros 涓�1鏃堕敓鏂ゆ嫹閿熸枻鎷风ず鏈熬0
*/
void SetTextFloat(uint16 screen_id,uint16 control_id,float value,uint8 precision,uint8 show_zeros);

#endif

/*! 
*  \brief      閿熸枻鎷烽敓鐭枻鎷烽敓鏂ゆ嫹鍊�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void SetProgressValue(uint16 screen_id,uint16 control_id,uint32 value);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熻鎲嬫嫹鍊�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void SetMeterValue(uint16 screen_id,uint16 control_id,uint32 value);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熻鎲嬫嫹鍊�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 鍥剧墖閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void Set_picMeterValue(uint16 screen_id,uint16 control_id,uint16 value);

/*! 
*  \brief      閿熸枻鎷烽敓鐭紮鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/

void SetSliderValue(uint16 screen_id,uint16 control_id,uint32 value);

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閫夐敓鏂ゆ嫹涓堕敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  item 閿熸枻鎷峰墠閫夐敓鏂ゆ嫹
*/
void SetSelectorValue(uint16 screen_id,uint16 control_id,uint8 item);

/*! 
*  \brief      閿熸枻鎷峰閿熸枻鎷烽敓鑴氳鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void AnimationStart(uint16 screen_id,uint16 control_id);

/*! 
*  \brief      鍋滄閿熸枻鎷烽敓鑴氳鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void AnimationStop(uint16 screen_id,uint16 control_id);

/*! 
*  \brief      閿熸枻鎷峰仠閿熸枻鎷烽敓鑴氳鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void AnimationPause(uint16 screen_id,uint16 control_id);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熺嫛璁规嫹甯�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  frame_id 甯D
*/
void AnimationPlayFrame(uint16 screen_id,uint16 control_id,uint8 frame_id);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷蜂竴甯�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void AnimationPlayPrev(uint16 screen_id,uint16 control_id);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷蜂竴甯�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void AnimationPlayNext(uint16 screen_id,uint16 control_id);

/*! 
*  \brief     閿熸枻鎷烽敓绔帶纭锋嫹-閿熸枻鎷烽敓閰殿煉鎷烽敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*  \param  color 閿熸枻鎷疯壊
*/
void GraphChannelAdd(uint16 screen_id,uint16 control_id,uint8 channel,uint16 color);

/*! 
*  \brief     閿熸枻鎷烽敓绔帶纭锋嫹-鍒犻敓鏂ゆ嫹閫氶敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void GraphChannelDel(uint16 screen_id,uint16 control_id,uint8 channel);

/*! 
*  \brief     閿熸枻鎷烽敓绔帶纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*  \param  pData 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  nDataLen 閿熸枻鎷烽敓鎹烽潻鎷烽敓鏂ゆ嫹
*/
void GraphChannelDataAdd(uint16 screen_id,uint16 control_id,uint8 channel,uint8 *pData,uint16 nDataLen);

/*! 
*  \brief     閿熸枻鎷烽敓绔帶纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void GraphChannelDataClear(uint16 screen_id,uint16 control_id,uint8 channel);

/*! 
*  \brief     閿熸枻鎷烽敓绔帶纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰浘閿熸枻鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  x_offset 姘村钩鍋忛敓鏂ゆ嫹
*  \param  x_mul 姘村钩閿熸枻鎷烽敓鏂ゆ嫹绯婚敓鏂ゆ嫹
*  \param  y_offset 閿熸枻鎷风洿鍋忛敓鏂ゆ嫹
*  \param  y_mul 閿熸枻鎷风洿閿熸枻鎷烽敓鏂ゆ嫹绯婚敓鏂ゆ嫹
*/
void GraphSetViewport(uint16 screen_id,uint16 control_id,int16 x_offset,uint16 x_mul,int16 y_offset,uint16 y_mul);

/*! 
*  \brief     閿熸枻鎷峰閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*/
void BatchBegin(uint16 screen_id);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓閾板府鎷烽挳閿熸埅纭锋嫹
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void BatchSetButtonValue(uint16 control_id,uint8 state);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓閾版枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鎴》鎷�
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void BatchSetProgressValue(uint16 control_id,uint32 value);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓閾颁紮鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鎴》鎷�
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void BatchSetSliderValue(uint16 control_id,uint32 value);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熻鎲嬫嫹涓堕敓锟�
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷峰��
*/
void BatchSetMeterValue(uint16 control_id,uint32 value);

/*! 
*  \brief      閿熸枻鎷烽敓鏂ゆ嫹閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
uint32 GetStringLen(uint8 *str);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熶茎鎲嬫嫹閿熸埅纭锋嫹
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  strings 閿熻鍑ゆ嫹閿熸枻鎷�
*/
void BatchSetText(uint16 control_id,uint8 *strings);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓閾拌鎷烽敓鏂ゆ嫹\鍥鹃敓鏂ゆ嫹涓堕敓锟�
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  frame_id 甯D
*/
void BatchSetFrame(uint16 control_id,uint16 frame_id);

#if FIRMWARE_VER>=921

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐭帶纭锋嫹閿熺即纭锋嫹
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  visible 甯D
*/
void BatchSetVisible(uint16 control_id,uint8 visible);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐭帶纭锋嫹浣块敓鏂ゆ嫹
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  enable 甯D
*/
void BatchSetEnable(uint16 control_id,uint8 enable);

#endif

/*! 
*  \brief    閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void BatchEnd();

/*! 
*  \brief     閿熸枻鎷烽敓鐭鎷烽敓鏂ゆ嫹鏃堕敓鎴》鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  timeout 閿熸枻鎷烽敓鏂ゆ嫹鏃�(閿熸枻鎷�)
*/
void SeTimer(uint16 screen_id,uint16 control_id,uint32 timeout);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鎴》鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void StartTimer(uint16 screen_id,uint16 control_id);

/*! 
*  \brief     鍋滄閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鎴》鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void StopTimer(uint16 screen_id,uint16 control_id);

/*! 
*  \brief     閿熸枻鎷峰仠閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鎴》鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void PauseTimer(uint16 screen_id,uint16 control_id);

/*! 
*  \brief     閿熸枻鎷烽敓鐭帶纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹鑹�
*  \details  鏀敓琛楁帶纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓渚ユ唻鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  color 閿熸枻鎷烽敓鏂ゆ嫹鑹�
*/
void SetControlBackColor(uint16 screen_id,uint16 control_id,uint16 color);

/*! 
*  \brief     閿熸枻鎷烽敓鐭帶纭锋嫹鍓嶉敓鏂ゆ嫹鑹�
* \details  鏀敓琛楁帶纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  color 鍓嶉敓鏂ゆ嫹鑹�
*/
void SetControlForeColor(uint16 screen_id,uint16 control_id,uint16 color);

/*! 
*  \brief     閿熸枻鎷风ず\閿熸枻鎷烽敓鎴鎷烽敓鏂ゆ嫹閿熷壙纰夋嫹閿熸埅纭锋嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  show 閿熻鍑ゆ嫹閿熸枻鎷风ず閿熸枻鎷蜂负0鏃秄ocus_control_id閿熸枻鎷锋晥
*  \param  focus_control_id 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓渚ユ唻鎷烽敓鎴》鎷�(閿熷壙纰夋嫹閿熸埅纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹璋嬮敓鏂ゆ嫹涓堕敓锟�)
*/
void ShowPopupMenu(uint16 screen_id,uint16 control_id,uint8 show,uint16 focus_control_id);

/*! 
*  \brief     閿熸枻鎷风ず\閿熸枻鎷烽敓鏂ゆ嫹绯荤粺閿熸枻鎷烽敓鏂ゆ嫹
*  \param  show 0閿熸枻鎷烽敓鎴綇鎷�1閿熸枻鎷风ず
*  \param  x 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷风ず浣嶉敓鏂ゆ嫹X閿熸枻鎷烽敓鏂ゆ嫹
*  \param  y 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷风ず浣嶉敓鏂ゆ嫹Y閿熸枻鎷烽敓鏂ゆ嫹
*  \param  type 0灏忛敓鏂ゆ嫹閿熸暀锝忔嫹1鍏ㄩ敓鏂ゆ嫹閿熸枻鎷�
*  \param  option 0閿熸枻鎷烽敓鏂ゆ嫹閿熻鍑ゆ嫹閿熸枻鎷�1閿熸枻鎷烽敓璇紝2鏃堕敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  max_len 閿熸枻鎷烽敓鏂ゆ嫹褰曢敓鏂ゆ嫹閿熻鍑ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void ShowKeyboard(uint8 show,uint16 x,uint16 y,uint8 type,uint8 option,uint8 max_len);

#if FIRMWARE_VER>=914
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  ui_lang 閿熺煫浼欐嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹0~9
*  \param  sys_lang 绯荤粺閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹-0閿熸枻鎷烽敓渚ワ綇鎷�1鑻遍敓鏂ゆ嫹
*/
void SetLanguage(uint8 ui_lang,uint8 sys_lang);
#endif

#if FIRMWARE_VER>=917
/*! 
*  \brief     閿熸枻鎷峰閿熸枻鎷烽敓鏂ゆ嫹涓堕敓鏂ゆ嫹閿熻纰夋嫹閿熺唇LASH
*  \param  version 閿熸枻鎷烽敓鎹风増鏈敓鑴氾綇鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鎸囬敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹16浣嶄负閿熸枻鎷烽敓鑺ユ湰閿熻剼锝忔嫹閿熸枻鎷�16浣嶄负閿熻娇鐗堟湰閿熸枻鎷�
*  \param  address 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐭紮鎷烽敓鑺ュ偍閿熸枻鎷烽敓渚ヨ揪鎷疯閿熻鍑ゆ嫹閿熼樁顫嫹閿熸枻鎷锋閿熸枻鎷峰潃閿熸埅纰夋嫹閿熸枻鎷烽敓鏂ゆ嫹绐�
*/
void FlashBeginSaveControl(uint32 version,uint32 address);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹鏌愰敓鏂ゆ嫹閿熸埅纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹鍊奸敓鏂ゆ嫹FLASH
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void FlashSaveControl(uint16 screen_id,uint16 control_id);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*/
void FlashEndSaveControl(void);


/*! 
*  \brief     閿熸枻鎷稦LASH閿熷彨鎭㈤潻鎷烽敓鎴》鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  version 閿熸枻鎷烽敓鎹风増鏈敓鑴氾綇鎷烽敓鏂ゆ嫹閿熻姤鏈敓鑴氭唻鎷烽敓鏂ゆ嫹閿熸枻鎷峰ú鈶瑰竵浼欐嫹鎷㈤敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓缁炑嶆嫹閿燂拷
*  \param  address 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐭紮鎷烽敓鑺ュ偍閿熸枻鎷烽敓渚ヨ揪鎷疯閿熻锟�
*/
void FlashRestoreControl(uint32 version,uint32 address);
#endif

#if FIRMWARE_VER>=921
/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓绔鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍊�(閿熸枻鎷烽敓琛楄妭锝忔嫹uint8閿熸枻鎷穒nt8)
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void HistoryGraph_SetValueInt8(uint16 screen_id,uint16 control_id,uint8 *value,uint8 channel);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓绔鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍊�(鍙岄敓琛楄妭锝忔嫹uint16閿熸枻鎷穒nt16)
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void HistoryGraph_SetValueInt16(uint16 screen_id,uint16 control_id,uint16 *value,uint8 channel);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓绔鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍊�(閿熸枻鎷烽敓琛楄妭锝忔嫹uint32閿熸枻鎷穒nt32)
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void HistoryGraph_SetValueInt32(uint16 screen_id,uint16 control_id,uint32 *value,uint8 channel);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓绔鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍊�(閿熸枻鎷烽敓鏂ゆ嫹閿熼ズ闈╂嫹閿熸枻鎷烽敓鏂ゆ嫹)
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷�
*/
void HistoryGraph_SetValueFloat(uint16 screen_id,uint16 control_id,float *value,uint8 channel);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷锋閿熸枻鎷峰彶閿熸枻鎷烽敓绔鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  enable 0-閿熸枻鎷锋閿熸枻鎷�1-閿熸枻鎷烽敓鏂ゆ嫹
*/
void HistoryGraph_EnableSampling(uint16 screen_id,uint16 control_id,uint8 enable);

/*! 
*  \brief     閿熸枻鎷风ず閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍙查敓鏂ゆ嫹閿熸枻鎷烽�氶敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  channel 閫氶敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*  \param  show 0-閿熸枻鎷烽敓鎴綇鎷�1-閿熸枻鎷风ず
*/
void HistoryGraph_ShowChannel(uint16 screen_id,uint16 control_id,uint8 channel,uint8 show);


/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鎴掗暱閿熸枻鎷�(閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�)
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  sample_count 涓�閿熸枻鎷烽敓鏂ゆ嫹绀洪敓渚ヨ鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void HistoryGraph_SetTimeLength(uint16 screen_id,uint16 control_id,uint16 sample_count);

/*! 
*  \brief     閿熸枻鎷峰彶閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鑴氱鎷峰叏閿熸枻鎷�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void HistoryGraph_SetTimeFullScreen(uint16 screen_id,uint16 control_id);

/*! 
*  \brief     閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷峰彶閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鑴氭唻鎷烽敓鏂ゆ嫹绯婚敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  zoom 閿熸枻鎷烽敓鑴氱櫨鍒嗘唻鎷�(zoom>100%鏃舵按骞抽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹灏忛敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熻剼杈炬嫹)
*  \param  max_zoom 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐙★綇鎷蜂竴閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓缁炴拝鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿燂拷
*  \param  min_zoom 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鐙★綇鎷蜂竴閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹绀洪敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*/
void HistoryGraph_SetTimeZoom(uint16 screen_id,uint16 control_id,uint16 zoom,uint16 max_zoom,uint16 min_zoom);
#endif

#if SD_FILE_EN
/*! 
*  \brief     閿熸枻鎷烽敓绲奃閿熸枻鎷烽敓瑙掑嚖鎷烽敓鏂ゆ嫹閿燂拷
*/
void SD_IsInsert(void);

#define	FA_READ				   0x01  // 閿熺即璁规嫹鍙�
#define	FA_WRITE			   0x02  // 閿熸枻鎷峰啓閿熸枻鎷�
#define	FA_CREATE_NEW		   0x04  // 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓渚ョ》鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍕熼敓鏂ゆ嫹涓敓鏂ゆ嫹閿熸枻鎷峰啟閿熸枻鎷疯殟绁烽敓缁炑嶆嫹閿燂拷
#define	FA_CREATE_ALWAYS	   0x08  // 閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓渚ョ》鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍕熼敓鏂ゆ嫹涓敓鏂ゆ嫹閿熸枻鎷峰啟閿熸枻鎷疯殝鍝洪敓锟�
#define	FA_OPEN_EXISTING	   0x00  // 閿熸枻鎷烽敓渚ョ》鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍕熼敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍐㈤敓鏂ゆ嫹铓嶇シ閿熺粸褝鎷烽敓锟�
#define	FA_OPEN_ALWAYS		   0x10  // 閿熸枻鎷烽敓渚ョ》鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍕熼敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鍐㈤敓鏂ゆ嫹铏煎攪閿熸枻鎷烽敓鏂ゆ嫹鍕熼敓锟�

/*! 
*  \brief     閿熸触寮�鎴栧垱鏂ゆ嫹閿熶茎纭锋嫹
*  \param  filename 閿熶茎纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹(閿熸枻鎷稟SCII閿熸枻鎷烽敓鏂ゆ嫹)
*  \param  mode 妯″紡閿熸枻鎷烽敓鏂ゆ嫹閫夐敓鏂ゆ嫹閿熶茎锛枻鎷烽敓鏂ゆ嫹閿熺唇A_XXXX
*/
void SD_CreateFile(uint8 *filename,uint8 mode);

/*! 
*  \brief     閿熺殕纰夋嫹鍓嶆椂閿熸垝鍒涢敓鏂ゆ嫹閿熶茎纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�:20161015083000.txt
*  \param  ext 閿熶茎纭锋嫹閿熸枻鎷风紑閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷� txt
*/
void SD_CreateFileByTime(uint8 *ext);

/*! 
*  \brief     閿熻妭纰夋嫹鍓嶉敓渚ョ》鎷锋湯灏惧啓閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�
*  \param  buffer 閿熸枻鎷烽敓鏂ゆ嫹
*  \param  dlc 閿熸枻鎷烽敓鎹风鎷烽敓鏂ゆ嫹
*/
void SD_WriteFile(uint8 *buffer,uint16 dlc);

/*! 
*  \brief     閿熸枻鎷峰彇閿熸枻鎷峰墠閿熶茎纭锋嫹
*  \param  offset 閿熶茎纭锋嫹浣嶉敓鏂ゆ嫹鍋忛敓鏂ゆ嫹
*  \param  dlc 閿熸枻鎷烽敓鎹风鎷烽敓鏂ゆ嫹
*/
void SD_ReadFile(uint32 offset,uint16 dlc);

/*! 
*  \brief     閿熸枻鎷峰彇閿熸枻鎷峰墠閿熶茎纭锋嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void SD_GetFileSize();

/*! 
*  \brief     閿熸埅闂鎷峰墠閿熶茎纭锋嫹
*/
void SD_CloseFile();
#endif

/*! 
*  \brief     閿熸枻鎷峰綍閿熸埅纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熻姤璀﹀��
*  \param  time 閿熻姤璀﹂敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹鏃堕敓鎴掞紝涓�0鏃朵娇閿熸枻鎷烽敓鏂ゆ嫹骞曢敓鑺傝鎷锋椂閿熸枻鎷�
*/
void Record_SetEvent(uint16 screen_id,uint16 control_id,uint16 value,uint8 *time);

/*! 
*  \brief     閿熸枻鎷峰綍閿熸埅纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  value 閿熻姤璀﹀��
*  \param  time 閿熻姤璀﹂敓鏂ゆ嫹閿熸枻鎷烽敓缁炴唻鎷锋磳顑╋拷0鏃朵娇閿熸枻鎷烽敓鏂ゆ嫹骞曢敓鑺傝鎷锋椂閿熸枻鎷�
*/
void Record_ResetEvent(uint16 screen_id,uint16 control_id,uint16 value,uint8 *time);

/*! 
*  \brief    閿熸枻鎷峰綍閿熸埅纭锋嫹- 閿熸枻鎷锋槧閿熸枻鎷烽敓鏂ゆ嫹褰�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  record 涓�閿熸枻鎷烽敓鏂ゆ嫹褰�(閿熻鍑ゆ嫹閿熸枻鎷�)閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽�氶敓鏂ゆ嫹閿熻鍙烽潻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹閿熺晫锛氶敓鏂ゆ嫹涓�閿熸枻鎷�;閿熻妭璁规嫹閿熸枻鎷�;閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷�;
*/
void Record_Add(uint16 screen_id,uint16 control_id,uint8 *record);

/*! 
*  \brief     閿熸枻鎷峰綍閿熸埅纭锋嫹-閿熸枻鎷烽敓鏂ゆ嫹閿熼摪纭锋嫹閿熸枻鎷烽敓锟�
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void Record_Clear(uint16 screen_id,uint16 control_id);

/*! 
*  \brief     閿熸枻鎷峰綍閿熸埅纭锋嫹-閿熸枻鎷烽敓鐭》鎷峰綍閿熸枻鎷风ず鍋忛敓鏂ゆ嫹
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*  \param  offset 閿熸枻鎷风ず鍋忛敓鐙★綇鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹浣嶉敓鏂ゆ嫹
*/
void Record_SetOffset(uint16 screen_id,uint16 control_id,uint16 offset);

/*! 
*  \brief     閿熸枻鎷峰綍閿熸埅纭锋嫹-閿熸枻鎷峰彇閿熸枻鎷峰墠閿熸枻鎷峰綍閿熸枻鎷风洰
*  \param  screen_id 閿熸枻鎷烽敓鏂ゆ嫹ID
*  \param  control_id 閿熸埅纭锋嫹ID
*/
void Record_GetCount(uint16 screen_id,uint16 control_id);


/*! 
*  \brief     閿熸枻鎷峰彇閿熸枻鎷峰箷RTC鏃堕敓鏂ゆ嫹
*/
void ReadRTC(void);

/*! 
*  \brief   閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*  \param   buffer 鍗侀敓鏂ゆ嫹閿熸枻鎷烽敓鐙＄鎷烽敓鏂ゆ嫹閿熸枻鎷疯矾閿熸枻鎷烽敓鏂ゆ嫹閿熸枻鎷烽敓鏂ゆ嫹
*/
void PlayMusic(uint8 *buffer);

#endif      //_HMI_DRIVER_
