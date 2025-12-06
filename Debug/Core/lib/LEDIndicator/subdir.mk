################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.Rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Core/lib/LEDIndicator/LEDIndicator.cpp 

OBJS += \
./Core/lib/LEDIndicator/LEDIndicator.o 

CPP_DEPS += \
./Core/lib/LEDIndicator/LEDIndicator.d 


# Each subdirectory must supply rules for building sources it contributes
Core/lib/LEDIndicator/%.o Core/lib/LEDIndicator/%.su: ../Core/lib/LEDIndicator/%.cpp Core/lib/LEDIndicator/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m3 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../Core/lib -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-lib-2f-LEDIndicator

clean-Core-2f-lib-2f-LEDIndicator:
	-$(RM) ./Core/lib/LEDIndicator/LEDIndicator.d ./Core/lib/LEDIndicator/LEDIndicator.o ./Core/lib/LEDIndicator/LEDIndicator.su

.PHONY: clean-Core-2f-lib-2f-LEDIndicator

