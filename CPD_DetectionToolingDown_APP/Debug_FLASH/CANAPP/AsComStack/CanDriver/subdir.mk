################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/CanDriver/Can.c \
../CANAPP/AsComStack/CanDriver/Can_PBcfg.c 

OBJS += \
./CANAPP/AsComStack/CanDriver/Can.o \
./CANAPP/AsComStack/CanDriver/Can_PBcfg.o 

C_DEPS += \
./CANAPP/AsComStack/CanDriver/Can.d \
./CANAPP/AsComStack/CanDriver/Can_PBcfg.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/CanDriver/%.o: ../CANAPP/AsComStack/CanDriver/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/CanDriver/Can.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


