################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Usart_Screen/Usart_Driver/subdir.mk
-include Usart_Screen/Screen_Driver/subdir.mk
-include SDK/rtos/osif/subdir.mk
-include SDK/platform/drivers/src/pins/subdir.mk
-include SDK/platform/drivers/src/lptmr/subdir.mk
-include SDK/platform/drivers/src/interrupt/subdir.mk
-include SDK/platform/drivers/src/edma/subdir.mk
-include SDK/platform/drivers/src/clock/S32K1xx/subdir.mk
-include SDK/platform/devices/S32K148/startup/subdir.mk
-include SDK/platform/devices/subdir.mk
-include RTT_Printf/subdir.mk
-include Project_Settings/Startup_Code/subdir.mk
-include Os/subdir.mk
-include IO_ReadWrite/subdir.mk
-include Generated_Code/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_SIZE += \
CPD_DetectionToolingDown_APP.siz \


# All Target
all: CPD_DetectionToolingDown_APP.elf secondary-outputs

# Tool invocations
CPD_DetectionToolingDown_APP.elf: $(OBJS) E:/CPD_DetectionTooling_APP_WorkSpace/CPD_DetectionToolingDown_APP/Project_Settings/Linker_Files/S32K148_256_ram.ld $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: Standard S32DS C Linker'
	arm-none-eabi-gcc -o "CPD_DetectionToolingDown_APP.elf" "@CPD_DetectionToolingDown_APP.args"  $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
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

secondary-outputs: $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets
