#include "temperature_display.h"

static uint8_t framebuffer[DISPLAY_PAGES][DISPLAY_WIDTH];

static const uint32_t temp_font[10][48] = {
    // Digit 0 - centered in 24-pixel width
    {
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 0-3
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 4-7
        0x03FC00, 0x0FFF00, 0x1FFFC0, 0x3F00F0,  // Row 8-11
        0x7E0078, 0x7C003C, 0xF8001E, 0xF8001E,  // Row 12-15
        0xF8001E, 0xF8001E, 0xF8001E, 0xF8001E,  // Row 16-19
        0xF8001E, 0xF8001E, 0xF8001E, 0xF8001E,  // Row 20-23
        0xF8001E, 0xF8001E, 0xF8001E, 0xF8001E,  // Row 24-27
        0xF8001E, 0xF8001E, 0xF8001E, 0xF8001E,  // Row 28-31
        0xF8001E, 0xF8001E, 0x7C003C, 0x7E0078,  // Row 32-35
        0x3F00F0, 0x1FFFC0, 0x0FFF00, 0x03FC00,  // Row 36-39
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 40-43
        0x000000, 0x000000, 0x000000, 0x000000   // Row 44-47
    },
    // Digit 1 - centered in 24-pixel width
    {
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 0-3
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 4-7
        0x000E00, 0x001E00, 0x003E00, 0x007E00,  // Row 8-11
        0x00FE00, 0x01EE00, 0x03CE00, 0x078E00,  // Row 12-15
        0x0F0E00, 0x1E0E00, 0x000E00, 0x000E00,  // Row 16-19
        0x000E00, 0x000E00, 0x000E00, 0x000E00,  // Row 20-23
        0x000E00, 0x000E00, 0x000E00, 0x000E00,  // Row 24-27
        0x000E00, 0x000E00, 0x000E00, 0x000E00,  // Row 28-31
        0x000E00, 0x000E00, 0x000E00, 0x000E00,  // Row 32-35
        0x000E00, 0x000E00, 0x000E00, 0x000E00,  // Row 36-39
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 40-43
        0x000000, 0x000000, 0x000000, 0x000000   // Row 44-47
    },
    // Digit 2 - centered in 24-pixel width
    {
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 0-3
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 4-7
        0x03FC00, 0x0FFF00, 0x1FFFC0, 0x3F00F0,  // Row 8-11
        0x7E0078, 0x00003C, 0x00001E, 0x00001E,  // Row 12-15
        0x00001E, 0x00003C, 0x000078, 0x0000F0,  // Row 16-19
        0x0001E0, 0x0003C0, 0x000780, 0x000F00,  // Row 20-23
        0x001E00, 0x003C00, 0x007800, 0x00F000,  // Row 24-27
        0x01E000, 0x03C000, 0x078000, 0x0F0000,  // Row 28-31
        0x1E0000, 0x3C0000, 0x780000, 0xF00000,  // Row 32-35
        0xFFFFFC, 0xFFFFFC, 0xFFFFFC, 0xFFFFFC,  // Row 36-39
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 40-43
        0x000000, 0x000000, 0x000000, 0x000000   // Row 44-47
    },
    // Digit 3 - centered in 24-pixel width
    {
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 0-3
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 4-7
        0x03FC00, 0x0FFF00, 0x1FFFC0, 0x3F00F0,  // Row 8-11
        0x00003C, 0x00001E, 0x00001E, 0x00003C,  // Row 12-15
        0x000078, 0x0000F0, 0x0003E0, 0x000FC0,  // Row 16-19
        0x000FC0, 0x0003E0, 0x0000F0, 0x000078,  // Row 20-23
        0x00003C, 0x00001E, 0x00001E, 0x00001E,  // Row 24-27
        0x00001E, 0x00001E, 0x00001E, 0x00003C,  // Row 28-31
        0x000078, 0x7E0078, 0x3F00F0, 0x1FFFC0,  // Row 32-35
        0x0FFF00, 0x03FC00, 0x000000, 0x000000,  // Row 36-39
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 40-43
        0x000000, 0x000000, 0x000000, 0x000000   // Row 44-47
    },
    // Digit 4 - centered in 24-pixel width
    {
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 0-3
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 4-7
        0x00003C, 0x00007C, 0x0000FC, 0x0001FC,  // Row 8-11
        0x0003BC, 0x00073C, 0x000E3C, 0x001C3C,  // Row 12-15
        0x00383C, 0x00703C, 0x00E03C, 0x01C03C,  // Row 16-19
        0x03803C, 0x07003C, 0x0E003C, 0x1C003C,  // Row 20-23
        0x38003C, 0x70003C, 0xE0003C, 0xFFFFFC,  // Row 24-27
        0xFFFFFC, 0xFFFFFC, 0x00003C, 0x00003C,  // Row 28-31
        0x00003C, 0x00003C, 0x00003C, 0x00003C,  // Row 32-35
        0x00003C, 0x00003C, 0x00003C, 0x000000,  // Row 36-39
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 40-43
        0x000000, 0x000000, 0x000000, 0x000000   // Row 44-47
    },
    // Digit 5 - centered in 24-pixel width
    {
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 0-3
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 4-7
        0xFFFFFC, 0xFFFFFC, 0xFFFFFC, 0xFFFFFC,  // Row 8-11
        0xF00000, 0xF00000, 0xF00000, 0xF00000,  // Row 12-15
        0xF00000, 0xF00000, 0xF3FC00, 0xFFFF00,  // Row 16-19
        0xFFFFC0, 0xF000F0, 0x000078, 0x00003C,  // Row 20-23
        0x00001E, 0x00001E, 0x00001E, 0x00001E,  // Row 24-27
        0x00001E, 0x00001E, 0x00003C, 0x000078,  // Row 28-31
        0x7E0078, 0x3F00F0, 0x1FFFC0, 0x0FFF00,  // Row 32-35
        0x03FC00, 0x000000, 0x000000, 0x000000,  // Row 36-39
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 40-43
        0x000000, 0x000000, 0x000000, 0x000000   // Row 44-47
    },
    // Digit 6 - centered in 24-pixel width
    {
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 0-3
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 4-7
        0x03FC00, 0x0FFF00, 0x1FFFC0, 0x3F00F0,  // Row 8-11
        0x7E0078, 0x7C0000, 0xF80000, 0xF80000,  // Row 12-15
        0xF80000, 0xF80000, 0xF3FC00, 0xFFFF00,  // Row 16-19
        0xFFFFC0, 0xFE00F0, 0xFC0078, 0xF8003C,  // Row 20-23
        0xF8001E, 0xF8001E, 0xF8001E, 0xF8001E,  // Row 24-27
        0xF8001E, 0xFC003C, 0xFE0078, 0x7F00F0,  // Row 28-31
        0x3FFFC0, 0x1FFF00, 0x0FFC00, 0x03F000,  // Row 32-35
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 36-39
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 40-43
        0x000000, 0x000000, 0x000000, 0x000000   // Row 44-47
    },
    // Digit 7 - centered in 24-pixel width
    {
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 0-3
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 4-7
        0xFFFFFC, 0xFFFFFC, 0xFFFFFC, 0xFFFFFC,  // Row 8-11
        0x00001E, 0x00003C, 0x000078, 0x0000F0,  // Row 12-15
        0x0001E0, 0x0003C0, 0x000780, 0x000F00,  // Row 16-19
        0x001E00, 0x003C00, 0x007800, 0x00F000,  // Row 20-23
        0x01E000, 0x03C000, 0x078000, 0x0F0000,  // Row 24-27
        0x1E0000, 0x3C0000, 0x780000, 0x780000,  // Row 28-31
        0x780000, 0x780000, 0x780000, 0x780000,  // Row 32-35
        0x780000, 0x780000, 0x000000, 0x000000,  // Row 36-39
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 40-43
        0x000000, 0x000000, 0x000000, 0x000000   // Row 44-47
    },
    // Digit 8 - centered in 24-pixel width
    {
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 0-3
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 4-7
        0x03FC00, 0x0FFF00, 0x1FFFC0, 0x3F00F0,  // Row 8-11
        0x7E0078, 0xFC003C, 0xF8001E, 0xF8001E,  // Row 12-15
        0xFC003C, 0x7E0078, 0x3F00F0, 0x1FFFC0,  // Row 16-19
        0x1FFFC0, 0x3F00F0, 0x7E0078, 0xFC003C,  // Row 20-23
        0xF8001E, 0xF8001E, 0xF8001E, 0xF8001E,  // Row 24-27
        0xF8001E, 0xFC003C, 0x7E0078, 0x3F00F0,  // Row 28-31
        0x1FFFC0, 0x0FFF00, 0x03FC00, 0x000000,  // Row 32-35
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 36-39
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 40-43
        0x000000, 0x000000, 0x000000, 0x000000   // Row 44-47
    },
    // Digit 9 - centered in 24-pixel width
    {
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 0-3
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 4-7
        0x03FC00, 0x0FFF00, 0x1FFFC0, 0x3F00F0,  // Row 8-11
        0x7E0078, 0xFC003C, 0xF8001E, 0xF8001E,  // Row 12-15
        0xF8001E, 0xF8001E, 0xF8001E, 0xFC003C,  // Row 16-19
        0x7E0078, 0x3F00FE, 0x1FFFFE, 0x0FFFFE,  // Row 20-23
        0x03FCFE, 0x00001E, 0x00001E, 0x00003C,  // Row 24-27
        0x000078, 0x0000F0, 0x7E0078, 0x3F00F0,  // Row 28-31
        0x1FFFC0, 0x0FFF00, 0x03FC00, 0x000000,  // Row 32-35
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 36-39
        0x000000, 0x000000, 0x000000, 0x000000,  // Row 40-43
        0x000000, 0x000000, 0x000000, 0x000000   // Row 44-47
    }
};

