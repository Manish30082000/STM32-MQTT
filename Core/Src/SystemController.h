/*
 * SystemController.h
 *
 *  Created on: Jul 13, 2025
 *      Author: KunalSuryawanshi
 */

#ifndef SRC_SYSTEMCONTROLLER_H_
#define SRC_SYSTEMCONTROLLER_H_

#include <MotorController/MotorController.h>
#include <VoltageMonitor/VoltageMonitor.h>
#include <LEDIndicator/LEDIndicator.h>
#include <ModeSwitch/ModeSwitch.h>
#include <Drivers/AdcDriver.h>
#include <GSM/GSMEC25.h>
#include <MQTT/MQTTClient.h>

enum SystemState {
    STATE_IDLE,               // Waiting for action
    STATE_CHECK_VOLTAGE,      // Checking RYB voltage
    STATE_CONNECT_MQTT,       // Attempt MQTT connection (if in APP mode)
    STATE_WAIT_FOR_COMMAND,   // Waiting for app command (in APP mode)
    STATE_START_MOTOR,        // Start motor logic
    STATE_MOTOR_RUNNING,      // Monitor motor while it's running
    STATE_STOP_MOTOR,         // Stop motor logic
    STATE_DRY_RUN_PROTECTION, // Dry run fault detected
    STATE_FAULT,              // Any other fault
    STATE_RECOVERY            // Trying to recover from FAULT
};

typedef enum EM_State{
	EM_IDEAL,
	EM_INIT,
	EM_START_GSM,
	EM_START_MQTT,
	EM_MQTT_RUNNING,
	EM_GET_DATA_LTR390,
}EM_State;

volatile SystemState currentState = STATE_IDLE;

class SystemController {
	static SystemController* instance;
	SystemController();
public:

    MQTTClient *mqttClient = nullptr;
    GSMEC25 *gsmEC25 = nullptr;

	// Delete copy constructor and assignment operator to prevent copying
	SystemController(const SystemController&) = delete;
	SystemController& operator=(const SystemController&) = delete;

	// Provide a static method to get the single instance
	static SystemController* getInstance() {
		if(!instance)
			instance = new SystemController();
		return instance;
	}
	~SystemController();
	void startApp();
	void handleGSM();
//	void handleMQTT();
private:

};

#endif /* SRC_SYSTEMCONTROLLER_H_ z*/
