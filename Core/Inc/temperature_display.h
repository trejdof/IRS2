#ifndef TEMPERATURE_DISPLAY_H
#define TEMPERATURE_DISPLAY_H

#include "main.h"
#include "cmsis_os.h"
#include <string.h>

// Display constants
#define DISPLAY_WIDTH 128
#define DISPLAY_HEIGHT 64
#define DISPLAY_PAGES 8
#define DISPLAY_I2C_ADDRESS 0x78

// Temperature display settings
#define TEMP_DIGIT_WIDTH 24   // Width of each digit in pixels (increased from 16)
#define TEMP_DIGIT_HEIGHT 48  // Height of digits in pixels (increased from 32)
#define TEMP_DOT_WIDTH 12     // Width of decimal point (increased from 8)
#define TEMP_SPACING 4        // Extra spacing between characters
#define TEMP_START_X 8        // Starting X position (centered)
#define TEMP_START_Y 8        // Starting Y position (centered)

extern I2C_HandleTypeDef hi2c2;

// Core functions
void TEMP_Init(void);
void TEMP_Clear(void);
void TEMP_UpdateDisplay(void);

// Temperature display function - this is all you need!
void TEMP_ShowTemperature(float temperature);

// Low-level functions (you probably won't need these)
void TEMP_SendCommand(uint8_t cmd);
void TEMP_SendData(uint8_t* data, uint16_t size);
void TEMP_SetPixel(uint8_t x, uint8_t y, uint8_t color);
void TEMP_DrawDigit(uint8_t digit, uint8_t x, uint8_t y);
void TEMP_DrawDot(uint8_t x, uint8_t y);

#endif
