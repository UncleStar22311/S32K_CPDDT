################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../OfflineDownloader/Downloader_Usart_Driver/downloader_hmi_user_uart.c 

OBJS += \
./OfflineDownloader/Downloader_Usart_Driver/downloader_hmi_user_uart.o 

C_DEPS += \
./OfflineDownloader/Downloader_Usart_Driver/downloader_hmi_user_uart.d 


# Each subdirectory must supply rules for building sources it contributes
OfflineDownloader/Downloader_Usart_Driver/%.o: ../OfflineDownloader/Downloader_Usart_Driver/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@OfflineDownloader/Downloader_Usart_Driver/downloader_hmi_user_uart.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


