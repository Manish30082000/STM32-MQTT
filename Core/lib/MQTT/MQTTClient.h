/*
 * MQTTClient.h
 *
 *  Created on: Jul 18, 2025
 *      Author: KunalSuryawanshi
 */

#ifndef LIB_MQTT_MQTTCLIENT_H_
#define LIB_MQTT_MQTTCLIENT_H_

#include <GSM/GSMEC25.h>
#include <cstring>  // For strcpy, strlen, etc.

class MQTTClient {
private:
    GSMEC25& _gsm;

    char _broker[32];     // IP or domain name
    int _port;

    char _clientId[32];
    char _username[32];
    char _password[32];

public:
    bool isInit = false;

    MQTTClient(GSMEC25& gsm);
    ~MQTTClient();

    void setBroker(const char* broker, int port);
    void setCredentials(const char* clientId, const char* username, const char* password);

    bool sendCommand(const char* command);
    bool connect();
    bool publish(const char* topic, const char* message);
    bool subscribe(const char* topic);
    bool pollMessages(char* outPayload, size_t outLen);
    bool isConnected();
};

#endif /* LIB_MQTT_MQTTCLIENT_H_ */
