################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/modules/Flow.c \
../src/modules/Level.c \
../src/modules/command_interface.c \
../src/modules/conductivity.c \
../src/modules/leak.c \
../src/modules/output_controller.c \
../src/modules/signature.c \
../src/modules/status_indicator.c \
../src/modules/system_info.c \
../src/modules/timeKeeper.c \
../src/modules/uvLight.c 

C_DEPS += \
./src/modules/Flow.d \
./src/modules/Level.d \
./src/modules/command_interface.d \
./src/modules/conductivity.d \
./src/modules/leak.d \
./src/modules/output_controller.d \
./src/modules/signature.d \
./src/modules/status_indicator.d \
./src/modules/system_info.d \
./src/modules/timeKeeper.d \
./src/modules/uvLight.d 

OBJS += \
./src/modules/Flow.o \
./src/modules/Level.o \
./src/modules/command_interface.o \
./src/modules/conductivity.o \
./src/modules/leak.o \
./src/modules/output_controller.o \
./src/modules/signature.o \
./src/modules/status_indicator.o \
./src/modules/system_info.o \
./src/modules/timeKeeper.o \
./src/modules/uvLight.o 


# Each subdirectory must supply rules for building sources it contributes
src/modules/%.o: ../src/modules/%.c src/modules/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DDEBUG -D__CODE_RED -DCORE_M3 -D__USE_CMSIS=CMSIS_CORE_LPC17xx -D__LPC17XX__ -D__REDLIB__ -I"D:\GIT\UltraPure\Firmware\workspace\StateMachine\inc" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\system\PureWater" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\drivers\periferals" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\drivers" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\modules" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\system" -I"D:\GIT\UltraPure\Firmware\workspace\FreeRTOS_LPC1968\inc" -I"D:\GIT\UltraPure\Firmware\workspace\CMSIS_CORE_LPC17xx\inc" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m3 -mthumb -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-modules

clean-src-2f-modules:
	-$(RM) ./src/modules/Flow.d ./src/modules/Flow.o ./src/modules/Level.d ./src/modules/Level.o ./src/modules/command_interface.d ./src/modules/command_interface.o ./src/modules/conductivity.d ./src/modules/conductivity.o ./src/modules/leak.d ./src/modules/leak.o ./src/modules/output_controller.d ./src/modules/output_controller.o ./src/modules/signature.d ./src/modules/signature.o ./src/modules/status_indicator.d ./src/modules/status_indicator.o ./src/modules/system_info.d ./src/modules/system_info.o ./src/modules/timeKeeper.d ./src/modules/timeKeeper.o ./src/modules/uvLight.d ./src/modules/uvLight.o

.PHONY: clean-src-2f-modules

