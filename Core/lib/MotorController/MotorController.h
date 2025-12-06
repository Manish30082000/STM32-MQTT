/*
 * MotorController.h
 *
 *  Created on: Jul 13, 2025
 *      Author: KunalSuryawanshi
 */

#ifndef LIB_MOTORCONTROLLER_MOTORCONTROLLER_H_
#define LIB_MOTORCONTROLLER_MOTORCONTROLLER_H_

#include "stm32f1xx_hal.h"

class MotorController {
public:
	MotorController();
	virtual ~MotorController();

    void init();
    void startMotor();
    void stopMotor();
    bool isDryRunDetected();
private:
    bool running = false;
};

#endif /* LIB_MOTORCONTROLLER_MOTORCONTROLLER_H_ */
