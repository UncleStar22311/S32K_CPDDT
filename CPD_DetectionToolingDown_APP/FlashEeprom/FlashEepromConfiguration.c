/*
 * FlashEepromConfiguration.c
 *
 *  Created on: 2020年12月18日
 *      Author: $liangzhixing
 */
#include "FlashEepromConfiguration.h"
#include"flash_driver.h"
#include "Flash.h"

//用作判断数组内容是否相等
#include "ArrayCharacterComparison.h"
//用作bool变量的识别
#include "stdbool.h"
#include "IO_ButtonInterrupt.h"
#include "InterfaceID_DisplayBoxIDNumber.h"


flash_ssd_config_t   flashSSDConfig;

VersionType CurrentReadVersionType=Version_Error;
/**test**/
uint8_t sourceBuffer[BUFFER_SIZE]={1,2,3,4,0,0,7};
uint8_t sourceReadBuffer[BUFFER_SIZE]={1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0};
uint8_t sourceReadOnceBuffer[BUFFER_SIZE]={0};

/**2020/01/04**/
uint8_t SourceBufferBHE3__V[SOURCE_BUFFER_SIZE]={0x42,0x48,0x45,0x33,0x5F,0x5F,0x56};  //BHE3__V
uint8_t SourceBufferBHE3L_V[SOURCE_BUFFER_SIZE]={0x42,0x48,0x45,0x33,0X4C,0X5F,0x56};  //BHE3L_V
uint8_t SourceBufferX5000_V[SOURCE_BUFFER_SIZE]={0x58,0x35,0x30,0x30,0x30,0x5F,0x56};  //X5000_V
uint8_t SourceBufferM3000SV[SOURCE_BUFFER_SIZE]={0x4D,0x33,0x30,0x30,0x30,0x53,0x56};  //M3000SV
uint8_t SourceBufferUSE_FSH[SOURCE_BUFFER_SIZE]={0x55,0x53,0x45,0x5F,0x46,0x53,0x56};  //USE_FSV
uint8_t SourceBufferNUSEFSH[SOURCE_BUFFER_SIZE]={0x4E,0x55,0x53,0x45,0x46,0x53,0x56};  //NUSEFSV

uint8_t CurrentSourceBuffer[SOURCE_BUFFER_SIZE]={0};
/**
 * 时间：2021/01/04
 * 功能：首次使用时，用来擦除全部的Flash空间，实测可用
 * **/
status_t Self_EraseMemoryFlashSpace()
{
	status_t ret;
    /*檫除EEPROM的存储空间*/
    ret = FLASH_DRV_EraseAllBlock(&flashSSDConfig);    //实现写命令的流程图中的步骤，将之前刷写的内存全部删除
    DEV_ASSERT(STATUS_SUCCESS == ret);

/* Verify the erase operation at margin level value of 1 */

    ret = FLASH_DRV_VerifyAllBlock(&flashSSDConfig, 1u);
    DEV_ASSERT(ret == STATUS_SUCCESS );

    FLASH_DRV_Init(&Flash_InitConfig0,&flashSSDConfig);

    return ret;
}

/**
 * 时间：2021/01/04
 * 功能：初始化分区，按照例程配置，实测可用
 ***/
