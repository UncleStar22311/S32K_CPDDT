################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/Com/App_Com.c \
../CANAPP/AsComStack/Com/Com.c \
../CANAPP/AsComStack/Com/Com_Cfg.c \
../CANAPP/AsComStack/Com/Com_Lcfg.c 

OBJS += \
./CANAPP/AsComStack/Com/App_Com.o \
./CANAPP/AsComStack/Com/Com.o \
./CANAPP/AsComStack/Com/Com_Cfg.o \
./CANAPP/AsComStack/Com/Com_Lcfg.o 

C_DEPS += \
./CANAPP/AsComStack/Com/App_Com.d \
./CANAPP/AsComStack/Com/Com.d \
./CANAPP/AsComStack/Com/Com_Cfg.d \
./CANAPP/AsComStack/Com/Com_Lcfg.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/Com/%.o: ../CANAPP/AsComStack/Com/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/Com/App_Com.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


