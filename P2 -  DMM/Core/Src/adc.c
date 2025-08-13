#include "adc.h"

/* ADC Value to Voltage Conversion Function */
uint32_t volt_conversion(uint32_t volt_data)
{
   // Convert ADC reading to actual voltage using calibrated linear equation
   // Formula: voltage = (slope * ADC_value - intercept) / scale_factor
   return ((ADC_SLOPE * volt_data) - ADC_INTERCEPT) / ADC_SCALE;
}

/* ADC Initialization Function */
void ADC_init(void){
   // Enable clock for ADC and GPIO Port A in AHB2 bus
   RCC->AHB2ENR |= RCC_AHB2ENR_ADCEN | RCC_AHB2ENR_GPIOAEN;

   // Set ADC clock mode to synchronous with HCLK/1
   ADC123_COMMON->CCR = (SYNCHRONOUS_CLK << ADC_CCR_CKMODE_Pos);

   // Power up sequence for ADC
   ADC1->CR &= ~(ADC_CR_DEEPPWD);     // Wake up ADC from deep power down
   ADC1->CR |= (ADC_CR_ADVREGEN);     // Enable ADC voltage regulator

   // Delay loop for voltage regulator startup (minimum 20μs required)
   for(uint32_t i = 0; i < 50000; i++);

   // Configure ADC for single-ended mode on channel 5 (PA0)
   ADC1->DIFSEL &= ~(ADC_DIFSEL_DIFSEL_5);

   // Perform ADC calibration
   ADC1->CR &= ~(ADC_CR_ADEN | ADC_CR_ADCALDIF);  // Disable ADC and set single-ended calibration
   ADC1->CR |= ADC_CR_ADCAL;                      // Start calibration
   while (ADC1->CR & ADC_CR_ADCAL);               // Wait for calibration to complete

   // Enable ADC after calibration
   ADC1->ISR |= (ADC_ISR_ADRDY);     // Clear the ADC ready flag
   ADC1->CR |= (ADC_CR_ADEN);        // Enable the ADC
   while (!(ADC1->ISR & ADC_ISR_ADRDY));  // Wait until ADC is ready

   // Configure ADC conversion sequence
   ADC1->SQR1 = (CHANNEL_5 << ADC_SQR1_SQ1_Pos);  // Set channel 5 as first and only conversion

   // Configure ADC operation mode
   ADC1->CFGR = ADC_CFG_RESET;  // Single conversion, 12-bit, right-aligned

   // Set ADC sampling time for channel 5
   ADC1->SMPR1 &= ~(ADC_SMPR1_SMP5);  // Clear current sampling time
   ADC1->SMPR1 |= (ADC_SMPL_640_5_CC << ADC_SMPR1_SMP5_Pos);  // Set 640.5 ADC clock cycles

   // Configure GPIO Pin PA0 for analog input
   GPIOA->ASCR |= (GPIO_ASCR_ASC0);    // Connect analog switch
   GPIOA->MODER |= (ANALOG_MODE << GPIO_MODER_MODE0_Pos);  // Set to analog mode
   GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD0);  // Disable pull-up/pull-down resistors

   // Configure ADC interrupts
   ADC1->IER |= ADC_IER_EOCIE;     // Enable end of conversion interrupt
   __enable_irq();                  // Enable global interrupts
   NVIC_EnableIRQ(ADC1_2_IRQn);    // Enable ADC interrupt in NVIC

   // Start initial ADC conversion
   ADC1->CR |= ADC_CR_ADSTART;
}
