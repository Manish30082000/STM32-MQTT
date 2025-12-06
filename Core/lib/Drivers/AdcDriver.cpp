/*
 * AdcDriver.cpp
 *
 *  Created on: Jul 14, 2025
 *      Author: KunalSuryawanshi
 */

#include <Drivers/AdcDriver.h>

uint32_t AdcDriver::DMA_RES_BUFFER[SEN_MAX];
bool AdcDriver::is_data_available[SEN_MAX];

AdcDriver::AdcDriver() {
	// TODO Auto-generated constructor stub

}

AdcDriver::~AdcDriver() {
	// TODO Auto-generated destructor stub
}

void AdcDriver::init()
{
//	HAL_ADC_Start_DMA(&hadc1, AD_RES_BUFFER, SEN_MAX);
}

void AdcDriver::update()
{
	lastUpdate = HAL_GetTick();
	if(!isBusy)
		HAL_ADC_Start_DMA(&hadc1, DMA_RES_BUFFER, SEN_MAX);
}

void AdcDriver::handleData(ADC_HandleTypeDef* hadc)
{
	if(hadc->Instance == hadc1.Instance)
	{
		for(int i = 0; i < SEN_MAX; i++)
		{
			AVRG_RES_BUFFER[i] += DMA_RES_BUFFER[i] & 0x0FFF;
		}
		if(currentSample >= AVARAGE_SAMPLE)
		{
			for(int i=0; i< SEN_MAX;i++)
			{
				ADC_RES_BUFFER[i] = AVRG_RES_BUFFER[i]/AVARAGE_SAMPLE;
				AVRG_RES_BUFFER[i] = 0;
				is_data_available[i] = true;
			}
			currentSample = 0;
			isBusy = false;
		}
		else
		{
			HAL_ADC_Start_DMA(&hadc1, DMA_RES_BUFFER, SEN_MAX);
			currentSample++;
		}
	}
}

uint32_t AdcDriver::getData(ADC_SENS_TYPE sen_type)
{
	if(is_data_available[sen_type])
	{
		is_data_available[sen_type] = false;
		return ADC_RES_BUFFER[sen_type];
	}
	return 0;
}

uint32_t AdcDriver::isDataAvailable(ADC_SENS_TYPE sen_type)
{
	return is_data_available[sen_type];
}
