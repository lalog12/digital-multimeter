// Include necessary header files
#include "main.h"      // Main application header
#include "uart.h"      // UART communication functions
#include "adc.h"       // ADC configuration and functions
#include "math.h"      // Mathematical functions (for sqrt)
#include "tim2.h"      // Timer2 configuration

// Global variables
static uint8_t ISR_Flag = UNSET_FLAG;        // Interrupt flag, indicates when new ADC data is ready
static uint16_t adc_val = ADC_RESET;         // Stores the latest ADC conversion result
uint16_t samples[SAMPLE_SIZE];               // Buffer to store ADC samples for waveform analysis
uint16_t samplesize = COUNT_RESET;           // Current number of samples in buffer

// ANSI escape code to clear terminal screen
char* CLEAR_SCREEN = "\x1B[2J";

/* Main Program Entry Point */
int main(void)
{
    // System initialization
    HAL_Init();                              // Initialize HAL library
    SystemClock_Config();                    // Configure system clock

    // Peripheral initialization
    ADC_init();                             // Setup ADC for sampling
    UART_init();                            // Setup UART for display output
    TIM2_init();                            // Setup Timer2 for periodic sampling

    // Clear terminal display
    UART_ESC_Code(CLEAR);                   // Clear screen
    UART_ESC_Code(CURSORTL);                // Move cursor to top-left

    // Main program loop
    while (1)
    {
        // Check if new ADC data is available
        if(ISR_Flag)
        {
            samples[samplesize] = adc_val;   // Store new sample in buffer
            samplesize += SAMPLE_INCREMENT;

            // Process samples when buffer is full
            if (samplesize >= SAMPLE_SIZE)
            {
                calculate_frequency(samples, samplesize);  // Calculate frequency and voltages
                samplesize = COUNT_RESET;                 // Reset buffer counter
            }
            ISR_Flag = UNSET_FLAG;          // Clear the new data flag
        }
    }
}

/* Waveform Analysis Function */
void calculate_frequency(uint16_t samples[], uint16_t samplesize)
{
    // Initialize variables for waveform measurements
    uint32_t sum = SIGNAL_INIT;             // Sum for average calculation
    uint16_t max = samples[ARRAY_START];    // Track maximum sample value
    uint16_t min = samples[ARRAY_START];    // Track minimum sample value
    uint16_t vpp = VOLT_INIT;              // Peak-to-peak voltage
    uint16_t vrms = VOLT_INIT;             // RMS voltage

    // Find max, min, and sum of all samples
    for (int i = ARRAY_START; i < SAMPLE_SIZE; i++)
    {
        sum += samples[i];                  // Accumulate for average
        if(max < samples[i]) max = samples[i];  // Update maximum
        if (min > samples[i]) min = samples[i];  // Update minimum
    }

    // Calculate DC offset (average)
    int16_t average = sum / SAMPLE_SIZE;
    uint16_t crossings = RESET_CROSSINGS;   // Zero-crossing counter
    uint16_t last_crossing = RESET_CROSSINGS;  // Track last crossing position

    // Count zero crossings for frequency calculation
    for (int i = ARRAY_START; i < SAMPLE_SIZE - ZERO_BASE_ADJ; i++)
    {
        uint16_t cur = samples[i];          // Current sample
        uint16_t next = samples[i + NEXT_SAMPLE];  // Next sample

        // Detect zero crossings with hysteresis
        if ((cur > (average + HYSTERESIS) && next <= average) ||
            (cur < average && next >= (average + HYSTERESIS)))
        {
            // Ensure minimum distance between crossings (debounce)
            if(i - last_crossing >= MIN_CROSSING)
            {
                crossings++;                // Count valid crossing
                last_crossing = i;          // Update last crossing position
            }
        }
    }

    // Calculate voltage measurements
    vpp = max - min;                        // Peak-to-peak voltage
    // RMS calculation: √((AC component)² + (DC component)²)
    vrms = sqrt(((((vpp/2)* 707) / 1000) * (((vpp/2)*707)/1000)) + (average * average));

    // Convert ADC values to voltages
    max = volt_conversion(max);
    average = volt_conversion(average);
    vpp = volt_conversion(vpp);
    vrms = volt_conversion(vrms);

    // Calculate frequency and display results
    terminal_print(crossings / CROSSINGS_PER_CYCLE, average, vpp, vrms);
}



