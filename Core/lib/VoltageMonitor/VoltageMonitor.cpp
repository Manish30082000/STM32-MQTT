/*
 * VoltageMonitor.cpp
 *
 *  Created on: Jul 13, 2025
 *      Author: KunalSuryawanshi
 */

#include "VoltageMonitor.h"

VoltageMonitor::VoltageMonitor() {
	// TODO Auto-generated constructor stub

}

VoltageMonitor::~VoltageMonitor() {
	// TODO Auto-generated destructor stub
}

void VoltageMonitor::init() {
    // Configure ADC here if needed
}

void VoltageMonitor::update(uint16_t R,uint16_t Y,uint16_t B) {
    voltageR = R; // channel for phase R
    voltageY = Y; // channel for phase Y
    voltageB = B; // channel for phase B
}

bool VoltageMonitor::isVoltageSafe() {
    return voltageR > SAFE_THRESHOLD &&
           voltageY > SAFE_THRESHOLD &&
           voltageB > SAFE_THRESHOLD;
}

uint16_t VoltageMonitor::getLineVoltage(char phase) {
    switch (phase) {
        case 'R': return voltageR;
        case 'Y': return voltageY;
        case 'B': return voltageB;
        default: return 0;
    }
}
