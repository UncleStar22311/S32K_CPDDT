################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/CommonHeader/Common.c 

OBJS += \
./CANAPP/CommonHeader/Common.o 

C_DEPS += \
./CANAPP/CommonHeader/Common.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/CommonHeader/%.o: ../CANAPP/CommonHeader/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/CommonHeader/Common.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


