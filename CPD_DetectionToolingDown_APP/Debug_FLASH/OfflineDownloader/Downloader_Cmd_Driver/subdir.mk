################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../OfflineDownloader/Downloader_Cmd_Driver/Downloader_hmi_cmd_driver.c \
../OfflineDownloader/Downloader_Cmd_Driver/Downloader_hmi_cmd_queue.c 

OBJS += \
./OfflineDownloader/Downloader_Cmd_Driver/Downloader_hmi_cmd_driver.o \
./OfflineDownloader/Downloader_Cmd_Driver/Downloader_hmi_cmd_queue.o 

C_DEPS += \
./OfflineDownloader/Downloader_Cmd_Driver/Downloader_hmi_cmd_driver.d \
./OfflineDownloader/Downloader_Cmd_Driver/Downloader_hmi_cmd_queue.d 


# Each subdirectory must supply rules for building sources it contributes
OfflineDownloader/Downloader_Cmd_Driver/%.o: ../OfflineDownloader/Downloader_Cmd_Driver/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@OfflineDownloader/Downloader_Cmd_Driver/Downloader_hmi_cmd_driver.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


