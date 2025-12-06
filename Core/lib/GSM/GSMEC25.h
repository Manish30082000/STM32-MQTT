/*
 * GSMEC25.h
 *
 *  Created on: Jul 14, 2025
 *      Author: KunalSuryawanshi
 */

#ifndef LIB_GSM_GSMEC25_H_
#define LIB_GSM_GSMEC25_H_


#define SIM_DEBUG 0
#include "stm32f1xx_hal.h"

#include "stdbool.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"

#include "Utils.h"

/*Change used UART here*/
extern UART_HandleTypeDef huart1;
//extern RTC_HandleTypeDef hrtc;

#define Tr(x) (char*)(x)

/*Change used UART here*/

#define FTP_MAX_DOWNLOADLEN		256L
#define MAX_RECVBUF_LEN			256L
#define MAX_SEND_TIME			(MAX_RECVBUF_LEN*10000) / 11520

#define APN			"UNINET"
#define APN_USER	""
#define APN_PASS	""


enum {
	ascii   	= 0,
	binary	 	= 1,
};

enum {
	active	 	= 0,
	passive   	= 1,
};

typedef struct {
    float latitude = 19.993473;
    float longitude = 73.738758;
    char lat_dir;      // 'N' or 'S'
    char lon_dir;      // 'E' or 'W'
    float altitude;
    char utc_time[16]; // "hhmmss.s"
    char date[8];      // "ddmmyy"
} GNSSLocation_t;

class GSMEC25 {

public:

	uint8_t Sim_Rxbyte[1] = {0};
	uint8_t Sim_Rxdata[MAX_RECVBUF_LEN] = {0};
	volatile uint16_t Sim_Count = 0;
	volatile bool isSimResponse = false;
	volatile uint32_t Sim_UartTime = 0;
	UART_HandleTypeDef* _uartInstance;
	GNSSLocation_t _loc;
	char _apn[20];
	char _user[20];
	char _pass[20];
	bool isInitSuccess = false;
	bool isTimeSet = false;
	bool isGnssInit = false;

	STATUS ret;


	GSMEC25(UART_HandleTypeDef* uartInstance,const char* apn=0,const char* user=0,const char* pass=0);
	virtual ~GSMEC25();

	void handleData(UART_HandleTypeDef *huart);
	STATUS begin();
	STATUS initGNSS();
	void deleteBuffer(char* buf, uint32_t len);
	uint32_t strstrFromStart(char* userdata, uint32_t endpos);
	uint32_t strstrFromEnd(char* userdata, uint32_t startpos);
	void subString(char* maindata, char* subdata, uint32_t startpos, uint32_t endpos);
	STATUS Sim_send(const char *command, uint16_t len);
	STATUS Sim_recv(uint32_t timeout);
	STATUS Sim_checkResponseWith(char* userdata, uint8_t maxretry, uint32_t timeout);
	STATUS Sim_checkRespIncludingNULL(char* userdata, uint8_t maxretry, uint32_t timeout);
	STATUS Sim_checkOK(void);
	uint8_t Sim_getSignalQuality(void);
	STATUS Sim_enableVerbosMode(void);
	STATUS Sim_queryCardStatus(void);
	STATUS Sim_configInternet(char* apn, char* user, char* pass);
	STATUS Sim_connectInternet(void);
	STATUS Sim_disconnectInternet(void);
	STATUS Sim_isConnectInternet(void);
	uint16_t Sim_getErrorCode(char* response, char* delim);
	STATUS Sim_registerNetwork(void);
	STATUS Sim_IsRegisterNetwork(void);
	STATUS connect_and_subscribe_wait_mqtt(const char* pubTopic, const char* subTopic, const char* pubMessage, char* outBuffer, uint32_t outBufSize);
	STATUS connect_and_subscribe_wait_mqtt();
};
#endif /* LIB_GSM_GSMEC25_H_ */