void TEMP_SendCommand(uint8_t cmd) {
    uint8_t data[2] = {0x00, cmd};
    HAL_I2C_Master_Transmit(&hi2c2, DISPLAY_I2C_ADDRESS, data, 2, 1000);
    osDelay(1);
}

void TEMP_SendData(uint8_t* data, uint16_t size) {
    uint8_t buffer[size + 1];
    buffer[0] = 0x40;
    memcpy(&buffer[1], data, size);
    HAL_I2C_Master_Transmit(&hi2c2, DISPLAY_I2C_ADDRESS, buffer, size + 1, 1000);
}

void TEMP_Init(void) {
    osDelay(100);

    TEMP_SendCommand(0xAE); // Display OFF
    TEMP_SendCommand(0xD5); TEMP_SendCommand(0x80); // Clock
    TEMP_SendCommand(0xA8); TEMP_SendCommand(0x3F); // Multiplex
    TEMP_SendCommand(0xD3); TEMP_SendCommand(0x00); // Offset
    TEMP_SendCommand(0x40); // Start line
    TEMP_SendCommand(0x8D); TEMP_SendCommand(0x14); // Charge pump
    TEMP_SendCommand(0x20); TEMP_SendCommand(0x00); // Memory mode
    TEMP_SendCommand(0xA1); // Segment remap
    TEMP_SendCommand(0xC8); // COM scan direction
    TEMP_SendCommand(0xDA); TEMP_SendCommand(0x12); // COM pins
    TEMP_SendCommand(0x81); TEMP_SendCommand(0x7F); // Contrast
    TEMP_SendCommand(0xD9); TEMP_SendCommand(0xF1); // Pre-charge
    TEMP_SendCommand(0xDB); TEMP_SendCommand(0x40); // VCOMH
    TEMP_SendCommand(0xA4); // Display from RAM
    TEMP_SendCommand(0xA6); // Normal display
    TEMP_SendCommand(0xAF); // Display ON

    TEMP_Clear();
}

