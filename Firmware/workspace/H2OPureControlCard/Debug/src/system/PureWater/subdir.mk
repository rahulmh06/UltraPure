################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/system/PureWater/PureWaterControl.c \
../src/system/PureWater/SM_PureWater.c 

C_DEPS += \
./src/system/PureWater/PureWaterControl.d \
./src/system/PureWater/SM_PureWater.d 

OBJS += \
./src/system/PureWater/PureWaterControl.o \
./src/system/PureWater/SM_PureWater.o 


# Each subdirectory must supply rules for building sources it contributes
src/system/PureWater/%.o: ../src/system/PureWater/%.c src/system/PureWater/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DDEBUG -D__CODE_RED -DCORE_M3 -D__USE_CMSIS=CMSIS_CORE_LPC17xx -D__LPC17XX__ -D__REDLIB__ -I"D:\GIT\UltraPure\Firmware\workspace\StateMachine\inc" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\system\PureWater" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\drivers\periferals" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\drivers" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\modules" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\system" -I"D:\GIT\UltraPure\Firmware\workspace\FreeRTOS_LPC1968\inc" -I"D:\GIT\UltraPure\Firmware\workspace\CMSIS_CORE_LPC17xx\inc" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m3 -mthumb -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-system-2f-PureWater

clean-src-2f-system-2f-PureWater:
	-$(RM) ./src/system/PureWater/PureWaterControl.d ./src/system/PureWater/PureWaterControl.o ./src/system/PureWater/SM_PureWater.d ./src/system/PureWater/SM_PureWater.o

.PHONY: clean-src-2f-system-2f-PureWater

