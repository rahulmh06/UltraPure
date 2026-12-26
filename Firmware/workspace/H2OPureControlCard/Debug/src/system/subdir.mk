################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/system/config.c \
../src/system/utility.c 

C_DEPS += \
./src/system/config.d \
./src/system/utility.d 

OBJS += \
./src/system/config.o \
./src/system/utility.o 


# Each subdirectory must supply rules for building sources it contributes
src/system/%.o: ../src/system/%.c src/system/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DDEBUG -D__CODE_RED -DCORE_M3 -D__USE_CMSIS=CMSIS_CORE_LPC17xx -D__LPC17XX__ -D__REDLIB__ -I"D:\GIT\UltraPure\Firmware\workspace\StateMachine\inc" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\system\PureWater" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\drivers\periferals" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\drivers" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\modules" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\system" -I"D:\GIT\UltraPure\Firmware\workspace\FreeRTOS_LPC1968\inc" -I"D:\GIT\UltraPure\Firmware\workspace\CMSIS_CORE_LPC17xx\inc" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m3 -mthumb -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-system

clean-src-2f-system:
	-$(RM) ./src/system/config.d ./src/system/config.o ./src/system/utility.d ./src/system/utility.o

.PHONY: clean-src-2f-system

