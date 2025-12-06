/*
 * GSMEC25.cpp
 *
 *  Created on: Jul 14, 2025
 *      Author: KunalSuryawanshi
 */

#include <GSM/GSMEC25.h>
#include "main.h"

#include "Utils.h"

GSMEC25::GSMEC25(UART_HandleTypeDef* uartInstance, const char* apn, const char* user, const char* pass)
{
	if (apn) strncpy(_apn, apn, sizeof(_apn) - 1);
	if (user) strncpy(_user, user, sizeof(_user) - 1);
	if (pass) strncpy(_pass, pass, sizeof(_pass) - 1);

	_apn[sizeof(_apn) - 1] = '\0';
	_user[sizeof(_user) - 1] = '\0';
	_pass[sizeof(_pass) - 1] = '\0';

	_uartInstance = uartInstance;

	if (_uartInstance != nullptr) {
		HAL_UART_Receive_DMA(_uartInstance, Sim_Rxbyte, 1);
	}
}

GSMEC25::~GSMEC25() {
	// TODO Auto-generated destructor stub
}

/**
 * @brief  Rx Transfer completed callbacks.
 * @param  huart  Pointer to a UART_HandleTypeDef structure that contains
 *                the configuration information for the specified UART module.
 * @retval None
 */
void GSMEC25::handleData(UART_HandleTypeDef *huart)
{
	if(huart->Instance == huart1.Instance)
	{
		if(Sim_Count == MAX_RECVBUF_LEN)
		{
			Sim_Count = 0;
		}
		Sim_Rxdata[Sim_Count++] = Sim_Rxbyte[0];
		HAL_UART_Receive_DMA(_uartInstance, Sim_Rxbyte, 1);
		Sim_UartTime = HAL_GetTick();
		isSimResponse = true;
	}
}

STATUS GSMEC25::begin()
{
	delay(1000);
	Sim_configInternet(_apn,_user,_pass);
	//	if(Sim_configInternet(_apn,_user,_pass) == RET_OK)
	{
		delay(100);
		if(Sim_registerNetwork() == RET_OK)
		{
			delay(100);
			if( Sim_connectInternet() == RET_OK)
			{
				isInitSuccess = true;
				return RET_OK;
			}
		}
	}
	return RET_FAIL;
}


STATUS GSMEC25::initGNSS() {
	if(isGnssInit) return RET_OK;
	//	Sim_send("AT+QGPSCFG=\"nmeasrc\",0\r", 23);
	//	ret = Sim_checkResponseWith("OK", 2, 3000);
	//	if(ret == RET_OK)
	{
		Sim_send("AT+QGPSEND\r",11);
		delay(500);
		Sim_send("AT+QGPS=1\r",10);
		ret = Sim_checkResponseWith("OK", 2, 1000);
		if(ret == RET_OK)
		{
			isGnssInit = true;
			return RET_OK;
		}
	}
	return RET_FAIL;
}

/**
 * @brief  Delete all data in buffer
 * @param  buf which buffer needs to be deleted
 * @param  len which length of buffer to be deleted.
 * @retval None
 */
void GSMEC25::deleteBuffer(char* buf, uint32_t len)
{
	memset(buf, 0, len);
}

/**
 * @brief  Find the first occurrence of the substring userdata in the string Sim_Rxdata.
 * 		The terminating '\0' characters are compared.
 * @param  userdata which buffer needs to be searched in Sim_Rxdata
 * @param  endpos which is end position of Sim_Rxdata.
 * 		This function will search from beginning to end position of Sim_Rxdata to find userdata sequence
 * @retval The array index to the first occurrence in Sim_Rxdata of the entire sequence of characters specified in userdata,
 * 		or 0 if the sequence is not present in Sim_Rxdata.
 */
uint32_t GSMEC25::strstrFromStart(char* userdata, uint32_t endpos) {
	uint32_t len = strlen(userdata);
	if (len == 0 || endpos == 0) return 0;

	for (uint32_t i = 0; i <= endpos - len; i++) {
		if (strncmp((char*)&Sim_Rxdata[i], userdata, len) == 0) {
			return i;  // Found match, return index
		}
	}
	return 0;  // Not found
}

