/*
 * SystemController.cpp
 *
 *  Created on: Jul 13, 2025
 *      Author: KunalSuryawanshi
 */

#include "SystemController.h"
#include "main.h"

extern "C" void startSystemController() {
	SystemController::getInstance()->startApp();
}

SystemController* SystemController::instance = nullptr;

SystemController::SystemController() {
    gsmEC25 = new GSMEC25(&huart1,"airtelgprs.com\0","","");
    mqttClient = new MQTTClient(*gsmEC25);

    currentState = STATE_IDLE;
}

SystemController::~SystemController() {
	// TODO Auto-generated destructor stub
	delete(gsmEC25);
	delete(mqttClient);
}

void createJSONPayload(char* buffer, size_t len) {
	snprintf(buffer, len,
		"{\"device\":\"device01\",\"status\":\"on\",\"voltage\":230.5,\"current\":2.3,\"timestamp\":%lu}",
		(uint32_t)HAL_GetTick());
}

void SystemController::startApp()
{
	EM_State main_state = EM_INIT;
	while(1)
	{
		switch(main_state)
		{
		case EM_IDEAL:
			//			main_state = EM_INIT;
			break;
		case EM_INIT:
			delay(100);
			if(gsmEC25->Sim_checkOK() == RET_OK) // check module responding
			{
				gsmEC25->Sim_enableVerbosMode();
				if(gsmEC25->Sim_queryCardStatus() == RET_OK) //check simcard present
				{
					main_state = EM_START_GSM;
				}
			}

			break;
		case EM_START_GSM:
			if(!gsmEC25->isInitSuccess)
			{
				gsmEC25->begin();  //set apn one time only if not restarted
			}
			else
				main_state = EM_START_MQTT;

			break;
		case EM_START_MQTT:
		{
		    if (gsmEC25->Sim_isConnectInternet() == RET_OK) {

		        if (!mqttClient->isConnected()) {

		            mqttClient->setBroker("server_id", 1883);
		            mqttClient->setCredentials("myClientID", "username", "password");

		            if (mqttClient->connect()) {
		                printf("MQTT Connected!\n");
		                main_state = EM_MQTT_RUNNING;
		            } else {
		                printf("MQTT Connection Failed!\n");
		                main_state = EM_INIT;
		            }
		        }
		    }
		}
		break;

		case EM_MQTT_RUNNING:
		{
		    // create JSON
		    char jsonPayload[512];
		    createJSONPayload(jsonPayload, sizeof(jsonPayload));
		    printf("Publishing: %s\n", jsonPayload);

		    if (!mqttClient->publish("agri/device01/data", jsonPayload)) {
		        printf("Publish failed — reconnecting\n");
		        main_state = EM_START_MQTT;
		    }

//		    delay(2000);   // publish every 2 seconds

		    // Process incoming MQTT messages
//		    char rx[256];
//		    mqttClient->pollMessages(rx, sizeof(rx));    // Needed for EC25
		}
		break;
		default:
			break;
		}
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(SystemController::getInstance()->gsmEC25 != nullptr)
	{
		SystemController::getInstance()->gsmEC25->handleData(huart);
	}
}

void SystemController::handleGSM()
{
    if (!gsmEC25->isInitSuccess)
    {
        if (gsmEC25->Sim_checkOK() == RET_OK &&
            gsmEC25->Sim_queryCardStatus() == RET_OK)
        {
            if (gsmEC25->Sim_isConnectInternet() == RET_OK)
            {
                gsmEC25->isInitSuccess = true;
            }
            else
            {
                gsmEC25->Sim_connectInternet();
            }
        }
    }
}