void TEMP_Clear(void) {
    memset(framebuffer, 0x00, sizeof(framebuffer));
    TEMP_UpdateDisplay();
}

void TEMP_UpdateDisplay(void) {
    TEMP_SendCommand(0x21); TEMP_SendCommand(0x00); TEMP_SendCommand(0x7F);
    TEMP_SendCommand(0x22); TEMP_SendCommand(0x00); TEMP_SendCommand(0x07);

    for(int page = 0; page < DISPLAY_PAGES; page++) {
        TEMP_SendData(framebuffer[page], DISPLAY_WIDTH);
    }
}

void TEMP_SetPixel(uint8_t x, uint8_t y, uint8_t color) {
    if(x >= DISPLAY_WIDTH || y >= DISPLAY_HEIGHT) return;

    uint8_t page = y / 8;
    uint8_t bit = y % 8;

    if(color) {
        framebuffer[page][x] |= (1 << bit);
    } else {
        framebuffer[page][x] &= ~(1 << bit);
    }
}

void TEMP_DrawDigit(uint8_t digit, uint8_t x, uint8_t y) {
    if(digit > 9) return;

    for(int row = 0; row < 48; row++) {
        uint32_t font_row = temp_font[digit][row];

        for(int col = 0; col < 24; col++) {
            if(font_row & (0x800000 >> col)) {
                TEMP_SetPixel(x + col, y + row, 1);
            }
        }
    }
}

void TEMP_DrawDot(uint8_t x, uint8_t y) {
    for(int dx = 0; dx < 6; dx++) {
        for(int dy = 0; dy < 6; dy++) {
            TEMP_SetPixel(x + dx, y + 42 + dy, 1);
        }
    }
}

void TEMP_ShowTemperature(float temperature) {
    memset(framebuffer, 0x00, sizeof(framebuffer));

    int temp_int = (int)temperature;
    int temp_decimal = (int)((temperature - temp_int) * 10);

    uint8_t tens = temp_int / 10;
    uint8_t ones = temp_int % 10;
    uint8_t decimal = temp_decimal;

    uint8_t start_x = 16;
    uint8_t start_y = 8;

    TEMP_DrawDigit(tens, start_x, start_y);
    TEMP_DrawDigit(ones, start_x + 24 + TEMP_SPACING, start_y);
    TEMP_DrawDot(start_x + 48 + TEMP_SPACING * 2, start_y);
    TEMP_DrawDigit(decimal, start_x + 60 + TEMP_SPACING * 3, start_y);

    TEMP_UpdateDisplay();
}