/**
 * @brief  Find the first occurrence of the substring userdata in the string Sim_Rxdata.
 * 		The terminating '\0' characters are compared.
 * @param  userdata which buffer needs to be searched in Sim_Rxdata
 * @param  startpos which is start position of Sim_Rxdata.
 * 		This function will search from end position to start position of Sim_Rxdata to find userdata sequence
 * @retval The array index to the first occurrence in Sim_Rxdata of the entire sequence of characters specified in userdata,
 * 		or 0 if the sequence is not present in Sim_Rxdata.
 */
uint32_t GSMEC25::strstrFromEnd(char* userdata, uint32_t startpos) {
	uint32_t len = strlen(userdata);
	if (len == 0 || startpos == 0) return 0;  // Edge case handling

	// Ensure startpos is within valid range
	if (startpos < len) return 0;

	for (uint32_t i = startpos - len + 1; i > 0; i--) {
		if (Sim_Rxdata[i] == userdata[0] && strncmp((char*)&Sim_Rxdata[i], userdata, len) == 0) {
			return i;  // Return first occurrence index from the end
		}
	}
	return 0;  // Not found
}

/**
 * @brief  Get a substring of a String
 * @param  maindata where the content is to be cut.
 * @param  subdata where the content after cut is stored.
 * @param  startpos is the index to start the substring at.
 * @param  endpos is the index to end the substring before.
 * @retval None
 */
void GSMEC25::subString(char* maindata, char* subdata, uint32_t startpos, uint32_t endpos)
{
	if(endpos < strlen(maindata))
	{
		for(uint32_t i = startpos; i < endpos; i++)
		{
			subdata[i - startpos] = maindata[i];
		}
	}
}

/**
 * @brief  Send AT commands or data to ModuleSim
 * @note	SIM_UART is defined at file SimLib.h. Change if use another UART.
 * @param  command which is AT commands or data.
 * @param  len which is length of AT commands or data.
 * @retval None
 */
STATUS GSMEC25::Sim_send(const char *command, uint16_t len)
{
	if (!command || len == 0) return RET_FAIL;

	HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
	deleteBuffer((char*)Sim_Rxdata, sizeof(Sim_Rxdata));
	Sim_Count = 0;

#if (SIM_DEBUG == 1)
	printf("%s", command);
#endif

	if (_uartInstance == nullptr) return RET_FAIL;

//	HAL_StatusTypeDef status = HAL_UART_Transmit(_uartInstance, (uint8_t*) command, len, MAX_SEND_TIME);
	HAL_StatusTypeDef status = HAL_UART_Transmit_DMA(_uartInstance, (uint8_t*) command, len);
	return (status == HAL_OK) ? RET_OK : RET_TIMEOUT;
}

/**
 * @brief  Receive response data from ModuleSim
 * @param  timeout which is maximum waiting time for receiving data.
 * @retval RET_TIMEOUT if no response data.
 * 		RET_OK if received a string of data.
 */
STATUS GSMEC25::Sim_recv(uint32_t timeout)
{
	if (_uartInstance == nullptr) return RET_FAIL;

	uint32_t startTime = HAL_GetTick();
	while (!isSimResponse)
	{
		if ((HAL_GetTick() - startTime) > timeout) {
			return RET_TIMEOUT;
		}
	}

	HAL_Delay(5);  // Let buffer complete
	startTime = HAL_GetTick();
	while ((HAL_GetTick() - Sim_UartTime) <= 100) {
		HAL_Delay(1);
	}

	isSimResponse = false;

	if (Sim_Count == 0) {
		return RET_TIMEOUT;
	}

	return RET_OK;
}
/**
 * @brief  Wait and check if the data series returned by ModuleSim include userdata.
 * 		If it is not correct, continue to wait for data from the ModuleSim,
 * 		process up to maxretry times.
 * @param  userdata which is User input data for comparison.
 * @param	maxretry which the maximum number of times the process of waiting and
 * 		checking data is performed.
 * @param	timeout is maximum waiting time of a data
 * @retval RET_FAIL if no userdata data in Sim_Rxdata.
 * 		RET_OK if otherwise.
 */
