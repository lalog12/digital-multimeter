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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

void keypad_init(void);
void column_output_on(void);
uint16_t check_row_input(void);
uint16_t check_column_input(void);
void turn_on_LEDs(uint16_t LEDs);
void column_output_off(void);

int main(void)
{
  HAL_Init();

  SystemClock_Config();
  // Turning on GPIOA, GPIOB, GPIOC clocks
  RCC -> AHB2ENR |= 7;
  // Configures all GPIO pins that are used
  keypad_init();

  // Powers all columns on
  column_output_on();

  uint16_t columns = 0;
  uint16_t rows = 0;
  uint16_t LED = 0;
  while (1)

  {

	  // Checking if signal has been received in any rows
	  rows = check_row_input();

	  if (rows != 0)
	  {
		  column_output_off();

		  columns = check_column_input();

		  LED = rows + columns;

		  turn_on_LEDs(LED);

		  columns = 0;

		  rows = 0;

		  column_output_on();
	  }

  }

}

void turn_on_LEDs(uint16_t LEDs)
{

	GPIOC -> ODR ^= LEDs;
	for(int i=100000; i>0; i--); // delay
	GPIOC -> ODR ^= LEDs;


}

uint16_t check_column_input(void)
{
	uint16_t column;
	uint16_t key_press = 0;

	for (column = 0; column < 3; column++)
	{
		if (column == 0)
		{
			GPIOC->ODR ^= (1 << GPIO_ODR_OD10_Pos);
			key_press = check_row_input();
			GPIOC->ODR ^= (1 << GPIO_ODR_OD10_Pos);
			if (key_press != 0){
				break;
			}
		}

		else if (column == 1){
			GPIOC->ODR ^= (1 << GPIO_ODR_OD11_Pos);
			key_press = check_row_input();
			GPIOC->ODR ^= (1 << GPIO_ODR_OD11_Pos);
			if (key_press != 0){
				break;
			}
		}
		else if (column == 2){
			GPIOC->ODR ^= (1 << GPIO_ODR_OD12_Pos);
			key_press = check_row_input();
			GPIOC->ODR ^= (1 << GPIO_ODR_OD12_Pos);
			if (key_press != 0){
				break;
			}
		}
	}

	return column;


}

// Checks for row voltage
uint16_t check_row_input(void)
{

	uint16_t rows = 0;
	if (((GPIOB -> IDR ) & (1 << GPIO_IDR_ID12_Pos)) == (1 << GPIO_IDR_ID12_Pos))
	{
		rows = 1;
	}
	else if (((GPIOB -> IDR) & (1 << GPIO_IDR_ID13_Pos)) == (1 << GPIO_IDR_ID13_Pos))
	{
	  rows = 4;
	}
	else if (((GPIOB -> IDR) & (1 << GPIO_IDR_ID14_Pos)) == (1 << GPIO_IDR_ID14_Pos)){
	  rows = 7;
	}
	else if(((GPIOB -> IDR) & (1 << GPIO_IDR_ID15_Pos)) == (1 << GPIO_IDR_ID15_Pos))
	{
	  rows = 10;
	}
	return rows;
}

void column_output_off(void)
{
	GPIOC->ODR &= ~((1 << GPIO_ODR_OD10_Pos) | (1 << GPIO_ODR_OD11_Pos) | (1 << GPIO_ODR_OD12_Pos));
}

// Powers all columns on
void column_output_on(void){
	GPIOC->ODR |= (1 << GPIO_ODR_OD10_Pos) | (1 << GPIO_ODR_OD11_Pos) | (1 << GPIO_ODR_OD12_Pos);
}




