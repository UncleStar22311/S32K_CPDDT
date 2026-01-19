################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/CanIf/CanIf.c \
../CANAPP/AsComStack/CanIf/CanIf_Lcfg.c 

OBJS += \
./CANAPP/AsComStack/CanIf/CanIf.o \
./CANAPP/AsComStack/CanIf/CanIf_Lcfg.o 

C_DEPS += \
./CANAPP/AsComStack/CanIf/CanIf.d \
./CANAPP/AsComStack/CanIf/CanIf_Lcfg.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/CanIf/%.o: ../CANAPP/AsComStack/CanIf/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/CanIf/CanIf.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


