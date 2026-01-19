################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../IO_ReadWrite/IO_ButtonInterrupt.c \
../IO_ReadWrite/IoHwAb_Dio.c \
../IO_ReadWrite/pin_mux_self.c 

OBJS += \
./IO_ReadWrite/IO_ButtonInterrupt.o \
./IO_ReadWrite/IoHwAb_Dio.o \
./IO_ReadWrite/pin_mux_self.o 

C_DEPS += \
./IO_ReadWrite/IO_ButtonInterrupt.d \
./IO_ReadWrite/IoHwAb_Dio.d \
./IO_ReadWrite/pin_mux_self.d 


# Each subdirectory must supply rules for building sources it contributes
IO_ReadWrite/%.o: ../IO_ReadWrite/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@IO_ReadWrite/IO_ButtonInterrupt.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


