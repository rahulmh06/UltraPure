################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/Fault.c \
../src/LockGuard.c \
../src/StateMachine.c \
../src/fb_allocator.c \
../src/sm_allocator.c \
../src/x_allocator.c 

C_DEPS += \
./src/Fault.d \
./src/LockGuard.d \
./src/StateMachine.d \
./src/fb_allocator.d \
./src/sm_allocator.d \
./src/x_allocator.d 

OBJS += \
./src/Fault.o \
./src/LockGuard.o \
./src/StateMachine.o \
./src/fb_allocator.o \
./src/sm_allocator.o \
./src/x_allocator.o 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.c src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -DDEBUG -D__CODE_RED -D__REDLIB__ -I"D:\GIT\UltraPure\Firmware\workspace\StateMachine\inc" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m3 -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src

clean-src:
	-$(RM) ./src/Fault.d ./src/Fault.o ./src/LockGuard.d ./src/LockGuard.o ./src/StateMachine.d ./src/StateMachine.o ./src/fb_allocator.d ./src/fb_allocator.o ./src/sm_allocator.d ./src/sm_allocator.o ./src/x_allocator.d ./src/x_allocator.o

.PHONY: clean-src

