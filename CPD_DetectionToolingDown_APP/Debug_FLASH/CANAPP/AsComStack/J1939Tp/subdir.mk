################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/J1939Tp/J1939Tp.c \
../CANAPP/AsComStack/J1939Tp/J1939Tp_Lcfg.c 

OBJS += \
./CANAPP/AsComStack/J1939Tp/J1939Tp.o \
./CANAPP/AsComStack/J1939Tp/J1939Tp_Lcfg.o 

C_DEPS += \
./CANAPP/AsComStack/J1939Tp/J1939Tp.d \
./CANAPP/AsComStack/J1939Tp/J1939Tp_Lcfg.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/J1939Tp/%.o: ../CANAPP/AsComStack/J1939Tp/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/J1939Tp/J1939Tp.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


