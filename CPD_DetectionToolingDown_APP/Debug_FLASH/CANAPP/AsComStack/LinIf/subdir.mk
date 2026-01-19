################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/LinIf/LinIf.c \
../CANAPP/AsComStack/LinIf/LinIf_Cbk.c \
../CANAPP/AsComStack/LinIf/LinIf_Lcfg.c 

OBJS += \
./CANAPP/AsComStack/LinIf/LinIf.o \
./CANAPP/AsComStack/LinIf/LinIf_Cbk.o \
./CANAPP/AsComStack/LinIf/LinIf_Lcfg.o 

C_DEPS += \
./CANAPP/AsComStack/LinIf/LinIf.d \
./CANAPP/AsComStack/LinIf/LinIf_Cbk.d \
./CANAPP/AsComStack/LinIf/LinIf_Lcfg.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/LinIf/%.o: ../CANAPP/AsComStack/LinIf/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/LinIf/LinIf.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


