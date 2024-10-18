
#include "main.h"


int main(void)
{

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();
  /* Configure the system clock */
  void SystemClock_Config(void);

  SystemClock_Config();

  // enables port C clock
  RCC -> AHB2ENR |= (RCC_AHB2ENR_GPIOCEN);

  // Configure GPIOC Pin 0 to be in output mode, be high speed, have a pull down resistor, and be output push pull
  GPIOC -> MODER &= ~(3 << GPIO_MODER_MODE0_Pos);
  GPIOC -> MODER |= (1 << GPIO_MODER_MODE0_Pos);

  GPIOC -> OSPEEDR |= (GPIO_OSPEEDR_OSPEED0);

  GPIOC -> OTYPER &= ~(GPIO_OTYPER_OT0);

  GPIOC -> PUPDR &= ~(3 << GPIO_PUPDR_PUPD0_Pos);
  GPIOC -> PUPDR |= (2 << GPIO_PUPDR_PUPD0_Pos);

  // Configure GPIOC Pin 1 to be in output mode, be high speed, have a pull down resistor, and be output push pull
  GPIOC -> MODER &= ~(3 << GPIO_MODER_MODE1_Pos);
  GPIOC -> MODER |= (1 << GPIO_MODER_MODE1_Pos);

  GPIOC -> OSPEEDR |= (GPIO_OSPEEDR_OSPEED1);

  GPIOC -> OTYPER &= ~(GPIO_OTYPER_OT1);

  GPIOC -> PUPDR &= ~(3 << GPIO_PUPDR_PUPD1_Pos);
  GPIOC -> PUPDR |= (2 << GPIO_PUPDR_PUPD1_Pos);



  // Enable MCO, select MSI (4 MHz source)
  RCC->CFGR = ((RCC->CFGR & ~(RCC_CFGR_MCOSEL)) | (RCC_CFGR_MCOSEL_0));

  // Configure MCO output on PA8
  RCC->AHB2ENR   |=  (RCC_AHB2ENR_GPIOAEN);
  GPIOA->MODER   &= ~(GPIO_MODER_MODE8);		// alternate function mode
  GPIOA->MODER   |=  (2 << GPIO_MODER_MODE8_Pos);
  GPIOA->OTYPER  &= ~(GPIO_OTYPER_OT8);		// Push-pull output
  GPIOA->PUPDR   &= ~(GPIO_PUPDR_PUPD8);		// no resistor
  GPIOA->OSPEEDR |=  (GPIO_OSPEEDR_OSPEED8);		// high speed
  GPIOA->AFR[1]  &= ~(GPIO_AFRH_AFSEL8);		// select MCO function



  // toggle to start waveform with 1
  GPIOC->ODR = GPIO_ODR_OD0;




  // resets TIM2
  RCC -> APB1RSTR1 |= RCC_APB1RSTR1_TIM2RST;
  RCC -> APB1RSTR1 &= ~(RCC_APB1RSTR1_TIM2RST);

  // enable clock for timer 2
  RCC -> APB1ENR1 |= RCC_APB1ENR1_TIM2EN;

  // changes made to the ARR value for timer 2 will occur after an overflow
  // TIM2 -> CR1 |= TIM_CR1_ARPE;

  // set up auto reload register for timer 2
  TIM2 -> ARR = 0xffffffff;

  TIM2 -> CCR1 = 400;

  // enables update event on interrupt for timer 2
  TIM2 -> DIER |= TIM_DIER_UIE;

  // clears interrupt flag for timer 2
  TIM2 -> SR &= ~TIM_SR_UIF;

  // prescale register
  TIM2 -> PSC = 0;

  // counter register
  TIM2 -> CNT = 0;

  // enable CCR interrupts
  TIM2 -> DIER |= TIM_DIER_CC1IE;

  // enable interrupts for timer 2
  NVIC -> ISER[0] = (1 << TIM2_IRQn);

  // Enables the counter for timer 2
  TIM2 -> CR1 |= TIM_CR1_CEN;

  // enables interrupts
  __enable_irq();


  while (1)
  {
	  // program does not stop
  }

}

// TIM2 interrupt ISR
void TIM2_IRQHandler(void) {
	// Checks if the update event interrupt flag is set
    // if (TIM2->SR & TIM_SR_UIF) {
        // toggle output
    //    GPIOC->ODR ^= GPIO_ODR_OD0;
        // clear the update event interrupt flag
    //    TIM2->SR &= ~(TIM_SR_UIF);
    //}

    // checks if capture/compare interrupt is set
    if (TIM2->SR & TIM_SR_CC1IF) {
    	// toggle port c pin 1
    	GPIOC -> ODR ^= GPIO_ODR_OD1;
    	// Setting new capture compare value
    	TIM2 -> CCR1 += 125;
    	// toggle port c pin 0
    	GPIOC -> ODR ^= GPIO_ODR_OD0;
    	// clear the CCR1 interrupt flag
        TIM2->SR &= ~TIM_SR_CC1IF;
        // toggle port c pin 1
    	GPIOC -> ODR ^= GPIO_ODR_OD1;
    }
}

void tim2_config(void){

  // resets TIM2
  RCC -> APB1RSTR1 |= RCC_APB1RSTR1_TIM2RST;
  RCC -> APB1RSTR1 &= ~(RCC_APB1RSTR1_TIM2RST);

  // enable clock for timer 2
  RCC -> APB1ENR1 |= RCC_APB1ENR1_TIM2EN;

  // set up auto reload register for timer 2
  TIM2 -> ARR = 199;

  // changes made to the ARR value for timer 2 will occur after an overflow
  TIM2 -> CR1 |= TIM_CR1_ARPE;

  // enables update event on interrupt for timer 2
  TIM2 -> DIER |= TIM_DIER_UIE;

  // clears interrupt flag for timer 2
  TIM2 -> SR &= ~TIM_SR_UIF;

  // prescale register
  TIM2 -> PSC = 0;

  // counter register
  TIM2 -> CNT = 0;

  // enable interrupts for timer 2
  NVIC -> ISER[0] = (1 << TIM2_IRQn);

  // Enables the counter for timer 2
  TIM2 -> CR1 |= TIM_CR1_CEN;

  // enables interrupts
  __enable_irq();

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
