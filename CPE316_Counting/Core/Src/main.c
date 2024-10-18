/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2024 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private function prototypes ----------------------------------------------- controls clock cycle*/
void SystemClock_Config(void);


int main(void)
{
 /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
 HAL_Init();
 /* Configure the system clock */
 SystemClock_Config();

 // turn on clock for GPIOC
 RCC->AHB2ENR |= (1 << 2);

 // configure PC3 to output mode
 GPIOC->MODER   |=  (1 << GPIO_MODER_MODE3_Pos);
 GPIOC->MODER   &= ~(2 << GPIO_MODER_MODE3_Pos);
 // configure PC2 to output mode
 GPIOC->MODER   |=  (1 << GPIO_MODER_MODE2_Pos);
 GPIOC->MODER   &= ~(2 << GPIO_MODER_MODE2_Pos);
 // configure PC1 to output mode
 GPIOC->MODER   |=  (1 << GPIO_MODER_MODE1_Pos);
 GPIOC->MODER   &= ~(2 << GPIO_MODER_MODE1_Pos);
 // configure PC0 to output mode
 GPIOC->MODER   |=  (1 << GPIO_MODER_MODE0_Pos);
 GPIOC->MODER   &= ~(2 << GPIO_MODER_MODE0_Pos);
 // configure PC0, PC1, PC2, and PC3 to output push-pull
 GPIOC->OTYPER  &= ~(1 << GPIO_OTYPER_OT0_Pos);
 GPIOC->OTYPER  &= ~(1 << GPIO_OTYPER_OT1_Pos);
 GPIOC->OTYPER  &= ~(1 << GPIO_OTYPER_OT2_Pos);
 GPIOC->OTYPER  &= ~(1 << GPIO_OTYPER_OT3_Pos);
 // configure PC0, PC1, PC2, and PC3 to very high speed
 GPIOC->OSPEEDR |=  (3 << GPIO_OSPEEDR_OSPEED0_Pos | 3 << GPIO_OSPEEDR_OSPEED1_Pos);
 GPIOC->OSPEEDR |=  (3 << GPIO_OSPEEDR_OSPEED2_Pos | 3 << GPIO_OSPEEDR_OSPEED3_Pos);

//  configure PC0, PC1, PC2, and PC3 to no pull-up or pull-down
 GPIOC->PUPDR   &= ~(3 << GPIO_PUPDR_PUPD0_Pos | 3 << GPIO_PUPDR_PUPD1_Pos);
 GPIOC->PUPDR   &= ~(3 << GPIO_PUPDR_PUPD2_Pos | 3 << GPIO_PUPDR_PUPD3_Pos);


 int counter = 0;
 GPIOC->ODR = 0;

 while (1)
 {
 // blink LED
 GPIOC->ODR     ^=  counter; // toggle
 for(int i=400000; i>0; i--); // delay
 GPIOC->ODR      ^=  counter; // toggle
 counter++;

 	 if (counter == 16){
		 counter = 0 ;
	 }

 }
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void)
{
 RCC_OscInitTypeDef RCC_OscInitStruct = {0};
 RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

 /** Configure the main internal regulator output voltage
 */
 if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
 {
   Error_Handler();
 }

 /** Initializes the RCC Oscillators according to the specified parameters
 * in the RCC_OscInitTypeDef structure.
 */
 RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
 RCC_OscInitStruct.MSIState = RCC_MSI_ON;
 RCC_OscInitStruct.MSICalibrationValue = 0;
 RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
 RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
 if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
 {
   Error_Handler();
 }

 /** Initializes the CPU, AHB and APB buses clocks
 */
 RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                             |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
 RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
 RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
 RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
 RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

 if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
 {
   Error_Handler();
 }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
 /* USER CODE BEGIN Error_Handler_Debug */
 /* User can add his own implementation to report the HAL error return state */
 __disable_irq();
 while (1)
 {
 }
 /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line)
{
 /* USER CODE BEGIN 6 */
 /* User can add his own implementation to report the file name and line number,
    ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
 /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
