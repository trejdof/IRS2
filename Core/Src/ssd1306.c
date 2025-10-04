#include "ssd1306.h"

// Global frame buffer
static uint8_t framebuffer[DISPLAY_PAGES][DISPLAY_WIDTH];

// Simple 5x8 font for digits
static const uint8_t font_5x8[][5] = {
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
    {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
    {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
    {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x06, 0x49, 0x49, 0x29, 0x1E}  // 9
};

void OLED_SendCommand(uint8_t cmd) {
    uint8_t data[2] = {0x00, cmd};
    HAL_I2C_Master_Transmit(&hi2c2, DISPLAY_I2C_ADDRESS, data, 2, 1000);
    osDelay(1);
}

void OLED_SendData(uint8_t* data, uint16_t size) {
    uint8_t buffer[size + 1];
    buffer[0] = 0x40; // Data mode
    memcpy(&buffer[1], data, size);
    HAL_I2C_Master_Transmit(&hi2c2, DISPLAY_I2C_ADDRESS, buffer, size + 1, 1000);
}

void OLED_Init(void) {
    osDelay(100);

    OLED_SendCommand(0xAE); // Display OFF
    OLED_SendCommand(0xD5); // Set display clock divide ratio
    OLED_SendCommand(0x80); // Default ratio
    OLED_SendCommand(0xA8); // Set multiplex ratio
    OLED_SendCommand(0x3F); // 64-1 for 64 rows
    OLED_SendCommand(0xD3); // Set display offset
    OLED_SendCommand(0x00); // No offset
    OLED_SendCommand(0x40); // Set start line address
    OLED_SendCommand(0x8D); // Charge pump setting
    OLED_SendCommand(0x14); // Enable charge pump
    OLED_SendCommand(0x20); // Set memory addressing mode
    OLED_SendCommand(0x00); // Horizontal addressing mode
    OLED_SendCommand(0xA1); // Set segment re-map
    OLED_SendCommand(0xC8); // Set COM output scan direction
    OLED_SendCommand(0xDA); // Set COM pins hardware configuration
    OLED_SendCommand(0x12); // Alternative COM pin config
    OLED_SendCommand(0x81); // Set contrast control
    OLED_SendCommand(0x7F); // Medium contrast
    OLED_SendCommand(0xD9); // Set pre-charge period
    OLED_SendCommand(0xF1); // Pre-charge period
    OLED_SendCommand(0xDB); // Set VCOMH deselect level
    OLED_SendCommand(0x40); // VCOMH deselect level
    OLED_SendCommand(0xA4); // Entire display ON
    OLED_SendCommand(0xA6); // Set normal display
    OLED_SendCommand(0xAF); // Display ON

    OLED_Clear();
}

void OLED_Clear(void) {
    memset(framebuffer, 0x00, sizeof(framebuffer));
    OLED_UpdateDisplay();
}

void OLED_UpdateDisplay(void) {
    OLED_SendCommand(0x21); // Set column address
    OLED_SendCommand(0x00); // Start column 0
    OLED_SendCommand(0x7F); // End column 127
    OLED_SendCommand(0x22); // Set page address
    OLED_SendCommand(0x00); // Start page 0
    OLED_SendCommand(0x07); // End page 7

    for(int page = 0; page < DISPLAY_PAGES; page++) {
        OLED_SendData(framebuffer[page], DISPLAY_WIDTH);
    }
}

void OLED_SetPixel(uint8_t x, uint8_t y, uint8_t color) {
    if(x >= DISPLAY_WIDTH || y >= DISPLAY_HEIGHT) return;

    uint8_t page = y / 8;
    uint8_t bit = y % 8;

    if(color) {
        framebuffer[page][x] |= (1 << bit);
    } else {
        framebuffer[page][x] &= ~(1 << bit);
    }
}

void OLED_DrawDigit(uint8_t digit, uint8_t x, uint8_t y) {
    if(digit > 9 || x > DISPLAY_WIDTH - 5 || y > DISPLAY_HEIGHT - 8) return;

    for(int col = 0; col < 5; col++) {
        uint8_t font_col = font_5x8[digit][col];

        for(int row = 0; row < 8; row++) {
            if(font_col & (1 << row)) {
                OLED_SetPixel(x + col, y + row, 1);
            }
        }
    }
}

void OLED_DrawNumber(uint16_t number, uint8_t x, uint8_t y) {
    if(number == 0) {
        OLED_DrawDigit(0, x, y);
        return;
    }

    // Count digits
    uint16_t temp = number;
    uint8_t digits = 0;
    while(temp > 0) {
        temp /= 10;
        digits++;
    }

    // Draw digits from right to left
    for(int i = digits - 1; i >= 0; i--) {
        OLED_DrawDigit(number % 10, x + i * 6, y);
        number /= 10;
    }
}

// ============================================================================
// REVERSE ENGINEERING TEST FUNCTIONS
// ============================================================================

void OLED_TestPattern1_VerticalLines(void) {
    OLED_Clear();

    // Draw vertical lines every 16 pixels
    for(int x = 0; x < DISPLAY_WIDTH; x += 16) {
        for(int y = 0; y < DISPLAY_HEIGHT; y++) {
            OLED_SetPixel(x, y, 1);
        }
    }
    OLED_UpdateDisplay();
}

void OLED_TestPattern2_HorizontalLines(void) {
    // Test each horizontal line one by one
    for(int y = 0; y < DISPLAY_HEIGHT; y++) {
        OLED_Clear();

        // Draw one horizontal line
        for(int x = 0; x < DISPLAY_WIDTH; x++) {
            OLED_SetPixel(x, y, 1);
        }
        OLED_UpdateDisplay();
        osDelay(200); // Wait to observe each line
    }
}

void OLED_TestPattern3_Checkerboard(void) {
    OLED_Clear();

    for(int y = 0; y < DISPLAY_HEIGHT; y++) {
        for(int x = 0; x < DISPLAY_WIDTH; x++) {
            if((x + y) % 2 == 0) {
                OLED_SetPixel(x, y, 1);
            }
        }
    }
    OLED_UpdateDisplay();
}

void OLED_TestPattern4_SinglePixels(void) {
    // Test corner and center pixels
    uint8_t test_pixels[][2] = {
        {0, 0},     // Top-left
        {127, 0},   // Top-right
        {0, 63},    // Bottom-left
        {127, 63},  // Bottom-right
        {64, 32},   // Center
    };

    for(int i = 0; i < 5; i++) {
        OLED_Clear();
        OLED_SetPixel(test_pixels[i][0], test_pixels[i][1], 1);
        OLED_UpdateDisplay();
        osDelay(2000);
    }
}

void OLED_TestPattern5_PageMapping(void) {
    // Light up each page individually to understand the layout
    for(int page = 0; page < DISPLAY_PAGES; page++) {
        OLED_Clear();

        // Fill one page at a time
        for(int x = 0; x < DISPLAY_WIDTH; x++) {
            framebuffer[page][x] = 0xFF;
        }
        OLED_UpdateDisplay();
        osDelay(1000);
    }
}

void OLED_RunAllTests(void) {
    // Run all test patterns in sequence

    // Test 1: Vertical lines
    OLED_TestPattern1_VerticalLines();
    osDelay(3000);

    // Test 2: Horizontal lines (this takes time)
    OLED_TestPattern2_HorizontalLines();
    osDelay(2000);

    // Test 3: Checkerboard
    OLED_TestPattern3_Checkerboard();
    osDelay(3000);

    // Test 4: Single pixels
    OLED_TestPattern4_SinglePixels();

    // Test 5: Page mapping
    OLED_TestPattern5_PageMapping();

    // Test 6: Number display
    OLED_Clear();
    OLED_DrawNumber(1234, 10, 10);
    OLED_DrawNumber(5678, 10, 30);
    OLED_DrawNumber(90, 10, 50);
    OLED_UpdateDisplay();
    osDelay(5000);
}
