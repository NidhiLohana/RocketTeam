################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include USB_DEVICE/Target/subdir.mk
-include USB_DEVICE/App/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/WindowFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/TransformFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/SupportFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/StatisticsFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/SVMFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/QuaternionMathFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/MatrixFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/InterpolationFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/FilteringFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/FastMathFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/ControllerFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/ComplexMathFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/CommonTables/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/BayesFunctions/subdir.mk
-include Middlewares/Third_Party/CMSIS-DSP/Source/BasicMathFunctions/subdir.mk
-include Middlewares/ST/STM32_USB_Device_Library/Core/Src/subdir.mk
-include Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Src/subdir.mk
-include Drivers/STM32F4xx_HAL_Driver/Src/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := RUCodeTest
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
RUCodeTest.elf \

MAP_FILES += \
RUCodeTest.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
RUCodeTest.list \


# All Target
all: main-build

# Main-build Target
main-build: RUCodeTest.elf secondary-outputs

# Tool invocations
RUCodeTest.elf RUCodeTest.map: $(OBJS) $(USER_OBJS) C:\Projects\RUBoard\RocketTeam\Software\RUCodeTest\STM32F412RGTX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "RUCodeTest.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m4 -T"C:\Projects\RUBoard\RocketTeam\Software\RUCodeTest\STM32F412RGTX_FLASH.ld" --specs=nosys.specs -Wl,-Map="RUCodeTest.map" -Wl,--gc-sections -static --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

RUCodeTest.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "RUCodeTest.list"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) RUCodeTest.elf RUCodeTest.list RUCodeTest.map default.size.stdout
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
