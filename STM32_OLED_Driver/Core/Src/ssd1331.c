/*
 * @file ssd1331.c
 * @brief Implementation of the SSD1331 OLED display driver.
 */

#include "ssd1331.h"
#include "font.h"


void SSD1331_SendCommand(uint8_t command) {
	// 1. Set D/C pin to LOW (Indicates a Command is coming)
	HAL_GPIO_WritePin(OLED_DC_GPIO_Port, OLED_DC_Pin, GPIO_PIN_RESET);

	// 2. Set CS pin to LOW (Select the OLED chip)
	HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, GPIO_PIN_RESET);

	// 3. Transmit the command byte via SPI (Timeout of 10ms is plenty)
	HAL_SPI_Transmit(&hspi2, &command, 1, 10);

	// 4. Set CS pin to HIGH (DeSelect the OLED chip)
	HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, GPIO_PIN_SET);
}


void SSD1331_SendData(uint8_t data) {
	// 1. Set D/C pin to LOW (Indicates a Command is coming)
	HAL_GPIO_WritePin(OLED_DC_GPIO_Port, OLED_DC_Pin, GPIO_PIN_SET);

	// 2. Set CS pin to LOW (Select the OLED chip)
	HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, GPIO_PIN_RESET);

	// 3. Transmit the command byte via SPI (Timeout of 10ms is plenty)
	HAL_SPI_Transmit(&hspi2, &data, 1, 10);

	// 4. Set CS pin to HIGH (DeSelect the OLED chip)
	HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, GPIO_PIN_SET);
}


void SSD1331_Init(void) {
	// 1. Power-on Sequence (Digilent Specific)
	// Bring Data/Command low
	HAL_GPIO_WritePin(OLED_DC_GPIO_Port, OLED_DC_Pin, GPIO_PIN_RESET);
	// Bring Reset high
	HAL_GPIO_WritePin(OLED_RES_GPIO_Port, OLED_RES_Pin, GPIO_PIN_SET);
	// Bring Vcc Enable low
	HAL_GPIO_WritePin(OLED_VCCEN_GPIO_Port, OLED_VCCEN_Pin, GPIO_PIN_RESET);
	// Bring Pmod Enable high and delay 20 ms
	HAL_GPIO_WritePin(OLED_PMODEN_GPIO_Port, OLED_PMODEN_Pin, GPIO_PIN_SET);
	HAL_Delay(20);

	// Bring RES low, wait, bring high to reset
	HAL_GPIO_WritePin(OLED_RES_GPIO_Port, OLED_RES_Pin, GPIO_PIN_RESET);
	HAL_Delay(1); // 1ms is more than the 3us required
	HAL_GPIO_WritePin(OLED_RES_GPIO_Port, OLED_RES_Pin, GPIO_PIN_SET);
	HAL_Delay(1);

	// 2. Unlock Command
	SSD1331_SendCommand(0xFD);
	SSD1331_SendCommand(0x12);

	// 3. Display OFF
	SSD1331_SendCommand(0xAE);

	// 4. Configuration Sequence
	SSD1331_SendCommand(0xA0); // Remap & Color Depth
	SSD1331_SendCommand(0x72);

	SSD1331_SendCommand(0xA1); // Start line
	SSD1331_SendCommand(0x00);

	SSD1331_SendCommand(0xA2); // Display offset
	SSD1331_SendCommand(0x00);

	SSD1331_SendCommand(0xA4); // Normal display

	SSD1331_SendCommand(0xA8); // Multiplex ratio
	SSD1331_SendCommand(0x3F);

	SSD1331_SendCommand(0xAD); // Master configuration
	SSD1331_SendCommand(0x8E);

	SSD1331_SendCommand(0xB0); // Power saving mode
	SSD1331_SendCommand(0x0B);

	SSD1331_SendCommand(0xB1); // Phase length
	SSD1331_SendCommand(0x31);

	SSD1331_SendCommand(0xB3); // Clock divide ratio
	SSD1331_SendCommand(0xF0);

	SSD1331_SendCommand(0x8A); // Pre-charge A
	SSD1331_SendCommand(0x64);
	SSD1331_SendCommand(0x8B); // Pre-charge B
	SSD1331_SendCommand(0x78);
	SSD1331_SendCommand(0x8C); // Pre-charge C
	SSD1331_SendCommand(0x64);

	SSD1331_SendCommand(0xBB); // Pre-charge voltage
	SSD1331_SendCommand(0x3A);

	SSD1331_SendCommand(0xBE); // VCOMH Deselect
	SSD1331_SendCommand(0x3E);

	SSD1331_SendCommand(0x87); // Master current
	SSD1331_SendCommand(0x06);

	SSD1331_SendCommand(0x81); // Contrast A
	SSD1331_SendCommand(0x91);
	SSD1331_SendCommand(0x82); // Contrast B
	SSD1331_SendCommand(0x50);
	SSD1331_SendCommand(0x83); // Contrast C
	SSD1331_SendCommand(0x7D);

	// 5. Disable scrolling
	SSD1331_SendCommand(0x2E);

	// 6. Clear screen (Hardware acceleration)
	SSD1331_SendCommand(0x25); // Clear window command
	SSD1331_SendCommand(0x00); // Column Start
	SSD1331_SendCommand(0x00); // Row Start
	SSD1331_SendCommand(0x5F); // Column End (95)
	SSD1331_SendCommand(0x3F); // Row End (63)

	// 7. Power ON Sequence
	// Bring VCCEN logic high and wait 25 ms
	HAL_GPIO_WritePin(OLED_VCCEN_GPIO_Port, OLED_VCCEN_Pin, GPIO_PIN_SET);
	HAL_Delay(25);

	// Turn display ON
	SSD1331_SendCommand(0xAF);
	HAL_Delay(100); // Wait 100ms before doing anything else
}


