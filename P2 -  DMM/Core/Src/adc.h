#ifndef INC_ADC_H_
#define INC_ADC_H_

/* Include necessary headers */
#include "main.h"
#include "stm32l4xx_hal.h"

/* ADC Configuration Constants */
#define ADC_SMPL_640_5_CC 7    // Sample time: 640.5 ADC clock cycles
#define SET_FLAG 1             // Flag set value
#define CHANNEL_5 5            // ADC channel 5 selection
#define ADC_CFG_RESET 0        // Reset value for ADC configuration
#define ANALOG_MODE 3          // GPIO analog mode setting
#define SYNCHRONOUS_CLK 1      // Synchronous clock mode selection

/* Voltage Conversion Constants */
#define ADC_SLOPE 809          // Slope (m) for voltage conversion equation: y = mx + b
#define ADC_INTERCEPT 1646     // Y-intercept (b) for voltage conversion equation
#define ADC_SCALE 10000        // Scale factor for fixed-point arithmetic in voltage calculations

/* Function Prototypes */
void ADC_init(void);                      // Initialize ADC peripheral
uint32_t volt_conversion(uint32_t volt_data);  // Convert ADC value to voltage
void ADC1_2_IRQHandler(void);             // ADC interrupt handler

#endif /* INC_ADC_H_ */
