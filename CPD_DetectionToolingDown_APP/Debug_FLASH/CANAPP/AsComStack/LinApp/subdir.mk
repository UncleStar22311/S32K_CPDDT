################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/LinApp/LINApp.c 

OBJS += \
./CANAPP/AsComStack/LinApp/LINApp.o 

C_DEPS += \
./CANAPP/AsComStack/LinApp/LINApp.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/LinApp/%.o: ../CANAPP/AsComStack/LinApp/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/LinApp/LINApp.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


