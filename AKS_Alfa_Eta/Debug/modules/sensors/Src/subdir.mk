################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../modules/sensors/Src/alarm.c \
../modules/sensors/Src/sensors.c 

OBJS += \
./modules/sensors/Src/alarm.o \
./modules/sensors/Src/sensors.o 

C_DEPS += \
./modules/sensors/Src/alarm.d \
./modules/sensors/Src/sensors.d 


# Each subdirectory must supply rules for building sources it contributes
modules/sensors/Src/%.o modules/sensors/Src/%.su modules/sensors/Src/%.cyclo: ../modules/sensors/Src/%.c modules/sensors/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/telemetry/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/bms/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/motor_driver/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/sensors/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/libs/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-modules-2f-sensors-2f-Src

clean-modules-2f-sensors-2f-Src:
	-$(RM) ./modules/sensors/Src/alarm.cyclo ./modules/sensors/Src/alarm.d ./modules/sensors/Src/alarm.o ./modules/sensors/Src/alarm.su ./modules/sensors/Src/sensors.cyclo ./modules/sensors/Src/sensors.d ./modules/sensors/Src/sensors.o ./modules/sensors/Src/sensors.su

.PHONY: clean-modules-2f-sensors-2f-Src

