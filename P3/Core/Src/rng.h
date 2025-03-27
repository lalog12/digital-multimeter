/*******************************************************************************
* Random Number Generator Header
*
* Defines constants and functions for RNG peripheral:
* - PLL configuration values
* - Error codes and constants
* - Function prototypes for RNG operation
*******************************************************************************/

#ifndef INC_RNG_H_
#define INC_RNG_H_

/* Includes ------------------------------------------------------------------*/
#include "stm32l4xx_hal.h"

/* Private macro -------------------------------------------------------------*/
#define ERROR        -1        // Error return value
#define RST_VAL      0         // Reset value
#define PLL_M        1         // PLL input divider
#define PLL_N        12        // PLL multiplication factor
#define PLL_Q        2         // PLL output divider
#define PLL48M1CLK   2         // Clock source selector value

/* Private function prototypes -----------------------------------------------*/
void RNG_init(void);           // Initialize RNG peripheral
uint32_t RNG_retrieve(void);   // Get random number

#endif /* INC_RNG_H_ */
