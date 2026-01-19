################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FlashEeprom/FlashEepromConfiguration.c 

OBJS += \
./FlashEeprom/FlashEepromConfiguration.o 

C_DEPS += \
./FlashEeprom/FlashEepromConfiguration.d 


# Each subdirectory must supply rules for building sources it contributes
FlashEeprom/%.o: ../FlashEeprom/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@FlashEeprom/FlashEepromConfiguration.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


