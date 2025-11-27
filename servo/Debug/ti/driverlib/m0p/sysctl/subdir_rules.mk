################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
ti/driverlib/m0p/sysctl/%.o: ../ti/driverlib/m0p/sysctl/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: GNU Compiler'
	"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/bin/arm-none-eabi-gcc-9.2.1.exe" -c @"device.opt"  -mcpu=cortex-m0plus -march=armv6-m -mthumb -mfloat-abi=soft -I"C:/Users/lin31/Desktop/MCU(2)/servo" -I"C:/Users/lin31/Desktop/MCU(2)/servo/Debug" -I"D:/Ti/CCS/mspm0_sdk_2_04_00_06/source/third_party/CMSIS/Core/Include" -I"D:/Ti/CCS/mspm0_sdk_2_04_00_06/source" -I"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/arm-none-eabi/include/newlib-nano" -I"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/arm-none-eabi/include" -I"C:/Users/lin31/Desktop/MCU(2)/servo/ti/System" -O2 -ffunction-sections -fdata-sections -g -gdwarf-3 -gstrict-dwarf -Wall -MMD -MP -MF"ti/driverlib/m0p/sysctl/$(basename $(<F)).d_raw" -MT"$(@)" -std=c99 $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


