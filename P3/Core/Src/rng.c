#include "RNG.h"
/*******************************************************************************
* Random Number Generator Configuration
*
* Sets up RNG peripheral with PLL as 48MHz clock source:
* - Configures PLL parameters for 48MHz output
* - Sets up clock routing to RNG peripheral
* - Enables and initializes RNG
* - Provides function to retrieve random numbers
*
* PLL Configuration:
* - Input: MSI clock
* - PLLM: Division by 2
* - PLLN: Multiplication by 12
* - PLLQ: Division by 2
* - Output: 48MHz clock for RNG
*******************************************************************************/

#include "RNG.h"

void RNG_init(void) {
   /* Configure PLL for 48MHz output */
   RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLSRC;              // Clear PLL source
   RCC->PLLCFGR |= RCC_PLLCFGR_PLLSRC_MSI;          // Set MSI as PLL source

   // Configure PLL parameters
   RCC->PLLCFGR &= ~(RCC_PLLCFGR_PLLM |             // Clear all PLL
                     RCC_PLLCFGR_PLLN |              // configuration
                     RCC_PLLCFGR_PLLQ);              // bits

   RCC->PLLCFGR |= (PLL_M << RCC_PLLCFGR_PLLM_Pos) |    // Set PLLM = 2
                   (PLL_N << RCC_PLLCFGR_PLLN_Pos) |    // Set PLLN = 12
                   (PLL_Q << RCC_PLLCFGR_PLLQ_Pos);     // Set PLLQ = 2

   RCC->PLLCFGR |= RCC_PLLCFGR_PLLQEN;             // Enable PLL48M1CLK output

   RCC->CR |= RCC_CR_PLLON;                         // Enable PLL
   while(!(RCC->CR & RCC_CR_PLLRDY));               // Wait for PLL lock

   /* Configure 48MHz clock for RNG */
   RCC->CCIPR &= ~RCC_CCIPR_CLK48SEL;              // Clear clock source
   RCC->CCIPR |= (PLL48M1CLK << RCC_CCIPR_CLK48SEL_Pos);  // Set PLL48M1CLK

   /* Initialize RNG peripheral */
   RCC->AHB2ENR |= RCC_AHB2ENR_RNGEN;              // Enable RNG clock
   RNG->CR |= RNG_CR_RNGEN;                         // Enable RNG
   RNG->SR &= ~(RNG_SR_CEIS | RNG_SR_SEIS);        // Clear error flags
}

/*******************************************************************************
* Random Number Retrieval
*
* Gets random number from RNG peripheral:
* - Checks for generation errors
* - Waits for data ready
* - Validates generated number
*
* Returns:
* - uint32_t: Random number or ERROR if generation failed
*******************************************************************************/

uint32_t RNG_retrieve(void) {
   // Check for seed or clock errors
   if((RNG->SR & RNG_SR_SEIS) | (RNG->SR & RNG_SR_CEIS)) {
       return ERROR;
   }

   while(!(RNG->SR & RNG_SR_DRDY));    // Wait for data ready

   uint32_t random_num = RNG->DR;       // Read random number

   return random_num;

}
