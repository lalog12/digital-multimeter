/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l4xx_hal.h"

// Define constants for frequency calculation and waveform sampling
#define COUNT_RESET 0
#define ADC_RESET 0
#define FREQ_CAL_FACTOR 100
#define SAMPLE_SIZE 2000 // number of samples to process
#define HYSTERESIS 2     // threshold value to detect a zero-crossing
#define MIN_CROSSING 1   // minimum sample difference between crossings to avoid noise
#define ADJUSTMENT_FACTOR 340 // adjustment factor for frequency accuracy
#define CALIBRATION_ONE 1
#define CALIBRATION_TWO 2
#define CALIBRATION_THREE 3
#define FREQ_MIN_CAL 12      // Minimum frequency calibration point
#define FREQ_MID_CAL 150     // Middle frequency calibration point
#define FREQ_MAX_CAL 810     // Maximum frequency calibration point
#define FREQ_FINE_ADJ 250     // Fine adjustment point for frequency
#define DC_VOLT_ADJ 200     // DC voltage adjustment point
#define ADC_INIT_VALUE 0    // Initial value for ADC reading
#define SAMPLE_COUNT_INIT 0    // Initial count of samples
#define SAMPLE_INCREMENT 1    // Increment sample count
#define VOLT_INIT 0
#define SIGNAL_INIT 0
#define RESET_CROSSINGS 0
#define ZERO_BASE_ADJ 0
#define NEXT_SAMPLE 1
#define UNSET_FLAG 0
#define SET_FLAG 1
#define ARRAY_START	0
#define NUM_STR_LEN 5
#define CROSSINGS_PER_CYCLE 2
#define HALF_WAVE 2
#define ARR_DEFAULT 0

/* Exported functions prototypes ---------------------------------------------*/
void calculate_frequency(uint16_t samples[], uint16_t samplesize);
void terminal_print(uint16_t hz_volt, int16_t DCvolt, uint16_t p2pvolt, int16_t rmsvolt);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void); // Error handler function prototype
void SystemClock_Config(void);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
