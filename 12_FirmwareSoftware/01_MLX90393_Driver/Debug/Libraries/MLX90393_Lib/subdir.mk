################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Libraries/MLX90393_Lib/mlx90393.c 

OBJS += \
./Libraries/MLX90393_Lib/mlx90393.o 

C_DEPS += \
./Libraries/MLX90393_Lib/mlx90393.d 


# Each subdirectory must supply rules for building sources it contributes
Libraries/MLX90393_Lib/%.o Libraries/MLX90393_Lib/%.su Libraries/MLX90393_Lib/%.cyclo: ../Libraries/MLX90393_Lib/%.c Libraries/MLX90393_Lib/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F107xC -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Libraries-2f-MLX90393_Lib

clean-Libraries-2f-MLX90393_Lib:
	-$(RM) ./Libraries/MLX90393_Lib/mlx90393.cyclo ./Libraries/MLX90393_Lib/mlx90393.d ./Libraries/MLX90393_Lib/mlx90393.o ./Libraries/MLX90393_Lib/mlx90393.su

.PHONY: clean-Libraries-2f-MLX90393_Lib

