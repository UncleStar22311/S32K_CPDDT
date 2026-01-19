################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/UDS/CanTp/CanTp.c \
../CANAPP/AsComStack/UDS/CanTp/CanTp_PBcfg.c 

OBJS += \
./CANAPP/AsComStack/UDS/CanTp/CanTp.o \
./CANAPP/AsComStack/UDS/CanTp/CanTp_PBcfg.o 

C_DEPS += \
./CANAPP/AsComStack/UDS/CanTp/CanTp.d \
./CANAPP/AsComStack/UDS/CanTp/CanTp_PBcfg.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/UDS/CanTp/%.o: ../CANAPP/AsComStack/UDS/CanTp/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/UDS/CanTp/CanTp.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