status_t Self_InitMemorydistributionFlashSpace()
{
	 status_t ret;
	/* 2020.03.17 分区这个函数必须使用
	 * 选配分出内存分区段
	 * uEEEDataSizeCode              FCCOB4  0X2选择4K 的EEPROM空间
	 * uDEPartitionCode              FCCOB5  0x8选择64K 的EEPROM空间
	 * uCSEcKeySize                  FCCOB1  CSEc加密服务选项  无
	 * uSFE                          FCCOB2  仅验证属性关闭
	 * flexRamEnableLoadEEEData      FCCOB3  0 复位期间是否加载数据  加载
	 * */
	 ret=FLASH_DRV_DEFlashPartition(&flashSSDConfig,0x2,0x4,0x0,false,true);
	 DEV_ASSERT(STATUS_SUCCESS==ret);

	 FLASH_DRV_Init(&Flash_InitConfig0,&flashSSDConfig);

	 /* 2020.03.17
	  * 选配分出内存分区段
	  * flexRamFuncCode   FCCOB1   EEE_ENABLE 使能FlexRAM 模拟EEPROM
	  * byteOfQuickWrite  FCCOB4 FCCOB5
	  * pEEPROMStatus     EEPROM状态  结构体中三个状态
	  * */
	 FLASH_DRV_SetFlexRamFunction(&flashSSDConfig,EEE_ENABLE,0x00,NULL);
	 DEV_ASSERT(STATUS_SUCCESS==ret);

	 return ret;
}


/**
 * 时间：2021/01/04
 * 功能：实现往内存写读到的上位机刷写正式程序的版本数据
 ***/
int Self_WriteDataToEEprom(VersionType versiontype)
{
	VersionType version=versiontype;
	uint32_t EEpromaddress;
	status_t ret;

	volatile int exit_code = 0;
/**尝试写单个字节到EEPROM的内存中**/
/* Try to write data to EEPROM if FlexRAM is configured as EEPROM */
   if (flashSSDConfig.EEESize != 0u)
   {
	   switch(version)
	   {
			case BHE3__V:
			{
				EEpromaddress = flashSSDConfig.EERAMBase;  //取出FlexRAM分区最开始的地址,写入BHE3__V七个字符

				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferBHE3__V);
				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferBHE3__V);
			    DEV_ASSERT(STATUS_SUCCESS == ret);

			}break;
			case BHE3L_V:
			{
				EEpromaddress = flashSSDConfig.EERAMBase;  //取出FlexRAM分区最开始的地址,写入BHE3L_V七个字符

				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferBHE3L_V);
				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferBHE3L_V);
			    DEV_ASSERT(STATUS_SUCCESS == ret);

			}break;
			case X5000_V:
			{
				EEpromaddress = flashSSDConfig.EERAMBase;  //取出FlexRAM分区最开始的地址,写入X5000_V七个字符

				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferX5000_V);
				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferX5000_V);
			    DEV_ASSERT(STATUS_SUCCESS == ret);

			}break;
			case M3000SV:
			{
				EEpromaddress = flashSSDConfig.EERAMBase;  //取出FlexRAM分区最开始的地址,写入M3000SV七个字符

				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferM3000SV);
				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferM3000SV);
				DEV_ASSERT(STATUS_SUCCESS == ret);

			}break;
			case USE_FSH:
			{
				EEpromaddress = flashSSDConfig.EERAMBase;  //取出FlexRAM分区最开始的地址,写入M3000SV七个字符

				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferUSE_FSH);
				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferUSE_FSH);
				DEV_ASSERT(STATUS_SUCCESS == ret);

			}break;
			case NUSEFSH:
			{
				EEpromaddress = flashSSDConfig.EERAMBase;  //取出FlexRAM分区最开始的地址,写入M3000SV七个字符

				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferNUSEFSH);
				ret = FLASH_DRV_EEEWrite(&flashSSDConfig, EEpromaddress, SOURCE_BUFFER_SIZE, SourceBufferNUSEFSH);
				DEV_ASSERT(STATUS_SUCCESS == ret);

			}break;
			default:break;
	  }
   }

   /**通过检验第七个数据判断，内存是否写入到14000006**/
   if (SourceBufferBHE3__V[6] != *(uint8_t *)0x14000006)
   {
       /* Failed to write data to EEPROM */
       exit_code = 1u;
       return exit_code;
   }

return exit_code;
}

/**
 * 时间：2021/01/04
 * 功能：实现读数据，并判断当前内存存放的是哪个版本号
 ***/
