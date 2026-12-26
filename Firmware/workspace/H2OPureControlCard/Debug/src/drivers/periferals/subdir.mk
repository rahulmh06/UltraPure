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

C_DEPS += \
./src/drivers/periferals/ADS1118.d \
./src/drivers/periferals/AMS5915.d \
./src/drivers/periferals/AT24C512.d \
./src/drivers/periferals/DG409.d \
./src/drivers/periferals/L7987L.d \
./src/drivers/periferals/MCZ33996.d 

OBJS += \
./src/drivers/periferals/ADS1118.o \
./src/drivers/periferals/AMS5915.o \
./src/drivers/periferals/AT24C512.o \
./src/drivers/periferals/DG409.o \
./src/drivers/periferals/L7987L.o \
./src/drivers/periferals/MCZ33996.o 


# Each subdirectory must supply rules for building sources it contributes
src/drivers/periferals/%.o: ../src/drivers/periferals/%.c src/drivers/periferals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DDEBUG -D__CODE_RED -DCORE_M3 -D__USE_CMSIS=CMSIS_CORE_LPC17xx -D__LPC17XX__ -D__REDLIB__ -I"D:\GIT\UltraPure\Firmware\workspace\StateMachine\inc" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\system\PureWater" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\drivers\periferals" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\drivers" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\modules" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\system" -I"D:\GIT\UltraPure\Firmware\workspace\FreeRTOS_LPC1968\inc" -I"D:\GIT\UltraPure\Firmware\workspace\CMSIS_CORE_LPC17xx\inc" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m3 -mthumb -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-drivers-2f-periferals

clean-src-2f-drivers-2f-periferals:
	-$(RM) ./src/drivers/periferals/ADS1118.d ./src/drivers/periferals/ADS1118.o ./src/drivers/periferals/AMS5915.d ./src/drivers/periferals/AMS5915.o ./src/drivers/periferals/AT24C512.d ./src/drivers/periferals/AT24C512.o ./src/drivers/periferals/DG409.d ./src/drivers/periferals/DG409.o ./src/drivers/periferals/L7987L.d ./src/drivers/periferals/L7987L.o ./src/drivers/periferals/MCZ33996.d ./src/drivers/periferals/MCZ33996.o

.PHONY: clean-src-2f-drivers-2f-periferals

