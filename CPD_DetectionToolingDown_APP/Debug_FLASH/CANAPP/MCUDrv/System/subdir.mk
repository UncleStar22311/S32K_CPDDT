################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/MCUDrv/System/System.c 

OBJS += \
./CANAPP/MCUDrv/System/System.o 

C_DEPS += \
./CANAPP/MCUDrv/System/System.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/MCUDrv/System/%.o: ../CANAPP/MCUDrv/System/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/MCUDrv/System/System.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


