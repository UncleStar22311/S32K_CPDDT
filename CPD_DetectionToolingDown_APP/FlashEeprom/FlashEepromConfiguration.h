/*
 * FlashEepromConfiguration.h
 *
 *  Created on: 2020年12月18日
 *      Author: $liangzhixing
 */

#ifndef FLASHEEPROMCONFIGURATION_H_
#define FLASHEEPROMCONFIGURATION_H_

#include"flash_driver.h"
#include"stdint.h"

#include"status.h"
#include"devassert.h"


/****模拟EEPROM***/
#define  SOURCE_BUFFER_SIZE     7u
#define  BUFFER_SIZE         0x20u                   /* Size of data source */
#define  FLASHaddNUM_ERASE   0

#define bool	_Bool
#define true	1
#define false	0

//#define _Bool	bool


/**正式程序刷写类型***/
typedef enum
{
	BHE3__V  = 0,  //E3宝华车型
	BHE3L_V,       //E3L宝华车型
	X5000_V,       //X5000集团车型
	M3000SV,       //M3000S集团车型
	USE_FSH,       //使用离线烧写器
	NUSEFSH,       //不使用离线烧写器
	Version_Error
}VersionType;

/**测试程序刷写类型***/
typedef enum
{
	TEST_E3 = 0,  //E3硬件测试程序
	TEST_X3,
	TEST_Version_Error,
}VersionTestType;


typedef enum
{
	CheckStep_0  = 0,
	CheckStep_1,
	CheckStep_2,
	CheckStep_3,
	CheckStep_4,
	CheckStep_5,
	CheckStep_6,
	CheckStep_7,

}VersionCheckStep;



extern flash_ssd_config_t   flashSSDConfig;

extern uint8_t sourceBuffer[BUFFER_SIZE];
extern uint8_t sourceReadBuffer[BUFFER_SIZE];
extern uint8_t sourceReadOnceBuffer[BUFFER_SIZE];

extern uint8_t SourceBufferUSE_FSH[SOURCE_BUFFER_SIZE];  //USE_FSV
extern uint8_t SourceBufferNUSEFSH[SOURCE_BUFFER_SIZE];  //NUSEFSV
extern VersionType CurrentReadVersionType;

//2020/01/04 亲测无问题
extern status_t Self_EraseMemoryFlashSpace();
extern status_t Self_InitMemorydistributionFlashSpace();
extern int Self_WriteDataToEEprom(VersionType versiontype);
extern VersionType Self_ReadDataToArray();

#endif /* FLASHEEPROMCONFIGURATION_H_ */
