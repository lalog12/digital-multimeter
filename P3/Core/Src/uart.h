#ifndef INC_UART_H_
#define INC_UART_H_

/* Include STM32L4 HAL Library */
#include "stm32l4xx_hal.h"

/* Terminal Control Characters and Sequences */
#define CLEAR            "\x1B[2J"    // Clear entire screen
#define CURSORTL         "\x1B[H"     // Move cursor to top-left
#define NO_DATA          0            // No data received flag
#define BAUD_115200      35           // Baud rate setting for 115200
#define HIGHEST_PRIORITY 0            // Interrupt priority
#define NEW_DATA         1            // New data received flag

/* Text Color Definitions */
extern const char* COLOR_RED;         // Red text
extern const char* COLOR_GREEN;       // Green text
extern const char* COLOR_BLUE;        // Blue text
extern const char* COLOR_WHITE;       // White text

/* Global Variables for UART Reception */
extern volatile uint8_t receivedChar;     // Most recent received byte
extern volatile uint8_t newDataReceived;  // Data reception flag

/* Function Prototypes */
void UART_init(void);                     // Initialize UART
void UART_print(const char* string);      // Send string
void transmitUART(uint8_t data);         // Send single byte

#endif /* INC_UART_H_ */
