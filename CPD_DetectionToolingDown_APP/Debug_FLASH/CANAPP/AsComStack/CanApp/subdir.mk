################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/CanApp/CANApp.c 

OBJS += \
./CANAPP/AsComStack/CanApp/CANApp.o 

C_DEPS += \
./CANAPP/AsComStack/CanApp/CANApp.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/CanApp/%.o: ../CANAPP/AsComStack/CanApp/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/CanApp/CANApp.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