STATUS GSMEC25::Sim_checkResponseWith(char* userdata, uint8_t maxretry, uint32_t timeout)
{
	STATUS parse = RET_FAIL;
	for (uint8_t i = 0; i < maxretry; i++)
	{
		if (Sim_recv(timeout) == RET_OK)
		{
			if (strstr((char*)Sim_Rxdata, userdata) != NULL)
			{
#if (SIM_DEBUG == 1)
				printf("%s\r\n", (char*)Sim_Rxdata);
#endif
				parse = RET_OK;
			}
		}
	}
#if (SIM_DEBUG == 1)
	if(parse != RET_OK)
	printf("-----Error-----\r\nMax retry = %d\r\n%s---------------\r\n", maxretry, (char*)Sim_Rxdata);
#endif
	return parse;
}
/**
 * @brief  Similar to the Sim_checkResponseWith function.
 * 		However, the data from the ModuleSim contains NULL characters.
 * @param  userdata which is User input data for comparison.
 * @param	maxretry which the maximum number of times the process of waiting and
 * 		checking data is performed.
 * @param	timeout is maximum waiting time of a data
 * @retval RET_FAIL if no userdata data in Sim_Rxdata.
 * 		RET_OK if otherwise.
 */
STATUS GSMEC25::Sim_checkRespIncludingNULL(char* userdata, uint8_t maxretry, uint32_t timeout)
{
	uint8_t i;
	for(i = 0; i < maxretry; i++)
	{
		if(Sim_recv(timeout) == RET_OK)
		{
			if(strstrFromStart(userdata, MAX_RECVBUF_LEN) > 0)
			{
				return RET_OK;
			}
			else
			{
				isSimResponse = false;
			}
		}
	}
	return RET_FAIL;
}

/**
 * @brief  Check ModuleSim response by using the "AT" command.
 * @param  None.
 * @retval RET_FAIL if no response or incorrect data.
 * 		RET_OK if response correct data.
 */
STATUS GSMEC25::Sim_checkOK(void)
{
	Sim_send("AT\r\n",strlen("AT\r\n"));
	ret = Sim_checkResponseWith((char*)"OK", 1, 1000);
	isInitSuccess = false;
	return ret;
}

/**
 * @brief  Get the RSSI value of the SIM.
 * @param  None.
 * @retval RET_FAIL if 0 < RSSI < 32.
 * 		RET_OK if otherwise.
 */
uint8_t GSMEC25::Sim_getSignalQuality(void)
{
	uint8_t rssi = 0;
	Sim_send("AT+CSQ\r",7);
	ret = Sim_checkResponseWith("OK", 2, 3000);
	if(ret == RET_OK)
	{
		char* tok = strtok((char*)Sim_Rxdata,":");
		tok = strtok(NULL,",");
		rssi = atoi(tok);
		deleteBuffer((char*)Sim_Rxdata, 100);
		if(rssi < 32)
		{
			return rssi;
		}
	}
	return 99;
}

/**
 * @brief  Check SIM card pin state
 * @param  None.
 * @retval RET_FAIL if SIM not inserted
 * 		RET_OK if SIM inserted.
 */
STATUS GSMEC25::Sim_enableVerbosMode(void)
{
	Sim_send("ATE1V1\r",7);
	ret = Sim_checkResponseWith("OK", 2, 3000);
	return ret;
}


/**
 * @brief  Check SIM card pin state
 * @param  None.
 * @retval RET_FAIL if SIM not inserted
 * 		RET_OK if SIM inserted.
 */
STATUS GSMEC25::Sim_queryCardStatus(void)
{
	Sim_send("AT+CPIN?\r",9);
	ret = Sim_checkResponseWith("READY", 2, 3000);
	return ret;
}

/**
 * @brief  Configure APN, username, password of the network that the SIM card is using.
 * @param  apn is the access point name.
 * @param	user is the username.
 * @param	pass is the password.
 * @retval RET_FAIL if configuration failed.
 * 		RET_OK if configuration successful.
 */
STATUS GSMEC25::Sim_configInternet(char* apn, char* user, char* pass)
{
	char cmd[50] = {0};
	sprintf(cmd,"%s%s%s%s%s%s%s%s%s%s%s","AT+QICSGP=1,1,","\"",apn,
			"\",","\"",user,"\",","\"",pass,"\",","1\r");
	for(uint8_t i = 0; i < 2; i++)
	{
		Sim_send(cmd,strlen(cmd));
		ret = Sim_checkResponseWith("OK", 2, 1000);
		if(ret  == RET_OK)
		{
			break;
		}
		else
		{
			//			Sim_disconnectInternet();
			HAL_Delay(500);
		}
	}
	return ret;
}

