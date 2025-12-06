/*
 * AdcDriver.h
 *
 *  Created on: Jul 14, 2025
 *      Author: KunalSuryawanshi
 */

#ifndef LIB_DRIVERS_ADCDRIVER_H_
#define LIB_DRIVERS_ADCDRIVER_H_

#include "stm32f1xx_hal.h"

extern ADC_HandleTypeDef hadc1;

#define AVARAGE_SAMPLE 8

typedef enum ADC_SENS{
	voltageR = 0,
	voltageY,
	voltageB,
	SEN4,
	SEN5,
	SEN6,
	SEN7,
	SEN8,
	SEN_MAX
}ADC_SENS_TYPE;

class AdcDriver {
public:
	static bool is_data_available[SEN_MAX];
	static uint32_t DMA_RES_BUFFER[SEN_MAX];
	uint32_t AVRG_RES_BUFFER[SEN_MAX];
	uint32_t ADC_RES_BUFFER[SEN_MAX];
	uint32_t lastUpdate = 0;
	int currentSample = 0;
	bool isBusy = false;
	AdcDriver();
	~AdcDriver();

	void init();
	void update();
	void handleData(ADC_HandleTypeDef* hadc);
	uint32_t getData(ADC_SENS_TYPE sen_type);
	uint32_t isDataAvailable(ADC_SENS_TYPE sen_type);
};

#endif /* LIB_DRIVERS_ADCDRIVER_H_ */
