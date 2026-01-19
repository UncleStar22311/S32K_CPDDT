################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include include/subdir.mk
-include Usart_Screen/Usart_Driver/subdir.mk
-include Usart_Screen/Screen_Driver/subdir.mk
-include SDK/rtos/osif/subdir.mk
-include SDK/platform/drivers/src/wdog/subdir.mk
-include SDK/platform/drivers/src/pins/subdir.mk
-include SDK/platform/drivers/src/lptmr/subdir.mk
-include SDK/platform/drivers/src/interrupt/subdir.mk
-include SDK/platform/drivers/src/flash/subdir.mk
-include SDK/platform/drivers/src/edma/subdir.mk
-include SDK/platform/drivers/src/clock/S32K1xx/subdir.mk
-include SDK/platform/devices/S32K148/startup/subdir.mk
-include SDK/platform/devices/subdir.mk
-include RTT_Printf/subdir.mk
-include Project_Settings/Startup_Code/subdir.mk
-include Project_Settings/Linker_Files/subdir.mk
-include Os/subdir.mk
-include OfflineDownloader/Downloader_Usart_Driver/subdir.mk
-include OfflineDownloader/Downloader_Cmd_Driver/subdir.mk
-include IO_ReadWrite/subdir.mk
-include Generated_Code/subdir.mk
-include FlashEeprom/subdir.mk
-include CANAPP/MCUDrv/Wdog/subdir.mk
-include CANAPP/MCUDrv/Timer/subdir.mk
-include CANAPP/MCUDrv/System/subdir.mk
-include CANAPP/CommonHeader/subdir.mk
-include CANAPP/BootLoader/subdir.mk
-include CANAPP/AsComStack/UDS/Pdur/subdir.mk
-include CANAPP/AsComStack/UDS/Dcm/subdir.mk
-include CANAPP/AsComStack/UDS/DTC_Collect/subdir.mk
-include CANAPP/AsComStack/UDS/CanTp/subdir.mk
-include CANAPP/AsComStack/LinIf/subdir.mk
-include CANAPP/AsComStack/LinDriver/subdir.mk
-include CANAPP/AsComStack/LinApp/subdir.mk
-include CANAPP/AsComStack/J1939Tp/subdir.mk
-include CANAPP/AsComStack/J1939RM/subdir.mk
-include CANAPP/AsComStack/J1939DCM/subdir.mk
-include CANAPP/AsComStack/Com/subdir.mk
-include CANAPP/AsComStack/CanIf/subdir.mk
-include CANAPP/AsComStack/CanDriver/subdir.mk
-include CANAPP/AsComStack/CanApp/subdir.mk
-include CANAPP/AsComStack/BusOffCheck/subdir.mk
-include Adc_Collection/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
CPD_DetectionToolingDown_APP.hex \

SECONDARY_SIZE += \
CPD_DetectionToolingDown_APP.siz \


# All Target
all: CPD_DetectionToolingDown_APP.elf secondary-outputs

# Tool invocations
CPD_DetectionToolingDown_APP.elf: $(OBJS) E:/2021_万方资料/GS_CPDDT/CPD_DetectionToolingDown_APP/Project_Settings/Linker_Files/S32K148_256_flash.ld $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: Standard S32DS C Linker'
	arm-none-eabi-gcc -o "CPD_DetectionToolingDown_APP.elf" "@CPD_DetectionToolingDown_APP.args"  $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

CPD_DetectionToolingDown_APP.hex: CPD_DetectionToolingDown_APP.elf
	@echo 'Invoking: Standard S32DS Create Flash Image'
	arm-none-eabi-objcopy -O ihex CPD_DetectionToolingDown_APP.elf  "CPD_DetectionToolingDown_APP.hex"
	@echo 'Finished building: $@'
	@echo ' '

CPD_DetectionToolingDown_APP.siz: CPD_DetectionToolingDown_APP.elf
	@echo 'Invoking: Standard S32DS Print Size'
	arm-none-eabi-size --format=berkeley CPD_DetectionToolingDown_APP.elf
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) ./*
	-@echo ' '

secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets
