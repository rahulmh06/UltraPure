################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include src/system/UltraPureWater/subdir.mk
-include src/system/PureWater/subdir.mk
-include src/system/subdir.mk
-include src/modules/subdir.mk
-include src/drivers/periferals/subdir.mk
-include src/drivers/subdir.mk
-include src/subdir.mk
ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := H2OPureControlCard
BUILD_ARTIFACT_EXTENSION := axf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 

# All Target
all:
	+@$(MAKE) --no-print-directory main-build && $(MAKE) --no-print-directory post-build

# Main-build Target
main-build: H2OPureControlCard.axf

# Tool invocations
H2OPureControlCard.axf: $(OBJS) $(USER_OBJS) makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Building target: $@'
	@echo 'Invoking: MCU Linker'
	arm-none-eabi-gcc -nostdlib -L"D:\GIT\UltraPure\Firmware\workspace\CMSIS_CORE_LPC17xx\Debug" -L"D:\GIT\UltraPure\Firmware\workspace\StateMachine\Debug" -L"D:\GIT\UltraPure\Firmware\workspace\FreeRTOS_LPC1968\Debug" -Xlinker -Map="H2OPureControlCard.map" -Xlinker --cref -Xlinker --gc-sections -Xlinker -print-memory-usage -mcpu=cortex-m3 -mthumb -T H2OPureControlCard_Debug.ld -o "H2OPureControlCard.axf" $(OBJS) $(USER_OBJS) $(LIBS) -lCMSIS_CORE_LPC17xx -lFreeRTOS_LPC1968 -lStateMachine
	@echo 'Finished building target: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) H2OPureControlCard.axf
	-@echo ' '

post-build:
	-@echo 'Performing post-build steps'
	-arm-none-eabi-size "H2OPureControlCard.axf"; # arm-none-eabi-objcopy -v -O binary "H2OPureControlCard.axf" "H2OPureControlCard.bin" ; # checksum -p LPC1768 -d "H2OPureControlCard.bin";
	-@echo ' '

.PHONY: all clean dependents main-build post-build

-include ../makefile.targets
