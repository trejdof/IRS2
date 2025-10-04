#ifndef TEMP_SENSOR_H
#define TEMP_SENSOR_H

#include "stm32l4xx_hal.h"
#include <stdbool.h>

// Factory calibration addresses for STM32L476
#define TEMP30_CAL_ADDR   ((uint16_t*)0x1FFF75A8)
#define TEMP110_CAL_ADDR  ((uint16_t*)0x1FFF75CA)
#define VREFINT_CAL_ADDR  ((uint16_t*)0x1FFF75AA)

bool TempSensor_Init(ADC_HandleTypeDef *hadc);
float TempSensor_MeasureVDDA(ADC_HandleTypeDef *hadc);
bool TempSensor_ReadTemperature(ADC_HandleTypeDef *hadc, float vdda, float *temperature);

#endif
