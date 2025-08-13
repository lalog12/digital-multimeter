#include "uart.h"

// Initialize the UART peripheral
void UART_init(void){

	/*
	 * Start Bits: 1
	 * Stop Bits: 1
	 * Data Bits: 8
	 * No Parity Bit
	 * Baud Rate: 115,200 bps
	 */

	// Enable UART Clock (bit 14)
	RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN; // Enable the clock for USART2 peripheral

	// Enable Interrupts (RXNEIE - RX Not Empty Interrupt Enable)
	USART2->CR1 |= USART_CR1_RXNEIE; // Enable interrupt when data is received

	// Configure USART2 CR1 register
	USART2->CR1 &= ~(USART_CR1_OVER8 	|	// Disable Oversampling by 8 (Bit 15)
					 USART_CR1_TE 		| 	// Disable Transmitter (Bit 3)
					 USART_CR1_RE		| 	// Disable Receiver (Bit 2)
					 USART_CR1_UE);			// Disable USART2 (Bit 0)

	// Configure USART CR2 register for stop bits
	// STOP BIT: 00 - One Stop Bit (2 stop bits would be 0b10, etc.)
	USART2->CR2 &= ~(USART_CR2_STOP); // Configure stop bits to 1 (default)

	// Set Baud Rate in BRR Register (BR is a predefined macro for the baud rate)
	USART2->BRR = BR; // Set the baud rate (e.g., 115200 bps)

	// Enable UART and both Transmitter and Receiver
	USART2->CR1 |= (USART_CR1_UE |  // Enable UART2 (Bit 0)
					USART_CR1_TE |  // Enable Transmitter (Bit 3)
					USART_CR1_RE);	// Enable Receiver (Bit 2)

	// Enable GPIO Port A Clock (bit 0)
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN; // Enable the clock for GPIOA (for pins PA2 and PA3)

	// Configure PA2 and PA3 pins for UART2 TX and RX functionality
	// MODER: 10 - Alternate Function mode
	GPIOA->MODER &= ~(GPIO_MODER_MODER2 | GPIO_MODER_MODE3); // Clear previous settings for PA2 and PA3
	GPIOA->MODER |= (GPIO_MODER_MODE2_1 | GPIO_MODER_MODE3_1); // Set PA2 and PA3 to alternate function mode

	// OTYPER: 0 - Output Push Pull mode (default setting)
	GPIOA->OTYPER &= ~(GPIO_OTYPER_OT2 | GPIO_OTYPER_OT3); // Set PA2 and PA3 to push-pull

	// OSPEEDR: 11 - Very High Speed
	GPIOA->OSPEEDR |= (GPIO_OSPEEDR_OSPEED2 | GPIO_OSPEEDR_OSPEED3); // Set PA2 and PA3 to very high speed

	// Configure Alternate Function for PA2 and PA3 (AF7 is for USART2)
	// Use AFRL (AFR[0]) for pins 2 and 3 since they are lower-numbered
	GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL2 | GPIO_AFRL_AFSEL3); // Clear existing AF settings
	GPIOA->AFR[0] |= (AF7 << GPIO_AFRL_AFSEL2_Pos | // Set PA2 to AF7 (USART2)
					  AF7 << GPIO_AFRL_AFSEL3_Pos);  // Set PA3 to AF7 (USART2)
}

// Function to send an ESC code followed by a string through UART
void UART_ESC_Code(char* string){
	uint8_t i = START_INDEX;

	// Wait until the transmit register is empty before sending data
	while(!(USART2->ISR & USART_ISR_TXE)); 	// Wait for transmit buffer to be empty
	USART2->TDR = ESC;						// Send ESC character to UART

	// Send the remaining string character by character
	while(string[i] != 0){
		while(!(USART2->ISR & USART_ISR_TXE)); 	// Wait for transmit buffer to be empty
		USART2->TDR = string[i];				// Load the character into the transmit register
		i++;  // Move to the next character in the string
	}
}

// Function to send a string through UART
void UART_print(char* string){
	uint8_t i = START_INDEX;

	// Send the string character by character
	while(string[i] != 0){
		while(!(USART2->ISR & USART_ISR_TXE)); 	// Wait for transmit register to be ready
		USART2->TDR = string[i]; 				// Send character to UART
		i++;  // Move to the next character in the string
	}
}


