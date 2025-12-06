/*
 * MQTTClient.cpp
 *
 *  Created on: Jul 18, 2025
 *      Author: KunalSuryawanshi
 */
#include <MQTT/MQTTClient.h>
#include <cstring>  // for strcpy, strcat, strlen

#define CMD_BUFFER_SIZE 128
#define MSG_BUFFER_SIZE 256

MQTTClient::MQTTClient(GSMEC25& gsm)
: _gsm(gsm), _port(1883) {
	strcpy(_broker, "114.143.215.195");
}

MQTTClient::~MQTTClient() {}

void MQTTClient::setBroker(const char* broker, int port) {
	strncpy(_broker, broker, sizeof(_broker) - 1);
	_broker[sizeof(_broker) - 1] = '\0';
	_port = port;
}

void MQTTClient::setCredentials(const char* clientId, const char* username, const char* password) {
	strncpy(_clientId, clientId, sizeof(_clientId) - 1);
	strncpy(_username, username, sizeof(_username) - 1);
	strncpy(_password, password, sizeof(_password) - 1);
}

bool MQTTClient::sendCommand(const char* command) {
	_gsm.Sim_send(command, strlen(command));
	return (_gsm.Sim_checkResponseWith("OK", 2, 1000) == RET_OK);
}

bool MQTTClient::connect() {
	char cmd[CMD_BUFFER_SIZE];

	// Recv mode config
	strcpy(cmd, "AT+QMTCFG=\"recv/mode\",0,0,1\r\n");
	if (!sendCommand(cmd)) return false;

	// Open broker
	snprintf(cmd, sizeof(cmd), "AT+QMTOPEN=0,\"%s\",%d\r\n", _broker, _port);
	if (!sendCommand(cmd)) return false;

	// Connect
	snprintf(cmd, sizeof(cmd), "AT+QMTCONN=0,\"%s\",\"%s\",\"%s\"\r\n", _clientId, _username, _password);
	return sendCommand(cmd);
}

bool MQTTClient::publish(const char* topic, const char* message) {
	char cmd[CMD_BUFFER_SIZE];

	snprintf(cmd, sizeof(cmd), "AT+QMTPUB=0,0,0,0,\"%s\"\r\n", topic);
	_gsm.Sim_send(cmd, strlen(cmd));

	if (_gsm.Sim_checkResponseWith(">", 1, 1000) == RET_OK) {
		char msg[MSG_BUFFER_SIZE];
		snprintf(msg, sizeof(msg), "%s%c", message, 0x1A);  // Append Ctrl+Z
		_gsm.Sim_send(msg, strlen(msg));
		return (_gsm.Sim_checkResponseWith("OK", 1, 1000) == RET_OK);
	}
	return false;
}

bool MQTTClient::subscribe(const char* topic) {
	char cmd[CMD_BUFFER_SIZE];
	snprintf(cmd, sizeof(cmd), "AT+QMTSUB=0,2,\"%s\",1\r\n", topic);

	_gsm.Sim_send(cmd, strlen(cmd));

	if (_gsm.Sim_checkResponseWith("+QMTSUB: 0,2,0", 3, 3000) == RET_OK) {
		printf("Subscribed to topic: %s\n", topic);
		return true;
	} else {
		printf("Subscription failed for topic: %s\n", topic);
		return false;
	}
}

bool MQTTClient::pollMessages(char* outPayload, size_t outLen) {
	if (_gsm.Sim_checkResponseWith("+QMTRECV:", 10, 3000) == RET_OK) {
		char* recv = strstr((char*)_gsm.Sim_Rxdata, "+QMTRECV:");
		if (recv) {
			printf("Received MQTT Message:\r\n%s\r\n", recv);

			// Find 3rd comma — payload start
			int commaCount = 0;
			char* ptr = recv;
			while (*ptr && commaCount < 2) {
				if (*ptr == ',') commaCount++;
				ptr++;
			}

			// Find opening quote
			char* payloadStart = strchr(ptr, '"');
			if (payloadStart) {
				payloadStart++;
				char* payloadEnd = strchr(payloadStart, '"');
				if (payloadEnd && (payloadEnd - payloadStart < (int)outLen)) {
					strncpy(outPayload, payloadStart, payloadEnd - payloadStart);
					outPayload[payloadEnd - payloadStart] = '\0';
					return true;
				}
			}
		}
	}
	return false;
}


bool MQTTClient::isConnected() {
    _gsm.Sim_send("AT+QMTSTAT=0\r\n", 15);
    return (_gsm.Sim_checkResponseWith("+QMTSTAT: 0,0", 1, 500) == RET_OK);
}



