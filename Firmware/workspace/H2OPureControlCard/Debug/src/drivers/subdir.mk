################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/drivers/GPIO_LPC17xx.c \
../src/drivers/i2c.c \
../src/drivers/input.c \
../src/drivers/output.c \
../src/drivers/pwm.c \
../src/drivers/ssp.c \
../src/drivers/tim.c \
../src/drivers/uart.c 

C_DEPS += \
./src/drivers/GPIO_LPC17xx.d \
./src/drivers/i2c.d \
./src/drivers/input.d \
./src/drivers/output.d \
./src/drivers/pwm.d \
./src/drivers/ssp.d \
./src/drivers/tim.d \
./src/drivers/uart.d 

OBJS += \
./src/drivers/GPIO_LPC17xx.o \
./src/drivers/i2c.o \
./src/drivers/input.o \
./src/drivers/output.o \
./src/drivers/pwm.o \
./src/drivers/ssp.o \
./src/drivers/tim.o \
./src/drivers/uart.o 


# Each subdirectory must supply rules for building sources it contributes
src/drivers/%.o: ../src/drivers/%.c src/drivers/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DDEBUG -D__CODE_RED -DCORE_M3 -D__USE_CMSIS=CMSIS_CORE_LPC17xx -D__LPC17XX__ -D__REDLIB__ -I"D:\GIT\UltraPure\Firmware\workspace\StateMachine\inc" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\system\PureWater" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\drivers\periferals" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\drivers" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\modules" -I"D:\GIT\UltraPure\Firmware\workspace\H2OPureControlCard\inc\system" -I"D:\GIT\UltraPure\Firmware\workspace\FreeRTOS_LPC1968\inc" -I"D:\GIT\UltraPure\Firmware\workspace\CMSIS_CORE_LPC17xx\inc" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m3 -mthumb -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-drivers

clean-src-2f-drivers:
	-$(RM) ./src/drivers/GPIO_LPC17xx.d ./src/drivers/GPIO_LPC17xx.o ./src/drivers/i2c.d ./src/drivers/i2c.o ./src/drivers/input.d ./src/drivers/input.o ./src/drivers/output.d ./src/drivers/output.o ./src/drivers/pwm.d ./src/drivers/pwm.o ./src/drivers/ssp.d ./src/drivers/ssp.o ./src/drivers/tim.d ./src/drivers/tim.o ./src/drivers/uart.d ./src/drivers/uart.o

.PHONY: clean-src-2f-drivers

