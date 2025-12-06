################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.Rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Core/lib/Drivers/AdcDriver.cpp 

OBJS += \
./Core/lib/Drivers/AdcDriver.o 

CPP_DEPS += \
./Core/lib/Drivers/AdcDriver.d 


# Each subdirectory must supply rules for building sources it contributes
Core/lib/Drivers/%.o Core/lib/Drivers/%.su: ../Core/lib/Drivers/%.cpp Core/lib/Drivers/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m3 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../Core/lib -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-lib-2f-Drivers

clean-Core-2f-lib-2f-Drivers:
	-$(RM) ./Core/lib/Drivers/AdcDriver.d ./Core/lib/Drivers/AdcDriver.o ./Core/lib/Drivers/AdcDriver.su

.PHONY: clean-Core-2f-lib-2f-Drivers