/**
 * @brief  Active PDP.
 * @param  None.
 * @retval RET_FAIL if connection failed.
 * 		RET_OK if connection successful.
 */
STATUS GSMEC25::Sim_connectInternet(void)
{
	uint8_t failtime;
	for(failtime = 0; failtime < 2; failtime++)
	{
		Sim_send("AT+CMEE=1\r",10);
		ret = Sim_checkResponseWith("OK", 2, 1000);
		delay(100);
		if(ret  == RET_OK)
		{
			Sim_send("AT+CGATT=1\r",11);
			ret = Sim_checkResponseWith("OK", 2, 1000);
			delay(100);
			if(ret  == RET_OK)
			{
				Sim_send("AT+CGACT=1,1\r",13);
				ret = Sim_checkResponseWith("OK", 2, 1000);
				delay(100);
				if(ret  == RET_OK)
				{
					for(int i = 0; i < 3; i++)
					{
						Sim_send("AT+CGPADDR=1\r",13);
						ret = Sim_checkResponseWith("0.0.0.0", 7, 1000);
						delay(100);
						if(ret == RET_FAIL)
						{
							ret = RET_OK;
							break;
						}
						delay(200);
					}
				}
			}
		}
		else
		{
#if (SIM_DEBUG == 1)
			printf("Active PDP failed. Deactive the %d time!\r\n",failtime+1);
#endif
			if(Sim_disconnectInternet() == RET_OK)
			{
				Sim_configInternet(APN, APN_USER, APN_PASS);
			}
			else
			{
				if(failtime == 2)
				{
					//Sim_rebootModule();
#if (SIM_DEBUG == 1)
					printf("Deactive failed 2 times. Reboot module!\r\n");
#endif
				}
			}
		}
	}
	return ret;
}

/**
 * @brief  Deactive PDP.
 * @param  None.
 * @retval RET_FAIL if disconnection failed.
 * 		RET_OK if disconnection successful.
 */
STATUS GSMEC25::Sim_disconnectInternet(void)
{
	Sim_send("AT+QIDEACT=1\r",13);
	ret = Sim_checkResponseWith("OK", 2, 5000);
	return ret;
}

STATUS GSMEC25::Sim_isConnectInternet(void)
{
	Sim_send("AT+CGACT?\r",10);
	ret = Sim_checkResponseWith("1,1", 3, 5000);
	return ret;
}

/**
 * @brief  Get HTTP, FTP error code from SIM response.
 * @param  response is buffer stored SIM response.
 * @param	delim is the delimiter.
 * @retval Error code of HTTP or FTP
 * 		0 if no error.
 */
uint16_t GSMEC25::Sim_getErrorCode(char* response, char* delim)
{
	char errorcode[5] = {0};
	char* ptr = NULL;
	ptr = strstr((char*)Sim_Rxdata,response);
	if(ptr != NULL)
	{
		uint16_t startpos = ptr - (char*)Sim_Rxdata + strlen(response);
		uint16_t endpos = 0;
		uint16_t len = strlen((char*)Sim_Rxdata);
		if(delim != NULL)
		{
			for(uint16_t i = startpos; i < len; i++)
			{
				if(Sim_Rxdata[i] == delim[0])
				{
					if(i > startpos)
					{
						endpos = i;
						break;
					}
				}
			}
		}
		else
		{
			endpos = startpos + 4; //4 digits after delim
		}
		subString((char*)Sim_Rxdata, errorcode, startpos, endpos);
		return(atoi(errorcode));
	}
	return 0;
}

STATUS GSMEC25::Sim_registerNetwork(void)
{
	Sim_send("AT+CREG=2\r",10);
	ret = Sim_checkResponseWith("OK", 2, 5000);
	return ret;
}

