################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include src/system/PureWater/subdir.mk
-include src/system/subdir.mk
-include src/modules/subdir.mk
-include src/drivers/periferals/subdir.mk
-include src/drivers/subdir.mk
-include src/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 

# All Target
all: H2OPureControlCard.axf

# Tool invocations
H2OPureControlCard.axf: $(OBJS) $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: MCU Linker'
	arm-none-eabi-gcc -nostdlib -L"D:\OneDrive\MCUXpressoIDE_11.3.0_5222\workspace\CMSIS_CORE_LPC17xx\Release" -L"D:\OneDrive\MCUXpressoIDE_11.3.0_5222\workspace\FreeRTOS_LPC1968\Release" -Xlinker -Map="H2OPureControlCard.map" -Xlinker --cref -Xlinker --gc-sections -Xlinker -print-memory-usage -mcpu=cortex-m3 -mthumb -T "H2OPureControlCard_Release.ld" -o "H2OPureControlCard.axf" $(OBJS) $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '
	$(MAKE) --no-print-directory post-build

# Other Targets
clean:
	-$(RM) $(EXECUTABLES)$(OBJS)$(C_DEPS) H2OPureControlCard.axf
	-@echo ' '

post-build:
	-@echo 'Performing post-build steps'
	-arm-none-eabi-size "H2OPureControlCard.axf"; # arm-none-eabi-objcopy -v -O binary "H2OPureControlCard.axf" "H2OPureControlCard.bin" ; # checksum -p LPC1768 -d "H2OPureControlCard.bin";
	-@echo ' '

.PHONY: all clean dependents post-build

-include ../makefile.targets
