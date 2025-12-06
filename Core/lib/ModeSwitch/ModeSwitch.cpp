/*
 * ModeSwitch.cpp
 *
 *  Created on: Jul 14, 2025
 *      Author: KunalSuryawanshi
 */

#include <ModeSwitch/ModeSwitch.h>
#include "stm32f1xx_hal.h"
#include "main.h"

ModeSwitch::ModeSwitch() {
	// TODO Auto-generated constructor stub

}

ModeSwitch::~ModeSwitch() {
	// TODO Auto-generated destructor stub
}


void ModeSwitch::init() {
    // GPIO init for mode buttons
}

ControlMode ModeSwitch::getMode() {
    GPIO_PinState autoState = HAL_GPIO_ReadPin(ReadAuto_GPIO_Port, ReadAuto_Pin);
    GPIO_PinState manualState = HAL_GPIO_ReadPin(ReadManual_GPIO_Port, ReadManual_Pin);

    bool isAuto = (autoState == GPIO_PIN_RESET);
    bool isManual = (manualState == GPIO_PIN_RESET);

    ControlMode mode = MODE_APP;
    if (isAuto) {
        mode = MODE_AUTO;
    } else if (isManual) {
        mode = MODE_MANUAL;
    }

    HAL_GPIO_WritePin(AutoModeLED_GPIO_Port, AutoModeLED_Pin, (mode == MODE_AUTO) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ManualModeLED_GPIO_Port, ManualModeLED_Pin, (mode == MODE_MANUAL) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    // APP LED control here if needed
    return mode;
}

