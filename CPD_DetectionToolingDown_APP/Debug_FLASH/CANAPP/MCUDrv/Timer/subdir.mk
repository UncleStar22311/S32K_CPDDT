################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/MCUDrv/Timer/Timer.c 

OBJS += \
./CANAPP/MCUDrv/Timer/Timer.o 

C_DEPS += \
./CANAPP/MCUDrv/Timer/Timer.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/MCUDrv/Timer/%.o: ../CANAPP/MCUDrv/Timer/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/MCUDrv/Timer/Timer.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


