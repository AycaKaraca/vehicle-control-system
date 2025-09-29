################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../modules/motor_driver/Src/motor_driver.c 

OBJS += \
./modules/motor_driver/Src/motor_driver.o 

C_DEPS += \
./modules/motor_driver/Src/motor_driver.d 


# Each subdirectory must supply rules for building sources it contributes
modules/motor_driver/Src/%.o modules/motor_driver/Src/%.su modules/motor_driver/Src/%.cyclo: ../modules/motor_driver/Src/%.c modules/motor_driver/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/telemetry/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/bms/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/motor_driver/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/sensors/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/libs/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-modules-2f-motor_driver-2f-Src

clean-modules-2f-motor_driver-2f-Src:
	-$(RM) ./modules/motor_driver/Src/motor_driver.cyclo ./modules/motor_driver/Src/motor_driver.d ./modules/motor_driver/Src/motor_driver.o ./modules/motor_driver/Src/motor_driver.su

.PHONY: clean-modules-2f-motor_driver-2f-Src

