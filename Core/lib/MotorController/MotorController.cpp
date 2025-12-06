/*
 * MotorController.cpp
 *
 *  Created on: Jul 13, 2025
 *      Author: KunalSuryawanshi
 */

#include "MotorController.h"
#include "stm32f1xx_hal.h"
#include "main.h"

MotorController::MotorController() {
	// TODO Auto-generated constructor stub

}

MotorController::~MotorController() {
	// TODO Auto-generated destructor stub
}

void MotorController::init() {
    // GPIO init for relay
}

void MotorController::startMotor() {
    HAL_GPIO_WritePin(MotorRunning_GPIO_Port, MotorRunning_Pin, GPIO_PIN_SET); // motor ON
    running = true;
}

void MotorController::stopMotor() {
    HAL_GPIO_WritePin(MotorRunning_GPIO_Port, MotorRunning_Pin, GPIO_PIN_RESET); // motor OFF
    running = false;
}

bool MotorController::isDryRunDetected() {
    // Optional: use current sensor, float, flow sensor
    return false; // stub for now
}

