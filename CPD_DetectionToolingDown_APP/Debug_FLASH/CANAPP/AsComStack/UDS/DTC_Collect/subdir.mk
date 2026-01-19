################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/UDS/DTC_Collect/App_Dtc.c \
../CANAPP/AsComStack/UDS/DTC_Collect/DTC_Collect.c 

OBJS += \
./CANAPP/AsComStack/UDS/DTC_Collect/App_Dtc.o \
./CANAPP/AsComStack/UDS/DTC_Collect/DTC_Collect.o 

C_DEPS += \
./CANAPP/AsComStack/UDS/DTC_Collect/App_Dtc.d \
./CANAPP/AsComStack/UDS/DTC_Collect/DTC_Collect.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/UDS/DTC_Collect/%.o: ../CANAPP/AsComStack/UDS/DTC_Collect/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/UDS/DTC_Collect/App_Dtc.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


