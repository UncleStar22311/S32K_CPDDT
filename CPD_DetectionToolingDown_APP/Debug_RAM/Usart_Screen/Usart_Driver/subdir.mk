################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Usart_Screen/Usart_Driver/hmi_user_uart.c 

OBJS += \
./Usart_Screen/Usart_Driver/hmi_user_uart.o 

C_DEPS += \
./Usart_Screen/Usart_Driver/hmi_user_uart.d 


# Each subdirectory must supply rules for building sources it contributes
Usart_Screen/Usart_Driver/%.o: ../Usart_Screen/Usart_Driver/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@Usart_Screen/Usart_Driver/hmi_user_uart.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


