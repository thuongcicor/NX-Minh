################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/IQS231B_Lib/IQS231B.c 

OBJS += \
./Drivers/IQS231B_Lib/IQS231B.o 

C_DEPS += \
./Drivers/IQS231B_Lib/IQS231B.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/IQS231B_Lib/%.o Drivers/IQS231B_Lib/%.su Drivers/IQS231B_Lib/%.cyclo: ../Drivers/IQS231B_Lib/%.c Drivers/IQS231B_Lib/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-IQS231B_Lib

clean-Drivers-2f-IQS231B_Lib:
	-$(RM) ./Drivers/IQS231B_Lib/IQS231B.cyclo ./Drivers/IQS231B_Lib/IQS231B.d ./Drivers/IQS231B_Lib/IQS231B.o ./Drivers/IQS231B_Lib/IQS231B.su

.PHONY: clean-Drivers-2f-IQS231B_Lib