VersionType Self_ReadDataToArray()
{
	VersionType CurrentVersion=Version_Error;
	VersionCheckStep Step=CheckStep_0;

	CurrentSourceBuffer[0]=*(uint8_t *)0x14000000;
	CurrentSourceBuffer[1]=*(uint8_t *)0x14000001;
	CurrentSourceBuffer[2]=*(uint8_t *)0x14000002;
	CurrentSourceBuffer[3]=*(uint8_t *)0x14000003;
	CurrentSourceBuffer[4]=*(uint8_t *)0x14000004;
	CurrentSourceBuffer[5]=*(uint8_t *)0x14000005;
	CurrentSourceBuffer[6]=*(uint8_t *)0x14000006;

	switch(Step)
	{
		case CheckStep_0:
		{
			if(true==ArrayComparison(CurrentSourceBuffer,SourceBufferBHE3__V))
			{
				CurrentVersion=BHE3__V;
				break;
			}
			else if(false==ArrayComparison(CurrentSourceBuffer,SourceBufferBHE3__V))
			{
				Step=1;
			}
		}

		case CheckStep_1:
		{
			if(true==ArrayComparison(CurrentSourceBuffer,SourceBufferBHE3L_V))
			{
				CurrentVersion=BHE3L_V;
				break;
			}
			else if(false==ArrayComparison(CurrentSourceBuffer,SourceBufferBHE3L_V))
			{
				Step=2;
			}
		}

		case CheckStep_2:
		{
			if(true==ArrayComparison(CurrentSourceBuffer,SourceBufferX5000_V))
			{
				CurrentVersion=X5000_V;
				break;
			}
			else if(false==ArrayComparison(CurrentSourceBuffer,SourceBufferX5000_V))
			{
				Step=3;
			}
		}

		case CheckStep_3:
		{
			if(true==ArrayComparison(CurrentSourceBuffer,SourceBufferM3000SV))
			{
				CurrentVersion=M3000SV;
				break;
			}
			else if(false==ArrayComparison(CurrentSourceBuffer,SourceBufferM3000SV))
			{
				Step=4;
			}
		}
		case CheckStep_4:
		{
			if(true==ArrayComparison(CurrentSourceBuffer,SourceBufferUSE_FSH))
			{
				CurrentVersion=USE_FSH;
				//SetTextValue(InterfaceID_ManualFlashProgram,StartDetect_DisplayBoxID_Display_N_Y_USEFLASH,SourceBufferUSE_FSH);
				//SetTextValue(InterfaceID_ManualFlashProgram,18,SourceBufferUSE_FSH);
				Use_OnLine=true;
				NUse_OnLine=false;
				break;
			}
			else if(false==ArrayComparison(CurrentSourceBuffer,SourceBufferUSE_FSH))
			{
				Step=5;
			}
		}
		case CheckStep_5:
		{
			if(true==ArrayComparison(CurrentSourceBuffer,SourceBufferNUSEFSH))
			{
				CurrentVersion=NUSEFSH;
				//SetTextValue(InterfaceID_ManualFlashProgram,StartDetect_DisplayBoxID_Display_N_Y_USEFLASH,SourceBufferNUSEFSH);
				//SetTextValue(InterfaceID_ManualFlashProgram,18,SourceBufferUSE_FSH);
				Use_OnLine=false;
				NUse_OnLine=true;
				break;
			}
			else if(false==ArrayComparison(CurrentSourceBuffer,SourceBufferNUSEFSH))
			{
				Step=6;
			}
		}
		default:CurrentVersion=Version_Error;
		        break;

	}

	return CurrentVersion;
}

//    	  /**亲测合适，读写直接到内存，正确、实时**/
//    	  Self_WriteDataToEEprom(BHE3__V);
//    	  CurrentReadVersionType=Self_ReadDataToArray();
//    	  SEGGER_RTT_printf(0,"CurrentReadVersionType Ls %d !\n\n",CurrentReadVersionType);