STATUS GSMEC25::Sim_IsRegisterNetwork(void)
{
	Sim_send("AT+CGREG?\r",10);
	ret = Sim_checkResponseWith("0,1", 3, 5000);
	if(ret == RET_OK)
	{
		Sim_send("AT+CREG?\r",9);
		ret = Sim_checkResponseWith("0,1", 3, 5000);
	}
	return ret;
}
STATUS GSMEC25::connect_and_subscribe_wait_mqtt(const char* pubTopic, const char* subTopic, const char* pubMessage, char* outBuffer, uint32_t outBufSize)
{
	static bool networkReady = false;
	static bool mqttConnected = false;
	static int mqttFailedCount = 0;
	static int networkFailedCount = 0;

	char cmd[256];

	if(mqttFailedCount > 3)
	{
		mqttConnected = false;
	}

	if(networkFailedCount > 3)
	{
		networkReady = false;
	}
	// 1. NETWORK SETUP (done only once)
	if (!networkReady)
	{
		// SIM check
		Sim_send("AT+CPIN?\r", 9);
		if (Sim_checkResponseWith((char*)"READY", 2, 2000) != RET_OK)
			return RET_FAIL;

		// Network registration check
		Sim_send("AT+CREG?\r", strlen("AT+CREG?\r"));
		if (Sim_checkResponseWith((char*)"OK", 2, 2000) != RET_OK)
			return RET_FAIL;

		// PDP context setup
		Sim_send("AT+QICSGP=1,1,\"airtelgprs.com\",\"\",\"\",1\r", strlen("AT+QICSGP=1,1,\"airtelgprs.com\",\"\",\"\",1\r"));
		Sim_checkResponseWith((char*)"OK", 2, 1000);

		// Attach GPRS
		Sim_send("AT+CGATT=1\r", strlen("AT+CGATT=1\r"));
		if (Sim_checkResponseWith((char*)"OK", 2, 1000) != RET_OK) return RET_FAIL;

		// Activate PDP
		Sim_send("AT+CGACT=1,1\r", strlen("AT+CGACT=1,1\r"));
		if (Sim_checkResponseWith((char*)"OK", 2, 3000) != RET_OK) return RET_FAIL;

		networkReady = true;
		mqttFailedCount =0;
		networkFailedCount = 0;
	}

	// 2. MQTT CONNECTION (once only)
	if (!mqttConnected)
	{
		// MQTT recv mode
		Sim_send("AT+QMTCFG=\"recv/mode\",0,0,1\r\n", strlen("AT+QMTCFG=\"recv/mode\",0,0,1\r\n"));
		Sim_checkResponseWith((char*)"OK", 2, 1000);
//		if (Sim_checkResponseWith((char*)"OK", 2, 1000) != RET_OK) return RET_FAIL;

		// MQTT open
		Sim_send("AT+QMTOPEN=0,\"114.143.215.195\",1883\r", strlen("AT+QMTOPEN=0,\"114.143.215.195\",1883\r"));
		if (Sim_checkResponseWith((char*)"OK", 2, 5000) != RET_OK)
		{
			networkFailedCount++;
			return RET_FAIL;
		}

		// MQTT connect
		Sim_send("AT+QMTCONN=0,\"0\",\"pdrl\",\"Pdrl@321\"\r", strlen("AT+QMTCONN=0,\"0\",\"pdrl\",\"Pdrl@321\"\r"));
		if (Sim_checkResponseWith((char*)"OK", 2, 2000) != RET_OK)
		{
			networkFailedCount++;
			Sim_send("AT+QMTDISC=0\r", strlen("AT+QMTDISC=0\r"));
			Sim_checkResponseWith((char*)"OK", 2, 100);
			return RET_FAIL;
		}
		// MQTT subscribe
		sprintf(cmd, "AT+QMTSUB=0,2,\"%s\",1\r", subTopic);
		Sim_send(cmd, strlen(cmd));
		if (Sim_checkResponseWith((char*)"OK", 2, 2000) != RET_OK)
		{
			networkFailedCount++;
			return RET_FAIL;
		}
		mqttConnected = true;
		mqttFailedCount =0;
	}

	// 3. MQTT PUBLISH (every call)
	sprintf(cmd, "AT+QMTPUB=0,0,0,0,\"%s\"\r\n", pubTopic);
	Sim_send(cmd, strlen(cmd));

	if (Sim_checkResponseWith(">", 1, 1000) == RET_OK)
	{
		Sim_send(pubMessage, strlen(pubMessage));
		if (Sim_checkResponseWith("OK", 1, 2000) != RET_OK)
		{
			mqttFailedCount++;
			return RET_FAIL;
		}
	}
	else
	{
		mqttFailedCount++;
	}
	uint32_t t = HAL_GetTick();
	// 4. MQTT LISTEN
	while(HAL_GetTick()-t < 5000)
	{
		if (Sim_checkResponseWith((char*)"+QMTRECV:", 1, 5000) == RET_OK)
		{
			// Copy received data (you may need to parse more intelligently)
		//		strncpy(outBuffer, (char*)Sim_Rxdata, outBufSize);
		}
	}
	return RET_OK;
}
//STATUS GSMEC25::connect_and_subscribe_wait_mqtt(const char* pubTopic, const char* subTopic, const char* pubMessage, char* outBuffer, uint32_t outBufSize)
//{
//	char cmd[256];
//	const uint8_t qos = 1;
//
////	// Step 1: AT
////	Sim_send("AT\r", 3);
////	if (Sim_checkResponseWith((char*)"OK", 2, 1000) != RET_OK) return RET_FAIL;
////
////	// Step 2: SIM check
////	Sim_send("AT+CPIN?\r", 10);
////	if (Sim_checkResponseWith((char*)"+CPIN: READY", 2, 2000) != RET_OK) return RET_FAIL;
////
////	// Step 3: Network Registration
////	Sim_send("AT+CREG?\r", 10);
////	if (Sim_checkResponseWith((char*)"OK", 2, 2000) != RET_OK) return RET_FAIL;
//
//	getNTPTimeAndSetRTC();
//
//	// Step 4: PDP Configuration
//	Sim_send("AT+QICSGP=1,1,\"airtelgprs.com\",\"\",\"\",1\r", strlen("AT+QICSGP=1,1,\"airtelgprs.com\",\"\",\"\",1\r"));
//	Sim_checkResponseWith((char*)"OK", 2, 1000);
//
//	// Step 5: Attach to GPRS
//	Sim_send("AT+CGATT=1\r", strlen("AT+CGATT=1\r"));
//	if (Sim_checkResponseWith((char*)"OK", 2, 1000) != RET_OK) return RET_FAIL;
//
//	// Step 6: Activate PDP context
//	Sim_send("AT+CGACT=1,1\r", strlen("AT+CGACT=1,1\r"));
//	if (Sim_checkResponseWith((char*)"OK", 2, 3000) != RET_OK) return RET_FAIL;
//
////	// Step 7: Query IP (optional)
////	Sim_send("AT+QIACT?\r", 10);
////	if (Sim_checkResponseWith((char*)"OK", 2, 1000) != RET_OK) return RET_FAIL;
//
////	 Step 8: Set MQTT receive mode
//	Sim_send("AT+QMTCFG=\"recv/mode\",0,0,1\r\n", strlen("AT+QMTCFG=\"recv/mode\",0,0,1\r\n"));
//	Sim_checkResponseWith((char*)"OK", 2, 100);
//
//	// Step 9: Open MQTT connection
//	Sim_send("AT+QMTOPEN=0,\"114.143.215.195\",1883\r", strlen("AT+QMTOPEN=0,\"114.143.215.195\",1883\r"));
//	if (Sim_checkResponseWith((char*)"OK", 2, 5000) != RET_OK) return RET_FAIL;
//
//	// Step 10: Connect MQTT client
//	Sim_send("AT+QMTCONN=0,\"0\",\"pdrl\",\"Pdrl@321\"\r", strlen("AT+QMTCONN=0,\"0\",\"pdrl\",\"Pdrl@321\"\r"));
//	Sim_checkResponseWith((char*)"OK", 2, 300);
//
//	Sim_send("AT+QMTPUB=0,0,0,0,\"topic/data/004D00343333510838373934\"\r\n",strlen("AT+QMTPUB=0,0,0,0,\"topic/data/004D00343333510838373934\"\r\n"));
//	STATUS ret = Sim_checkResponseWith(">", 1, 1000);
//	if(ret  == RET_OK)
//	{
//		Sim_send(pubMessage,strlen(pubMessage)+1);
//		STATUS ret = Sim_checkResponseWith("OK", 1, 1000);
//	}
//
//	// Step 12: Subscribe
//	sprintf(cmd, "AT+QMTSUB=0,2,\"%s\",%d\r", subTopic, qos);
//	Sim_send(cmd, strlen(cmd));
//	if (Sim_checkResponseWith((char*)"OK", 2, 3000) != RET_OK) return RET_FAIL;
//
//	deleteBuffer((char*)Sim_Rxdata, sizeof(Sim_Rxdata));
//	Sim_Count = 0;
//
//	// Step 13: Wait for incoming data
//	printf("Waiting for MQTT message on subscribed topic...\r\n");
//	if (Sim_checkResponseWith((char*)"+QMTRECV:", 1, 5000) == RET_OK)
//	{
//		return RET_OK;
//	}
//
//	printf("Timeout or malformed MQTT data.\r\n");
//	return RET_TIMEOUT;
//}

