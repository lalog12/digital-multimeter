#ifndef INC_TIM2_H_
#define INC_TIM2_H_

/* Include STM32L4 HAL Library */
#include "stm32l4xx_hal.h"

/* Timer Configuration Constants */
#define ARR_ADJUST 1           // Adjustment value for Auto-Reload Register
#define ONE 1                  // Constant value of 1
#define ARR_RESET 12000        // Base Auto-Reload value for timer period
                             // ARR = (Timer Clock / Desired Frequency) - 1
                             // 12000 gives 2kHz with 24MHz clock

/* NVIC (Nested Vector Interrupt Controller) Constants */
#define NVIC_ISER0 0          // Index for NVIC ISER register
#define IRQ_ENABLE 1          // Value to enable interrupt

/* Function Prototypes */
void TIM2_init(void);         // Initialize Timer 2
void TIM2_IRQHandler(void);   // Timer 2 interrupt handler

#endif /* INC_UART_H_ */       // Note: This should be INC_TIM2_H_
