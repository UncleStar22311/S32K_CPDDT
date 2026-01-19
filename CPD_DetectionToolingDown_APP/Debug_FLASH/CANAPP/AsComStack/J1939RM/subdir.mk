################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/J1939RM/J1939Rm.c \
../CANAPP/AsComStack/J1939RM/J1939Rm_Cfg.c 

OBJS += \
./CANAPP/AsComStack/J1939RM/J1939Rm.o \
./CANAPP/AsComStack/J1939RM/J1939Rm_Cfg.o 

C_DEPS += \
./CANAPP/AsComStack/J1939RM/J1939Rm.d \
./CANAPP/AsComStack/J1939RM/J1939Rm_Cfg.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/J1939RM/%.o: ../CANAPP/AsComStack/J1939RM/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/J1939RM/J1939Rm.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