void keypad_init(void){
	  // Configures PC0, PC1, PC2, PC3	 to output mode for LED display
	  GPIOC->MODER  |=  (1 << GPIO_MODER_MODE3_Pos) | (1 << GPIO_MODER_MODE2_Pos) | (1 << GPIO_MODER_MODE1_Pos) | (1 << GPIO_MODER_MODE0_Pos);
	  GPIOC->MODER  &= ~((2 << GPIO_MODER_MODE3_Pos) | (2 << GPIO_MODER_MODE2_Pos) | (2 << GPIO_MODER_MODE1_Pos) | (2 << GPIO_MODER_MODE0_Pos));
	  // Configures PC1, PC2, PC3, PC4 to output push-pull for LED display
	  GPIOC->OTYPER &= ~((1 << GPIO_OTYPER_OT3_Pos) | (1 << GPIO_OTYPER_OT2_Pos) | (1 << GPIO_OTYPER_OT1_Pos) | (1 << GPIO_OTYPER_OT0_Pos));
	  // Configures PC1, PC2, PC3, PC4 to very high speed
	  GPIOC->OSPEEDR  |= (3 << GPIO_OSPEEDR_OSPEED0_Pos) | (3 << GPIO_OSPEEDR_OSPEED1_Pos) | (3 << GPIO_OSPEEDR_OSPEED2_Pos) | (3 << GPIO_OSPEEDR_OSPEED3_Pos);
	  // Configures PC0, PC1, PC2, PC3 to have a pull down resistor
	  GPIOC->PUPDR  |=  (2 << GPIO_PUPDR_PUPD0_Pos) | (2 << GPIO_PUPDR_PUPD1_Pos) | (2 << GPIO_PUPDR_PUPD2_Pos) | (2 << GPIO_PUPDR_PUPD3_Pos);
	  GPIOC->PUPDR  &= ~((1 << GPIO_PUPDR_PUPD0_Pos) | (1 << GPIO_PUPDR_PUPD1_Pos) | (1 << GPIO_PUPDR_PUPD2_Pos) | (1 << GPIO_PUPDR_PUPD3_Pos));


	  // Will constantly power columns
	  // Configures PC10, PC11, PC12 to output mode
	  GPIOC->MODER  |=  (1 << GPIO_MODER_MODE10_Pos) | (1 << GPIO_MODER_MODE11_Pos) | (1 << GPIO_MODER_MODE12_Pos);
	  GPIOC->MODER  &=  ~((2 << GPIO_MODER_MODE10_Pos) | (2 << GPIO_MODER_MODE11_Pos) | (2 << GPIO_MODER_MODE12_Pos));
	  // Configures PC10, PC11, PC12 to very high speed
	  GPIOC->OSPEEDR  |=  (3 << GPIO_OSPEEDR_OSPEED10_Pos) | (3 << GPIO_OSPEEDR_OSPEED11_Pos) | (3 << GPIO_OSPEEDR_OSPEED12_Pos);
	  // Configures PC10, PC11, PC12 to pull up
	  GPIOC->PUPDR  |=  (1 << GPIO_PUPDR_PUPD10_Pos) | (1 << GPIO_PUPDR_PUPD11_Pos) | (1 << GPIO_PUPDR_PUPD12_Pos);
	  GPIOC->PUPDR  &= ~( (2 << GPIO_PUPDR_PUPD10_Pos) | (2 << GPIO_PUPDR_PUPD11_Pos) | (2 << GPIO_PUPDR_PUPD12_Pos));
	  // Configures PC10, PC11, PC12 to output push-pull
	  GPIOC->OTYPER &= ~( (1 << GPIO_OTYPER_OT10_Pos) | (1 << GPIO_OTYPER_OT11_Pos) | (1 << GPIO_OTYPER_OT12_Pos));


	  // Rows will detect input on button press
	  // Configures PB12, PB13, PB14, PB15 to input mode
	  GPIOB->MODER  &=  ~( (3 << GPIO_MODER_MODE12_Pos) | (3 << GPIO_MODER_MODE13_Pos) | (3 << GPIO_MODER_MODE14_Pos) | (3 << GPIO_MODER_MODE15_Pos) );
	  // Not using the OTYPER, OSPEEDR registers because it is not needed for inputs
	  // Configuring PB12, PB13, PB14, PB15 to have a pull down resistor
	  GPIOB->PUPDR  |=   (2 << GPIO_PUPDR_PUPD12_Pos) | (2 << GPIO_PUPDR_PUPD13_Pos) | (2 << GPIO_PUPDR_PUPD14_Pos) | (2 << GPIO_PUPDR_PUPD15_Pos);
	  GPIOB->PUPDR  &=  ~((1 << GPIO_PUPDR_PUPD12_Pos) | (1 << GPIO_PUPDR_PUPD13_Pos) | (1 << GPIO_PUPDR_PUPD14_Pos) | (1 << GPIO_PUPDR_PUPD15_Pos));
}


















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
