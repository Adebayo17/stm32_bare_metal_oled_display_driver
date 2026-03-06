/*
 * @file ssd1331.h
 * @brief Header file for the SSS1331 OLED Display driver.
 */

#ifndef INC_SSD1331_H_
#define INC_SSD1331_H_

#include "stm32f1xx_hal.h"
#include "main.h"


// Some basic RGB565 color definitions
#define COLOR_BLACK   0x0000
#define COLOR_RED     0xF800
#define COLOR_GREEN   0x07E0
#define COLOR_BLUE    0x001F
#define COLOR_WHITE   0xFFFF

// Make the SPI2 handle accessible from the main.c
extern SPI_HandleTypeDef hspi2;

/**
 * @brief Initializes the OLED display.
 */
void SSD1331_Init(void);


/**
 * @brief Sends a command byte to the OLED controller.
 * @param [in] command: The hex code of the command.
 */
void SSD1331_SendCommand(uint8_t command);


/**
 * @brief Sends a command byte to the OLED controller.
 * @param [in] data: The hex value of the pixel data.
 */
void SSD1331_SendData(uint8_t data);


/**
 * @brief Fills the entire screen with a specific color.
 * @param [in] color: 16-bit RGB565 color value.
 */
void SSD1331_FillScreen(uint16_t color);


/**
 * @brief Draws a single pixel on the OLED display.
 * @param [in] x: X coordinate (0 to 95)
 * @param [in] y: Y coordinate (0 to 63)
 * @param [in] color: 16-bit RGB565 color
 */
void SSD1331_DrawPixel(uint8_t x, uint8_t y, uint16_t color);


/**
 * @brief Draws a horizontal line on the OLED display.
 * @param [in] x: X coordinate (0 to 95)
 * @param [in] y: Y coordinate (0 to 63)
 * @param [in] length: Lenght of the line (1 to 96)
 * @param [in] color: 16-bit RGB565 color
 */
void SSD1331_DrawHLine(uint8_t x, uint8_t y, uint8_t length, uint16_t color);


/**
 * @brief Draws a vertival line on the OLED display.
 * @param [in] x: X coordinate (0 to 95)
 * @param [in] y: Y coordinate (0 to 63)
 * @param [in] length: Lenght of the line (1 to 64)
 * @param [in] color: 16-bit RGB565 color
 */
void SSD1331_DrawVLine(uint8_t x, uint8_t y, uint8_t length, uint16_t color);



/**
 * @brief Draws a character on the OLED display.
 * @param [in] x: X coordinate (0 to 95-5)
 * @param [in] y: Y coordinate (0 to 63-8)
 * @param [in] c: Character to draw
 * @param [in] color: Character color (16-bit RGB565 color)
 * @param [in] bg_color: Background Character color
 */
void SSD1331_DrawChar(uint8_t x, uint8_t y, char c, uint16_t color, uint16_t bg_color);


/**
 * @brief Draws a string  on the OLED display.
 * @param [in] x: X coordinate (0 to 95-5)
 * @param [in] y: Y coordinate (0 to 63-8)
 * @param [in] *str: Pointer to the string
 * @param [in] color: String color (16-bit RGB565 color)
 * @param [in] bg_color: Background String color
 */
void SSD1331_DrawString(uint8_t x, uint8_t y, const char *str, uint16_t color, uint16_t bg_color);

#endif /* INC_SSD1331_H_ */
