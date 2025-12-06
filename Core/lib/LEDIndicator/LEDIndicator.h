/*
 * LEDIndicator.h
 *
 *  Created on: Jul 13, 2025
 *      Author: KunalSuryawanshi
 */

#ifndef LIB_LEDINDICATOR_LEDINDICATOR_H_
#define LIB_LEDINDICATOR_LEDINDICATOR_H_

class LEDIndicator {
public:
	LEDIndicator();
	~LEDIndicator();
    void init();
    void setStatus(bool voltageOk, bool motorRunning, bool mqttConnected);
    void setDryRunFault();
};

#endif /* LIB_LEDINDICATOR_LEDINDICATOR_H_ */
