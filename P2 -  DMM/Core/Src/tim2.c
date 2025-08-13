#include "tim2.h"

/* Timer 2 Initialization Function */
void TIM2_init(void) {
   // Enable clock for Timer 2 peripheral in APB1 bus
   RCC->APB1ENR1 |= RCC_APB1ENR1_TIM2EN;

   // Configure timer period for 2kHz sampling frequency
   // ARR = (Timer Clock / Desired Frequency) - 1
   // ARR = 5 gives 2kHz with 24MHz clock
   TIM2->ARR = ARR_RESET - ARR_ADJUST;

   // Configure Timer 2 interrupts
   TIM2->DIER |= (TIM_DIER_UIE);      // Enable Update Event interrupt
   TIM2->DIER &= ~TIM_DIER_CC1IE;     // Disable Capture/Compare interrupt

   // Configure Timer 2 operating mode
   TIM2->SR &= ~(TIM_SR_UIF);         // Clear any pending interrupt flags
   TIM2->CR1 &= ~(TIM_CR1_DIR);       // Set to count up mode

   // Enable Timer 2 interrupt in NVIC (Nested Vector Interrupt Controller)
   NVIC->ISER[NVIC_ISER0] = (IRQ_ENABLE << TIM2_IRQn);

   // Enable global interrupts
   __enable_irq();

   // Start Timer 2
   TIM2->CR1 |= TIM_CR1_CEN;          // Enable counter
}
