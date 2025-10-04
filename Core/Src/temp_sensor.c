#include "temp_sensor.h"

bool TempSensor_Init(ADC_HandleTypeDef *hadc) {
    // Calibrate the ADC
    if (HAL_ADCEx_Calibration_Start(hadc, ADC_SINGLE_ENDED) != HAL_OK) {
        return false;
    }

    // Dummy conversions to stabilize
    for (int i = 0; i < 5; i++) {
        HAL_ADC_Start(hadc);
        HAL_ADC_PollForConversion(hadc, 100);
        HAL_ADC_GetValue(hadc);
        HAL_ADC_Stop(hadc);
        HAL_Delay(5);
    }

    return true;
}

float TempSensor_MeasureVDDA(ADC_HandleTypeDef *hadc) {
    ADC_ChannelConfTypeDef sConfig = {0};
    uint32_t vrefint_sum = 0;
    uint16_t vrefint_cal = *VREFINT_CAL_ADDR;

    if (vrefint_cal == 0 || vrefint_cal == 0xFFFF) {
        return 3.3f;
    }

    // Configure ADC for VREFINT channel
    sConfig.Channel = ADC_CHANNEL_VREFINT;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_640CYCLES_5;
    sConfig.SingleDiff = ADC_SINGLE_ENDED;
    sConfig.OffsetNumber = ADC_OFFSET_NONE;
    sConfig.Offset = 0;

    if (HAL_ADC_ConfigChannel(hadc, &sConfig) != HAL_OK) {
        return 3.3f;
    }

    // Take 16 readings and average
    for (int i = 0; i < 16; i++) {
        HAL_ADC_Start(hadc);
        HAL_ADC_PollForConversion(hadc, 100);
        vrefint_sum += HAL_ADC_GetValue(hadc);
        HAL_ADC_Stop(hadc);
    }

    uint16_t vrefint_avg = vrefint_sum / 16;

    // Reconfigure back to temperature sensor
    sConfig.Channel = ADC_CHANNEL_TEMPSENSOR;
    HAL_ADC_ConfigChannel(hadc, &sConfig);

    // Calculate VDDA
    float vdda = 3.0f * (float)vrefint_cal / (float)vrefint_avg;

    return vdda;
}

static float ConvertToTemperature(uint16_t adc_value, float vdda) {
    uint16_t cal_30 = *TEMP30_CAL_ADDR;
    uint16_t cal_110 = *TEMP110_CAL_ADDR;

    // Compensate for VDDA (calibration at 3.0V)
    float adc_corrected = (float)adc_value * (vdda / 3.0f);

    float temperature = 30.0f + 80.0f * (adc_corrected - (float)cal_30) /
                        ((float)cal_110 - (float)cal_30);

    return temperature;
}

bool TempSensor_ReadTemperature(ADC_HandleTypeDef *hadc, float vdda, float *temperature) {
    uint32_t adc_sum = 0;

    // Average 16 readings
    for (int i = 0; i < 16; i++) {
        if (HAL_ADC_Start(hadc) != HAL_OK) {
            return false;
        }

        if (HAL_ADC_PollForConversion(hadc, 100) != HAL_OK) {
            HAL_ADC_Stop(hadc);
            return false;
        }

        adc_sum += HAL_ADC_GetValue(hadc);
        HAL_ADC_Stop(hadc);
    }

    uint16_t adc_avg = adc_sum / 16;
    *temperature = ConvertToTemperature(adc_avg, vdda);

    return true;
}
