################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../libs/Src/dashboard_controls.c \
../libs/Src/geo_to_pixel.c \
../libs/Src/mapping.c 

OBJS += \
./libs/Src/dashboard_controls.o \
./libs/Src/geo_to_pixel.o \
./libs/Src/mapping.o 

C_DEPS += \
./libs/Src/dashboard_controls.d \
./libs/Src/geo_to_pixel.d \
./libs/Src/mapping.d 


# Each subdirectory must supply rules for building sources it contributes
libs/Src/%.o libs/Src/%.su libs/Src/%.cyclo: ../libs/Src/%.c libs/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/telemetry/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/bms/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/motor_driver/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/modules/sensors/Inc" -I"C:/Users/karac/STM32CubeIDE/workspace_1.19.0/AKS_Alfa_Eta/libs/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-libs-2f-Src

clean-libs-2f-Src:
	-$(RM) ./libs/Src/dashboard_controls.cyclo ./libs/Src/dashboard_controls.d ./libs/Src/dashboard_controls.o ./libs/Src/dashboard_controls.su ./libs/Src/geo_to_pixel.cyclo ./libs/Src/geo_to_pixel.d ./libs/Src/geo_to_pixel.o ./libs/Src/geo_to_pixel.su ./libs/Src/mapping.cyclo ./libs/Src/mapping.d ./libs/Src/mapping.o ./libs/Src/mapping.su

.PHONY: clean-libs-2f-Src

