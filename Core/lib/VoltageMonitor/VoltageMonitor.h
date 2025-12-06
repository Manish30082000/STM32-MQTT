/*
 * VoltageMonitor.h
 *
 *  Created on: Jul 13, 2025
 *      Author: KunalSuryawanshi
 */

#ifndef LIB_VOLTAGEMONITOR_VOLTAGEMONITOR_H_
#define LIB_VOLTAGEMONITOR_VOLTAGEMONITOR_H_

#include "stm32f1xx_hal.h"

class VoltageMonitor {
public:
	VoltageMonitor();
	virtual ~VoltageMonitor();
    void init(); // Init ADC
    void update(uint16_t R,uint16_t Y,uint16_t B); // Update Voltages
    bool isVoltageSafe(); // > 410V on R, Y, B
    uint16_t getLineVoltage(char phase);
private:
    uint16_t voltageR, voltageY, voltageB;
    const uint16_t SAFE_THRESHOLD = 410;
};

#endif /* LIB_VOLTAGEMONITOR_VOLTAGEMONITOR_H_ */
