################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/UDS/Dcm/App_Dcm.c \
../CANAPP/AsComStack/UDS/Dcm/Dcm.c \
../CANAPP/AsComStack/UDS/Dcm/Dcm_Cbk.c \
../CANAPP/AsComStack/UDS/Dcm/Dcm_Cfg.c \
../CANAPP/AsComStack/UDS/Dcm/Dcm_Lcfg.c 

OBJS += \
./CANAPP/AsComStack/UDS/Dcm/App_Dcm.o \
./CANAPP/AsComStack/UDS/Dcm/Dcm.o \
./CANAPP/AsComStack/UDS/Dcm/Dcm_Cbk.o \
./CANAPP/AsComStack/UDS/Dcm/Dcm_Cfg.o \
./CANAPP/AsComStack/UDS/Dcm/Dcm_Lcfg.o 

C_DEPS += \
./CANAPP/AsComStack/UDS/Dcm/App_Dcm.d \
./CANAPP/AsComStack/UDS/Dcm/Dcm.d \
./CANAPP/AsComStack/UDS/Dcm/Dcm_Cbk.d \
./CANAPP/AsComStack/UDS/Dcm/Dcm_Cfg.d \
./CANAPP/AsComStack/UDS/Dcm/Dcm_Lcfg.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/UDS/Dcm/%.o: ../CANAPP/AsComStack/UDS/Dcm/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/UDS/Dcm/App_Dcm.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


