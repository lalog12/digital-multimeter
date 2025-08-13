#ifndef INC_UART_H_
#define INC_UART_H_

/* Include STM32L4 HAL Library */
#include "stm32l4xx_hal.h"

/* Terminal Control Characters and Sequences */
#define ESC 0x1b              // ASCII code for Escape character
#define CLEAR "[2J"           // ANSI escape sequence to clear screen
#define CURSORTL "[H"         // ANSI escape sequence to move cursor to top-left

/* UART Configuration Constants */
#define BR 210                // Baud rate divisor for 115,200 bps
                            // Calculation: 24MHz / 115,200 bps = 210
                            // (with 16x oversampling)

#define AF7 7                // Alternate Function 7 for UART pins
                           // Used to configure GPIO pins for UART function

#define START_INDEX 0        // Starting index for string operations

/* Function Prototypes */
void UART_init(void);              // Initialize UART peripheral
void UART_ESC_Code(char* string);  // Send ESC sequence followed by string
void UART_print(char* string);     // Send string over UART

#endif /* INC_UART_H_ */
