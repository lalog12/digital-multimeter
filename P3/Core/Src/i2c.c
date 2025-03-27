#include "i2c.h"

/*******************************************************************************
* I2C EEPROM Initialization
*
* Configures I2C peripheral and GPIO pins for EEPROM communication:
* - Enables required peripheral clocks
* - Sets up GPIO pins in alternate function mode
* - Configures I2C timing and parameters
*
* Pin Configuration:
* - PB6: I2C1 SCL (Serial Clock)
* - PB7: I2C1 SDA (Serial Data)
*
* GPIO Settings:
* - Alternate Function 4 (I2C1)
* - Open-drain outputs
* - Very high speed mode
* - Pull-up resistors required externally
*******************************************************************************/

void EEPROM_init(void)
{
   /******************* Enable Clocks *******************/
   RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;     // Enable GPIO Port B clock
   RCC->APB1ENR1 |= RCC_APB1ENR1_I2C1EN;    // Enable I2C1 peripheral clock

   /****************** Configure Pins *******************/
   // Set pins to alternate function mode
   GPIOB->MODER &= ~(GPIO_MODER_MODE6 | GPIO_MODER_MODE7);    // Clear mode bits
   GPIOB->MODER |= ((AF << GPIO_MODER_MODE6_Pos) |           // Set PB6 to AF
                    (AF << GPIO_MODER_MODE7_Pos));            // Set PB7 to AF

   // Configure alternate function register
   GPIOB->AFR[0] |= (AF4 << GPIO_AFRL_AFSEL6_Pos) |         // PB6 to I2C1 SCL
                    (AF4 << GPIO_AFRL_AFSEL7_Pos);           // PB7 to I2C1 SDA

   // Configure output characteristics
   GPIOB->OTYPER |= GPIO_OTYPER_OT6 | GPIO_OTYPER_OT7;      // Set open-drain
   GPIOB->OSPEEDR |= GPIO_OSPEEDR_OSPEED6 |                 // Set very high
                     GPIO_OSPEEDR_OSPEED7;                   // speed mode

   /****************** Configure I2C1 *******************/
   I2C1->CR1 &= ~I2C_CR1_PE;        // Disable I2C before configuration
   I2C1->TIMINGR = TIME_FACTOR;      // Set I2C timing parameters
   I2C1->CR1 |= (I2C_CR1_PE);       // Enable I2C peripheral
}

/*******************************************************************************
* EEPROM Write Function
*
* Writes a 16-bit value to specified EEPROM address using I2C:
* - Configures I2C peripheral for write operation
* - Sends memory address (2 bytes)
* - Sends data (2 bytes)
* - Handles all required I2C protocol timing
*
* Parameters:
* - uint16_t address : EEPROM address to write to
* - uint16_t data   : 16-bit data value to write
*
* I2C Configuration:
* - 7-bit addressing
* - Auto-end mode enabled
* - 4 bytes total transfer (2 address + 2 data)
* - Write direction
*******************************************************************************/

