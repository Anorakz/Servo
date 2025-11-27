################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: GNU Compiler'
	"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/bin/arm-none-eabi-gcc-9.2.1.exe" -c @"device.opt"  -mcpu=cortex-m0plus -march=armv6-m -mthumb -mfloat-abi=soft -I"C:/Users/lin31/Desktop/MCU(2)/servo" -I"C:/Users/lin31/Desktop/MCU(2)/servo/Debug" -I"D:/Ti/CCS/mspm0_sdk_2_04_00_06/source/third_party/CMSIS/Core/Include" -I"D:/Ti/CCS/mspm0_sdk_2_04_00_06/source" -I"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/arm-none-eabi/include/newlib-nano" -I"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/arm-none-eabi/include" -I"C:/Users/lin31/Desktop/MCU(2)/servo/ti/System" -O2 -ffunction-sections -fdata-sections -g -gdwarf-3 -gstrict-dwarf -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)" -std=c99 $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

build-1240398817: ../empty.syscfg
	@echo 'Building file: "$<"'
	@echo 'Invoking: SysConfig'
	"D:/Ti/CCS/ccs/utils/sysconfig_1.24.0/sysconfig_cli.bat" --script "C:/Users/lin31/Desktop/MCU(2)/servo/empty.syscfg" -o "." -s "D:/Ti/CCS/mspm0_sdk_2_04_00_06/.metadata/product.json" --compiler gcc
	@echo 'Finished building: "$<"'
	@echo ' '

device_linker.lds: build-1240398817 ../empty.syscfg
device.opt: build-1240398817
device.lds.genlibs: build-1240398817
ti_msp_dl_config.c: build-1240398817
ti_msp_dl_config.h: build-1240398817
Event.dot: build-1240398817

%.o: ./%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: GNU Compiler'
	"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/bin/arm-none-eabi-gcc-9.2.1.exe" -c @"device.opt"  -mcpu=cortex-m0plus -march=armv6-m -mthumb -mfloat-abi=soft -I"C:/Users/lin31/Desktop/MCU(2)/servo" -I"C:/Users/lin31/Desktop/MCU(2)/servo/Debug" -I"D:/Ti/CCS/mspm0_sdk_2_04_00_06/source/third_party/CMSIS/Core/Include" -I"D:/Ti/CCS/mspm0_sdk_2_04_00_06/source" -I"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/arm-none-eabi/include/newlib-nano" -I"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/arm-none-eabi/include" -I"C:/Users/lin31/Desktop/MCU(2)/servo/ti/System" -O2 -ffunction-sections -fdata-sections -g -gdwarf-3 -gstrict-dwarf -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)" -std=c99 $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

startup_mspm0g350x_gcc.o: D:/Ti/CCS/mspm0_sdk_2_04_00_06/source/ti/devices/msp/m0p/startup_system_files/gcc/startup_mspm0g350x_gcc.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: GNU Compiler'
	"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/bin/arm-none-eabi-gcc-9.2.1.exe" -c @"device.opt"  -mcpu=cortex-m0plus -march=armv6-m -mthumb -mfloat-abi=soft -I"C:/Users/lin31/Desktop/MCU(2)/servo" -I"C:/Users/lin31/Desktop/MCU(2)/servo/Debug" -I"D:/Ti/CCS/mspm0_sdk_2_04_00_06/source/third_party/CMSIS/Core/Include" -I"D:/Ti/CCS/mspm0_sdk_2_04_00_06/source" -I"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/arm-none-eabi/include/newlib-nano" -I"D:/Ti/CCS/gcc_arm_none_eabi_9_2_1/arm-none-eabi/include" -I"C:/Users/lin31/Desktop/MCU(2)/servo/ti/System" -O2 -ffunction-sections -fdata-sections -g -gdwarf-3 -gstrict-dwarf -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)" -std=c99 $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


