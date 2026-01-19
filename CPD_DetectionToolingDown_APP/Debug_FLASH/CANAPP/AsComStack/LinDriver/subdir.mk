################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/LinDriver/Lin.c \
../CANAPP/AsComStack/LinDriver/Lin_LCfg.c 

OBJS += \
./CANAPP/AsComStack/LinDriver/Lin.o \
./CANAPP/AsComStack/LinDriver/Lin_LCfg.o 

C_DEPS += \
./CANAPP/AsComStack/LinDriver/Lin.d \
./CANAPP/AsComStack/LinDriver/Lin_LCfg.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/LinDriver/%.o: ../CANAPP/AsComStack/LinDriver/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/LinDriver/Lin.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