STATUS GSMEC25::connect_and_subscribe_wait_mqtt()
{
	char cmd[256];
	const char* topic = "topic/data/config";
	const char* message = "This is test message";
	const uint8_t qos = 1;

	do{
	// Step 1: AT
	Sim_send("AT\r", 3);
	Sim_checkResponseWith((char*)"OK", 2, 1000);

	// Step 2: SIM check
	Sim_send("AT+CPIN?\r", 10);
	Sim_checkResponseWith((char*)"+CPIN: READY", 2, 2000);
	delay(1000);
	// Step 3: Network Registration
	Sim_send("AT+CREG?\r", 10);
	Sim_checkResponseWith((char*)"OK", 2, 2000);
	delay(1000);
	// Step 4: PDP Configuration
	Sim_send("AT+CGDCONT=1,\"IP\",\"airtelgprs.com\"\r", strlen("AT+CGDCONT=1,\"IP\",\"airtelgprs.com\"\r"));
	Sim_checkResponseWith((char*)"+", 1, 3000);
	delay(1000);
	Sim_send("AT+CMEE=1\r",10);
	Sim_checkResponseWith((char*)"OK", 2, 1000);
	delay(1000);
	// Step 5: Attach to GPRS
	Sim_send("AT+CGATT=1\r", 13);
	Sim_checkResponseWith((char*)"OK", 2, 1000);
	delay(1000);

//	Sim_send("AT+CGACT=1,1\r",13);
//	Sim_checkResponseWith((char*)"OK", 2, 1000) != RET_OK) return RET_FAIL;
//	delay(1000);

	// Step 6: Activate PDP context
	Sim_send("AT+QIACT=1\r", 11);
	Sim_checkResponseWith((char*)"OK", 2, 3000);
	delay(1000);
	// Step 7: Query IP (optional)
	Sim_send("AT+QIACT?\r", 10);
	Sim_checkResponseWith((char*)"+QIACT:", 2, 1000);
	delay(1000);
	// Step 8: Set MQTT receive mode
	Sim_send("AT+QMTCFG=\"recv/mode\",0,0,1\r", 29);
	Sim_checkResponseWith((char*)"OK", 2, 1000);
	delay(1000);
	// Step 9: Open MQTT connection
	Sim_send("AT+QMTOPEN=0,\"114.143.215.195\",1883\r", 38);
	Sim_checkResponseWith((char*)"+QMTOPEN: 0,0", 5, 5000);
	delay(1000);
	// Step 10: Connect MQTT client
	Sim_send("AT+QMTCONN=0,\"myClientID\",\"pdrl\",\"Pdrl@321\"\r", 44);
	Sim_checkResponseWith((char*)"+QMTCONN: 0,0,0", 5, 3000);
	delay(1000);
	// Step 11: Publish message
	sprintf(cmd, "AT+QMTPUBEX=0,1,%d,0,\"%s\",%d\r", qos, topic, strlen(message));
	Sim_send(cmd, strlen(cmd));
	Sim_checkResponseWith((char*)">", 2, 2000);

	sprintf(cmd, "%s%c", message, 0x1A);
	Sim_send(cmd, strlen(cmd));
	Sim_checkResponseWith((char*)"+QMTPUBEX:", 2, 2000);

	// Step 12: Subscribe
	sprintf(cmd, "AT+QMTSUB=0,2,\"%s\",%d\r", topic, qos);
	Sim_send(cmd, strlen(cmd));
	Sim_checkResponseWith((char*)"+QMTSUB: 0,2,0", 3, 3000);

	// Step 13: Wait for data on subscribed topic
	printf("Waiting for +QMTRECV: message...\r\n");
	if (Sim_checkResponseWith((char*)"+QMTRECV:", 10, 15000) == RET_OK)
	{
		char* recv = strstr((char*)Sim_Rxdata, "+QMTRECV:");
		if (recv)
		{
			printf("Received MQTT Message:\r\n%s\r\n", recv);
			return RET_OK;
		}
	}

	printf("Timeout or no data received on topic.\r\n");
	delay(1000);
	}while(1);
	return RET_TIMEOUT;
}

