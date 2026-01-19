################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../RTT_Printf/SEGGER_RTT.c \
../RTT_Printf/SEGGER_RTT_printf.c 

OBJS += \
./RTT_Printf/SEGGER_RTT.o \
./RTT_Printf/SEGGER_RTT_printf.o 

C_DEPS += \
./RTT_Printf/SEGGER_RTT.d \
./RTT_Printf/SEGGER_RTT_printf.d 


# Each subdirectory must supply rules for building sources it contributes
RTT_Printf/%.o: ../RTT_Printf/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@RTT_Printf/SEGGER_RTT.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


