################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Usart_Screen/Screen_Driver/ArrayCharacterComparison.c \
../Usart_Screen/Screen_Driver/ArrayStringDisplayTextModule.c \
../Usart_Screen/Screen_Driver/cmd_queue.c \
../Usart_Screen/Screen_Driver/hmi_driver.c \
../Usart_Screen/Screen_Driver/ulitity.c 

OBJS += \
./Usart_Screen/Screen_Driver/ArrayCharacterComparison.o \
./Usart_Screen/Screen_Driver/ArrayStringDisplayTextModule.o \
./Usart_Screen/Screen_Driver/cmd_queue.o \
./Usart_Screen/Screen_Driver/hmi_driver.o \
./Usart_Screen/Screen_Driver/ulitity.o 

C_DEPS += \
./Usart_Screen/Screen_Driver/ArrayCharacterComparison.d \
./Usart_Screen/Screen_Driver/ArrayStringDisplayTextModule.d \
./Usart_Screen/Screen_Driver/cmd_queue.d \
./Usart_Screen/Screen_Driver/hmi_driver.d \
./Usart_Screen/Screen_Driver/ulitity.d 


# Each subdirectory must supply rules for building sources it contributes
Usart_Screen/Screen_Driver/%.o: ../Usart_Screen/Screen_Driver/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@Usart_Screen/Screen_Driver/ArrayCharacterComparison.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


