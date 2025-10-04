#ifndef OLED_SSD1306_H
#define OLED_SSD1306_H

#include "main.h"
#include "cmsis_os.h"
#include <string.h>

// Display constants
#define DISPLAY_WIDTH 128
#define DISPLAY_HEIGHT 64
#define DISPLAY_PAGES 8
#define DISPLAY_I2C_ADDRESS 0x78

// External I2C handle (you'll need to declare this)
extern I2C_HandleTypeDef hi2c2;

// Function prototypes
void OLED_Init(void);
void OLED_Clear(void);
void OLED_SendCommand(uint8_t cmd);
void OLED_SendData(uint8_t* data, uint16_t size);
void OLED_SetPixel(uint8_t x, uint8_t y, uint8_t color);
void OLED_DrawDigit(uint8_t digit, uint8_t x, uint8_t y);
void OLED_DrawNumber(uint16_t number, uint8_t x, uint8_t y);
void OLED_UpdateDisplay(void);

// Reverse engineering test functions
void OLED_TestPattern1_VerticalLines(void);
void OLED_TestPattern2_HorizontalLines(void);
void OLED_TestPattern3_Checkerboard(void);
void OLED_TestPattern4_SinglePixels(void);
void OLED_TestPattern5_PageMapping(void);
void OLED_RunAllTests(void);

#endif // OLED_SSD1306_H
