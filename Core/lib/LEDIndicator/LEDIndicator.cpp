/*
 * LEDIndicator.cpp
 *
 *  Created on: Jul 13, 2025
 *      Author: KunalSuryawanshi
 */

#include "LEDIndicator.h"
#include "stm32f1xx_hal.h"
#include "main.h"

LEDIndicator::LEDIndicator() {
	// TODO Auto-generated constructor stub

}

LEDIndicator::~LEDIndicator() {
	// TODO Auto-generated destructor stub
}

void LEDIndicator::init() {
    // Setup LED GPIOs
}

void LEDIndicator::setStatus(bool voltageOk, bool motorRunning, bool mqttConnected) {
    HAL_GPIO_WritePin(VoltageOK_GPIO_Port, VoltageOK_Pin, voltageOk ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MotorRunning_GPIO_Port, MotorRunning_Pin, motorRunning ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MqttStatus_GPIO_Port, MqttStatus_Pin, mqttConnected ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void LEDIndicator::setDryRunFault() {
    // Blink red or turn on a fault LED
    HAL_GPIO_WritePin(FaultyLED_GPIO_Port, FaultyLED_Pin, GPIO_PIN_SET); // Fault LED
}