void SSD1331_FillScreen(uint16_t color) {
    // 1. Set the drawing window to the full screen (96x64)
    SSD1331_SendCommand(0x15); // Set column address
    SSD1331_SendCommand(0x00); // Start column = 0
    SSD1331_SendCommand(0x5F); // End column = 95

    SSD1331_SendCommand(0x75); // Set row address
    SSD1331_SendCommand(0x00); // Start row = 0
    SSD1331_SendCommand(0x3F); // End row = 63

    // 2. Send the color data for every pixel (96 * 64 = 6144 pixels)
    for (uint32_t i = 0; i < 6144; i++) {
        // We split the 16-bit color into two 8-bit pieces (SPI sends 8 bits at a time)
        SSD1331_SendData((uint8_t)(color >> 8));   // High byte
        SSD1331_SendData((uint8_t)(color & 0xFF)); // Low byte
    }
}


void SSD1331_DrawPixel(uint8_t x, uint8_t y, uint16_t color) {
	// 1. Safety check : Ensure coordinates are within the 96x64 screen bounds
	if (x > 95 || y > 63) {
		return;
	}

	// 2. Set the column address to the specific X coordinate
	SSD1331_SendCommand(0x15);
	SSD1331_SendCommand(x);						// Start column
	SSD1331_SendCommand(x);						// End column (same as start)

	// 3. Set the row address to the specific Y coordinate
	SSD1331_SendCommand(0x75);
	SSD1331_SendCommand(y);						// Start row
	SSD1331_SendCommand(y);						// End row (same as start)

	// 4. Send the 16-bit color data
	SSD1331_SendData((uint8_t)(color >> 8));	// High byte
	SSD1331_SendData((uint8_t)(color & 0xFF));	// Low byte
}


void SSD1331_DrawHLine(uint8_t x, uint8_t y, uint8_t length, uint16_t color) {
	for (uint8_t i = 0; i < length; i++) {
		SSD1331_DrawPixel(x + i, y, color);
	}
}


void SSD1331_DrawVLine(uint8_t x, uint8_t y, uint8_t length, uint16_t color) {
	for (uint8_t i = 0; i < length; i++) {
		SSD1331_DrawPixel(x , y + i, color);
	}
}


void SSD1331_DrawChar(uint8_t x, uint8_t y, char c, uint16_t color, uint16_t bg_color) {
	// 1. Boundary check: ensure character fits on screen (96x64)
	if ((x > 96-5) || (y > 64-8)) {
		return;
	}

	// 2. ASCII check: ensure the character is printable
	if (c < 32 || c > 126) {
		return;
	}

	// 3. Find the starting index of the character in the font array
	// Since our array starts at Space (ASCII 32), we subtract 32.
	uint16_t index = (c - 32) * 5;

	// 4. Loop through the 5 columns of the character
	for (uint8_t col = 0; col < 5; col++) {
		uint8_t line = Font5x7[index + col];					// Get the column byte

		// 5. Loop through the 8 rows (bits) of the column
		for (uint8_t row = 0; row < 8; row++) {
			// Check if the lowest bit is a 1
			if (line & 0x01) {
				SSD1331_DrawPixel(x+ col, y + row, color);		// Draw the pixel
			} else if (bg_color != color) {
				SSD1331_DrawPixel(x + col, y + row, bg_color);	// Draw background
			}
			// Shift the line down by 1 bit to check the next pixel
			line >>= 1;
		}
	}
}


void SSD1331_DrawString(uint8_t x, uint8_t y, const char *str, uint16_t color, uint16_t bg_color) {
    uint8_t current_x = x;
    uint8_t current_y = y;

    // Loop until we hit the null terminator '\0'
    while (*str) {
        // Draw the current character
        SSD1331_DrawChar(current_x, current_y, *str, color, bg_color);

        // Move X coordinate forward by 6 pixels (5 for char width + 1 for spacing)
        current_x += 6;

        // Simple text wrap: if the next character exceeds screen width, move to next line
        if (current_x > (96 - 6)) {
            current_x = x;     // Carriage return
            current_y += 10;   // Line feed (8 for char height + 2 for spacing)
        }

        // Move pointer to the next character in the string
        str++;
    }
}




