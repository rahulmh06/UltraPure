################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/drivers/periferals/ADS1118.c \
../src/drivers/periferals/AMS5915.c \
../src/drivers/periferals/AT24C512.c \
../src/drivers/periferals/DG409.c \
../src/drivers/periferals/L7987L.c \
../src/drivers/periferals/MCZ33996.c 

OBJS += \
./src/drivers/periferals/ADS1118.o \
./src/drivers/periferals/AMS5915.o \
./src/drivers/periferals/AT24C512.o \
./src/drivers/periferals/DG409.o \
./src/drivers/periferals/L7987L.o \
./src/drivers/periferals/MCZ33996.o 

C_DEPS += \
./src/drivers/periferals/ADS1118.d \
./src/drivers/periferals/AMS5915.d \
./src/drivers/periferals/AT24C512.d \
./src/drivers/periferals/DG409.d \
./src/drivers/periferals/L7987L.d \
./src/drivers/periferals/MCZ33996.d 


# Each subdirectory must supply rules for building sources it contributes
src/drivers/periferals/%.o: ../src/drivers/periferals/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DNDEBUG -D__CODE_RED -DCORE_M3 -D__USE_CMSIS=CMSIS_CORE_LPC17xx -D__LPC17XX__ -D__REDLIB__ -I"D:\OneDrive\MCUXpressoIDE_11.3.0_5222\workspace\H2OPureControlCard\inc" -I"D:\OneDrive\MCUXpressoIDE_11.3.0_5222\workspace\FreeRTOS_LPC1968\inc" -I"D:\OneDrive\MCUXpressoIDE_11.3.0_5222\workspace\CMSIS_CORE_LPC17xx\inc" -Os -fno-common -g -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fmacro-prefix-map="../$(@D)/"=. -mcpu=cortex-m3 -mthumb -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