void EEPROM_write(uint16_t address, uint16_t data)
{
   /****************** Configure I2C1 *******************/
   // Reset START and configure basic parameters
   I2C1->CR2 &= ~(1 << I2C_CR2_START_Pos);    // Clear START bit

   I2C1->CR2 |= (I2C_CR2_AUTOEND);            // Enable auto-end mode

   I2C1->CR2 &= ~(I2C_CR2_ADD10);             // Select 7-bit address mode

   // Configure device address
   I2C1->CR2 &= ~(I2C_CR2_SADD);              // Clear address field
   I2C1->CR2 |= (DEV_ADDRESS << DONT_CARE_SHIFT);  // Set device address

   I2C1->CR2 &= ~(I2C_CR2_RD_WRN);            // Set write mode

   // Configure number of bytes to write
   I2C1->CR2 &= ~(I2C_CR2_NBYTES);            // Clear byte count
   I2C1->CR2 |= (I2C_WRITE_BYTES << I2C_CR2_NBYTES_Pos);  // Set to 4 bytes

   /****************** Write Data *******************/
   // Start transmission
   I2C1->CR2 |= (I2C_START_BIT << I2C_CR2_START_Pos);  // Generate START

   // Send memory address (high byte)
   while(!(I2C1->ISR & I2C_ISR_TXIS));              // Wait for TX ready
   I2C1->TXDR = address >> I2C_ADDR_HIGH_SHIFT;     // Send address high byte

   // Send memory address (low byte)
   while(!(I2C1->ISR & I2C_ISR_TXIS));              // Wait for TX ready
   I2C1->TXDR = address & I2C_ADDR_LOW_MASK;        // Send address low byte

   // Send data (high byte)
   while(!(I2C1->ISR & I2C_ISR_TXIS));              // Wait for TX ready
   I2C1->TXDR = (data >> BYTE_SHIFT_8) & BYTE_MASK; // Send data high byte

   // Send data (low byte)
   while(!(I2C1->ISR & I2C_ISR_TXIS));              // Wait for TX ready
   I2C1->TXDR = data & BYTE_MASK;                   // Send data low byte
}


/*******************************************************************************
* EEPROM Read Function
*
* Reads a 16-bit value from specified EEPROM address using I2C:
* - Performs 2-step read process
* - First writes address to EEPROM
* - Then reads back two bytes of data
* - Combines bytes into 16-bit return value
*
* Parameters:
* - uint16_t address : EEPROM address to read from
*
* Returns:
* - uint16_t : Combined 16-bit data value read from EEPROM
*
* I2C Sequence:
* 1. Send device address + write bit
* 2. Send memory address (high byte, low byte)
* 3. Repeat start condition
* 4. Send device address + read bit
* 5. Read data bytes (high byte, low byte)
*******************************************************************************/

uint16_t EEPROM_read(uint16_t address)
{
   uint16_t data = NO_DATA;
   uint8_t high_byte, low_byte;

   // Setup I2C for address write
   I2C1->CR2 = NO_DATA;                                     // Clear control register
   I2C1->CR2 |= (DEV_ADDRESS << ADDR_SHIFT);               // Set device address
   I2C1->CR2 |= (NUM_BYTES_READ << I2C_CR2_NBYTES_Pos);    // Set number of bytes
   I2C1->CR2 &= ~I2C_CR2_RD_WRN;                          // Set write mode
   I2C1->CR2 |= I2C_CR2_START;                            // Generate start condition

   // Send EEPROM memory address
   while(!(I2C1->ISR & I2C_ISR_TXIS));                    // Wait for TX buffer empty
   I2C1->TXDR = (address >> BYTE_SHIFT_8) & BYTE_MASK;    // Send address high byte

   while(!(I2C1->ISR & I2C_ISR_TXIS));                    // Wait for TX buffer empty
   I2C1->TXDR = address & BYTE_MASK;                      // Send address low byte

   // Wait for address transmission complete
   while(!(I2C1->ISR & I2C_ISR_TC));

   // Setup I2C for data read
   I2C1->CR2 = NO_DATA;                                    // Clear control register
   I2C1->CR2 |= (DEV_ADDRESS << ADDR_SHIFT);              // Set device address
   I2C1->CR2 |= (NUM_BYTES_READ << I2C_CR2_NBYTES_Pos);   // Set number of bytes
   I2C1->CR2 |= I2C_CR2_RD_WRN;                          // Set read mode
   I2C1->CR2 |= I2C_CR2_START;                           // Generate start condition

   // Read data bytes
   while(!(I2C1->ISR & I2C_ISR_RXNE));                   // Wait for RX buffer full
   high_byte = I2C1->RXDR;                               // Read high byte

   while(!(I2C1->ISR & I2C_ISR_RXNE));                   // Wait for RX buffer full
   low_byte = I2C1->RXDR;                                // Read low byte

   // Combine bytes into 16-bit value
   data = (uint16_t)high_byte << BYTE_SHIFT_8 | low_byte;

   return data;
}
