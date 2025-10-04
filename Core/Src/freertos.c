/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ssd1306.h"
#include "temperature_display.h"
#include "temp_sensor.h"
#include "adc.h"
#include "queue.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct {
    float temperature;
    bool valid;
} TempData_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
static float g_vdda_voltage = 3.3f;
static QueueHandle_t tempQueue = NULL;
static osThreadId_t vddaTaskHandle;
static osThreadId_t tempReadTaskHandle;
static osThreadId_t displayTaskHandle;

static const osThreadAttr_t vddaTask_attributes = {
  .name = "vddaTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};

static const osThreadAttr_t tempReadTask_attributes = {
  .name = "tempReadTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

static const osThreadAttr_t displayTask_attributes = {
  .name = "displayTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

static const osThreadAttr_t ledBlinkTask_attributes = {
  .name = "ledBlinkTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
void StartVddaTask(void *argument);
void StartTempReadTask(void *argument);
void StartDisplayTask(void *argument);
void StartLedBlinkTask(void *argument);
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  tempQueue = xQueueCreate(1, sizeof(TempData_t));
  if (tempQueue == NULL) {
      Error_Handler();
  }
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  vddaTaskHandle = osThreadNew(StartVddaTask, NULL, &vddaTask_attributes);
  tempReadTaskHandle = osThreadNew(StartTempReadTask, NULL, &tempReadTask_attributes);
  displayTaskHandle = osThreadNew(StartDisplayTask, NULL, &displayTask_attributes);
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

void StartVddaTask(void *argument)
{
  bool sensor_ok = false;

  TEMP_Init();
  osDelay(100);

  sensor_ok = TempSensor_Init(&hadc1);

  if (sensor_ok) {
      g_vdda_voltage = TempSensor_MeasureVDDA(&hadc1);
      TEMP_ShowTemperature(g_vdda_voltage * 10.0f);
      osDelay(3000);
      TEMP_Clear();
  } else {
      TEMP_ShowTemperature(88.8f);
      osDelay(3000);
  }

  vTaskDelete(NULL);
}

void StartTempReadTask(void *argument)
{
  TempData_t tempData;

  osDelay(3500);

  tempData.valid = TempSensor_ReadTemperature(&hadc1, g_vdda_voltage, &tempData.temperature);
  if (!tempData.valid) {
      tempData.temperature = 99.9f;
  }
  xQueueOverwrite(tempQueue, &tempData);

  for(;;)
  {
      osDelay(1000);

      tempData.valid = TempSensor_ReadTemperature(&hadc1, g_vdda_voltage, &tempData.temperature);

      if (!tempData.valid) {
          tempData.temperature = 99.9f;
      }

      xQueueOverwrite(tempQueue, &tempData);

      osThreadNew(StartLedBlinkTask, NULL, &ledBlinkTask_attributes);
  }
}

void StartDisplayTask(void *argument)
{
  TempData_t tempData;

  osDelay(3500);

  for(;;)
  {
      if (xQueueReceive(tempQueue, &tempData, pdMS_TO_TICKS(100)) == pdTRUE) {
          TEMP_ShowTemperature(tempData.temperature);
      }

      osDelay(50);
  }
}

void StartLedBlinkTask(void *argument)
{
  HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
  vTaskDelete(NULL);
}

/* USER CODE END Application */
