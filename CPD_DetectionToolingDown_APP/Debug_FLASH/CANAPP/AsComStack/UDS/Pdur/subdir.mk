################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/UDS/Pdur/PduR.c \
../CANAPP/AsComStack/UDS/Pdur/PduR_Cfg.c \
../CANAPP/AsComStack/UDS/Pdur/PduR_Lcfg.c \
../CANAPP/AsComStack/UDS/Pdur/PduR_PBcfg.c 

OBJS += \
./CANAPP/AsComStack/UDS/Pdur/PduR.o \
./CANAPP/AsComStack/UDS/Pdur/PduR_Cfg.o \
./CANAPP/AsComStack/UDS/Pdur/PduR_Lcfg.o \
./CANAPP/AsComStack/UDS/Pdur/PduR_PBcfg.o 

C_DEPS += \
./CANAPP/AsComStack/UDS/Pdur/PduR.d \
./CANAPP/AsComStack/UDS/Pdur/PduR_Cfg.d \
./CANAPP/AsComStack/UDS/Pdur/PduR_Lcfg.d \
./CANAPP/AsComStack/UDS/Pdur/PduR_PBcfg.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/UDS/Pdur/%.o: ../CANAPP/AsComStack/UDS/Pdur/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/UDS/Pdur/PduR.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