/* ================================ DISPLAY FREQUENCY  ================================= */
/* Display Function for Measurements */
void terminal_print(uint16_t hzvolt, int16_t DCvolt, uint16_t p2pvolt, int16_t rmsvolt) {

   // Frequency calibration adjustments
   if (hzvolt <= FREQ_MIN_CAL)            // For low frequencies
   {
       hzvolt += CALIBRATION_ONE;
   }
   else if (hzvolt < FREQ_MID_CAL)        // For mid-range frequencies
   {
       hzvolt += CALIBRATION_THREE;
   }
   else if (hzvolt >= FREQ_MID_CAL)       // For high frequencies
   {
       uint8_t calibrate = (hzvolt / FREQ_CAL_FACTOR);
       hzvolt = hzvolt + calibrate;

       if ((hzvolt <= FREQ_MAX_CAL) && (hzvolt >= FREQ_MID_CAL))
       {
           hzvolt += CALIBRATION_TWO;

           if(hzvolt < FREQ_FINE_ADJ)     // Fine adjustment for specific range
           {
               hzvolt += CALIBRATION_ONE;
           }
       }
   }

   // DC voltage calibration
   if (DCvolt <= DC_VOLT_ADJ){
       DCvolt += CALIBRATION_ONE;
   }

   // Buffer for converting numbers to strings
   char num_str[NUM_STR_LEN] = {ARR_DEFAULT};  // 5-character buffer (XXXX\0)

   // Clear screen and print header
   UART_print(CLEAR_SCREEN);
   UART_print("*********Alternating Current Frequency*********");
   UART_print("\r\n");

   // Display AC Frequency
   UART_print("AC Frequency: ");
   num_str[0] = (hzvolt / 1000) + '0';          // Convert thousands digit
   num_str[1] = ((hzvolt / 100) % 10) + '0';    // Convert hundreds digit
   num_str[2] = ((hzvolt / 10) % 10) + '0';     // Convert tens digit
   num_str[3] = ((hzvolt) % 10) + '0';          // Convert ones digit
   num_str[4] = '\0';                           // String terminator
   UART_print(num_str);
   UART_print("Hz\r\n");

   // Display DC Voltage
   UART_print("*********Direct Current Voltage*********");
   UART_print("\r\n");
   UART_print("DC Voltage: ");
   num_str[0] = (DCvolt / 100) % 10 + '0';      // First digit
   num_str[1] = ('.');                          // Decimal point
   num_str[2] = ((DCvolt / 10) % 10) + '0';     // First decimal place
   num_str[3] = ((DCvolt) % 10) + '0';          // Second decimal place
   num_str[4] = '\0';
   UART_print(num_str);
   UART_print("V\r\n");

   // Draw DC voltage bar graph
   UART_print("#");
   while (DCvolt > 0)
   {
       UART_print("#");                    // Each # represents 10mV
       DCvolt -= 10;
   }
   UART_print("\r\n");

   // Display voltage scale
   UART_print("|----|----|----|----|----|----|--|");
   UART_print("\r\n");
   UART_print("0   0.5  1.0  1.5  2.0  2.5  3.0 3.3");
   UART_print("\r\n");

   // Display Peak-to-Peak Voltage
   UART_print("*********Peak-to-Peak Voltage*********");
   UART_print("\r\n");
   UART_print("Vpp: ");
   num_str[0] = (p2pvolt / 100) % 10 + '0';     // First digit
   num_str[1] = ('.');                          // Decimal point
   num_str[2] = ((p2pvolt / 10) % 10) + '0';    // First decimal place
   num_str[3] = ((p2pvolt) % 10) + '0';         // Second decimal place
   num_str[4] = '\0';
   UART_print(num_str);
   UART_print("V\r\n");

   // Display RMS Voltage
   UART_print("*********Root-Mean-Square Voltage*********");
   UART_print("\r\n");
   UART_print("Vrms: ");
   num_str[0] = (rmsvolt / 100) % 10 + '0';     // First digit
   num_str[1] = ('.');                          // Decimal point
   num_str[2] = ((rmsvolt / 10) % 10) + '0';    // First decimal place
   num_str[3] = ((rmsvolt) % 10) + '0';         // Second decimal place
   num_str[4] = '\0';
   UART_print(num_str);
   UART_print("V\r\n");

   // Draw RMS voltage bar graph
   UART_print("#");
   while (rmsvolt > 0)
   {
       UART_print("#");                    // Each # represents 10mV
       rmsvolt -= 10;
   }
   UART_print("\r\n");

   // Display voltage scale again
   UART_print("|----|----|----|----|----|----|--|");
   UART_print("\r\n");
   UART_print("0   0.5  1.0  1.5  2.0  2.5  3.0 3.3");

   UART_ESC_Code(CURSORTL);                // Reset cursor position
}

/* Interrupt Service Routines */

// Timer2 Interrupt Handler
void TIM2_IRQHandler(void) {
   if(TIM2->SR & TIM_SR_UIF) {            // Check if update interrupt flag is set
       ADC1->CR |= ADC_CR_ADSTART;         // Start new ADC conversion
       TIM2->SR &= ~(TIM_SR_UIF);         // Clear interrupt flag
   }
}

// ADC Interrupt Handler
void ADC1_2_IRQHandler(void)
{
   if(ADC1->ISR & ADC_ISR_EOC) {          // Check if End of Conversion flag is set
       adc_val = ADC1->DR;                 // Read ADC conversion result
       ISR_Flag = SET_FLAG;                // Set flag for main loop
   }
}
/* ========================= SYSTEM CONFIGS ========================== */

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK) {
    Error_Handler();
  }

  /** Initialize the RCC Oscillators */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = 0;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_9;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
    Error_Handler();
  }

  /** Initialize the CPU, AHB, and APB buses clocks */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                                RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK) {
    Error_Handler();
  }
}

/* Error Handler for fault handling */
void Error_Handler(void) {
  __disable_irq();
  while (1) {
    // Infinite loop to signal error
  }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief Reports the name of the source file and line number of assert error
  */
void assert_failed(uint8_t *file, uint32_t line) {
  // User can add custom implementation to report file and line number
}
#endif /* USE_FULL_ASSERT */
