################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CANAPP/AsComStack/J1939DCM/J1939Dcm.c \
../CANAPP/AsComStack/J1939DCM/J1939Dcm_App.c \
../CANAPP/AsComStack/J1939DCM/J1939Dcm_Cfg.c \
../CANAPP/AsComStack/J1939DCM/J1939_DemIf.c 

OBJS += \
./CANAPP/AsComStack/J1939DCM/J1939Dcm.o \
./CANAPP/AsComStack/J1939DCM/J1939Dcm_App.o \
./CANAPP/AsComStack/J1939DCM/J1939Dcm_Cfg.o \
./CANAPP/AsComStack/J1939DCM/J1939_DemIf.o 

C_DEPS += \
./CANAPP/AsComStack/J1939DCM/J1939Dcm.d \
./CANAPP/AsComStack/J1939DCM/J1939Dcm_App.d \
./CANAPP/AsComStack/J1939DCM/J1939Dcm_Cfg.d \
./CANAPP/AsComStack/J1939DCM/J1939_DemIf.d 


# Each subdirectory must supply rules for building sources it contributes
CANAPP/AsComStack/J1939DCM/%.o: ../CANAPP/AsComStack/J1939DCM/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@CANAPP/AsComStack/J1939DCM/J1939Dcm.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


