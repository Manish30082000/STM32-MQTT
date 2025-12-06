################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.Rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Core/lib/GSM/GSMEC25.cpp 

OBJS += \
./Core/lib/GSM/GSMEC25.o 

CPP_DEPS += \
./Core/lib/GSM/GSMEC25.d 


# Each subdirectory must supply rules for building sources it contributes
Core/lib/GSM/%.o Core/lib/GSM/%.su: ../Core/lib/GSM/%.cpp Core/lib/GSM/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m3 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../Core/lib -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-lib-2f-GSM

clean-Core-2f-lib-2f-GSM:
	-$(RM) ./Core/lib/GSM/GSMEC25.d ./Core/lib/GSM/GSMEC25.o ./Core/lib/GSM/GSMEC25.su

.PHONY: clean-Core-2f-lib-2f-GSM

