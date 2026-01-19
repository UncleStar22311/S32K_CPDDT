################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/MCUDrv/Wdog/WDog.c 

OBJS += \
./CANAPP/MCUDrv/Wdog/WDog.o 

C_DEPS += \
./CANAPP/MCUDrv/Wdog/WDog.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/MCUDrv/Wdog/%.o: ../CANAPP/MCUDrv/Wdog/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/MCUDrv/Wdog/WDog.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


