# STM32 Bare-Metal OLED Display Driver (SSD1331)

![System Pin](assets/system_connected.jpg)


## 📝 Project Overview
This project is a custom bare-metal display driver for the **Pmod OLEDrgb (SSD1331 controller)**, written entirely in C for the **STM32F103RB** microcontroller. 
The goal of this project is to demonstrate low-level hardware control, SPI communication, and memory management without relying on external graphics libraries (like Adafruit or u8g2).

![Block Diagram](assets/block_diagram.png)

## ✨ Features
* **Hardware SPI Communication:** Optimized data transfer using STM32's SPI2 peripheral.
* **Custom Initialization Sequence:** Handles specific power-on/power-off sequences required by the Digilent Pmod board (VCCEN & PMODEN hardware pins).
* **Graphics Primitives:** Functions to draw individual pixels, horizontal/vertical lines, and fill the screen (RGB565 format).
* **Custom Bitmap Font Engine:** A lightweight 5x7 ASCII font engine to render text strings dynamically.
* **Serial Debugging:** Standard `printf` retargeted to USART2 for real-time monitoring via ST-LINK.

## 🛠️ Hardware Used
* **Microcontroller:** STM32 Nucleo-F103RB (ARM Cortex-M3)
* **Display:** Digilent Pmod OLEDrgb (96x64 pixels, 16-bit color, SSD1331)
* **Development Environment:** STM32CubeIDE

## 🔌 Pinout & Wiring

| Pmod OLEDrgb Pin  | Function              | STM32 Pin | SPI / GPIO Role               |
| :---              | :---                  | :---      | :---                          |
| 1 (CS)            | Chip Select           | PB6       | GPIO Output (Active Low)      |
| 2 (MOSI)          | Master Out Slave In   | PB15      | SPI2_MOSI                     |
| 3 (MISO)          | Master In Slave Out   | NC        | Not Connected (TX only)       |
| 4 (SCK)           | Serial Clock          | PB13      | SPI2_SCK                      |
| 5 (GND)           | Ground                | GND       | Ground Reference              |
| 6 (VCC)           | Power (3.3V)          | 3V3       | **Must be 3.3V (NOT 5V)**     |
| 7 (D/C)           | Data/Command          | PA8       | GPIO Output (0=Cmd, 1=Data)   |
| 8 (RES)           | Hardware Reset        | PA9       | GPIO Output                   |
| 9 (VCCEN)         | VCC Enable            | PB4       | GPIO Output                   |
| 10 (PMODEN)       | Pmod Enable           | PB5       | GPIO Output                   |

## 🚀 How to Build and Run
1. Clone this repository: `git clone https://github.com/Adebayo17/stm32_bare_metal_oled_display_driver.git`
2. Open the project in **STM32CubeIDE**.
3. Import Project (`STM32_OLED_Driver/.project`)
3. Build the project (`Project -> Build All`).
4. Connect the Nucleo-F103RB board via USB.
5. Click **Run -> Debug** to flash the microcontroller.
6. Open a Serial Terminal (e.g., PuTTY) on the ST-Link Virtual COM port at `115200` baud rate to see the debug logs.


## Demo 

![Demo of OLED Display - Log](assets/terminal_log.png)

https://github.com/Adebayo17/stm32_bare_metal_oled_display_driver/tree/master/assets/demo.mp4

## 📂 Project Structure
* `Core/Inc/ssd1331.h` & `Core/Src/ssd1331.c`: The core display driver.
* `Core/Inc/font.h`: The 5x7 ASCII bitmap font array.
* `Core/Src/main.c`: Application entry point and hardware initialization.