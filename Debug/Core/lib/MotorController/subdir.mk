################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.Rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Core/lib/MotorController/MotorController.cpp 

OBJS += \
./Core/lib/MotorController/MotorController.o 

CPP_DEPS += \
./Core/lib/MotorController/MotorController.d 


# Each subdirectory must supply rules for building sources it contributes
Core/lib/MotorController/%.o Core/lib/MotorController/%.su: ../Core/lib/MotorController/%.cpp Core/lib/MotorController/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m3 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../Core/lib -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-lib-2f-MotorController

clean-Core-2f-lib-2f-MotorController:
	-$(RM) ./Core/lib/MotorController/MotorController.d ./Core/lib/MotorController/MotorController.o ./Core/lib/MotorController/MotorController.su

.PHONY: clean-Core-2f-lib-2f-MotorController

