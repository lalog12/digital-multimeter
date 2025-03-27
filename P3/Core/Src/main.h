/*******************************************************************************
* Main Program Header
*
* Contains core definitions and structures for Yahtzee game:
* - System includes and configurations
* - Game constants and parameters
* - Data structures for game state
* - Function prototypes
*******************************************************************************/

#ifndef INC_MAIN_H_
#define INC_MAIN_H_

/* Include STM32L4 HAL Library */
#include "stm32l4xx_hal.h"
#include <stdbool.h>

/* Game Core Parameters */
#define NUM_DICE            5    // Number of dice in game
#define NUM_CATEGORIES      13   // Number of scoring categories
#define MAX_ROLLS_PER_TURN  3    // Maximum rolls allowed per turn

/* Delay Times */
#define DELAY_200_MS        200  // Short animation delay
#define DELAY_500_MS        500  // Medium animation delay
#define DELAY_1000_MS       1000 // Long animation delay
#define DELAY_2000_MS       2000 // Extra long delay
#define EEPROM_WRITE_DELAY_MS 5  // EEPROM operation delay

/* Dice Parameters */
#define DICE_SIDES          6    // Number of sides on each die
#define DICE_MIN            1    // Minimum die value
#define DICE_FACE_MAX       6    // Maximum die value

/* Animation Parameters */
#define ANIMATION_CYCLES    4    // Number of animation repeats
#define FRAMES_PER_CYCLE    3    // Frames per animation cycle

/* Scoring Constants */
#define THREE_OF_A_KIND     3    // Required for three of a kind
#define FOUR_OF_A_KIND      4    // Required for four of a kind
#define FULL_HOUSE_SCORE    25   // Points for full house
#define SMALL_STRAIGHT_SCORE 30  // Points for small straight
#define LARGE_STRAIGHT_SCORE 40  // Points for large straight
#define YAHTZEE_SCORE       50   // Points for Yahtzee

/* Number Conversion */
#define HUNDREDS_DIVISOR    100  // For extracting hundreds digit
#define TENS_DIVISOR        10   // For extracting tens digit

/* Buffer Sizes */
#define NUM_STR_BUFFER_SIZE1 4   // Buffer for number conversion
#define NUM_STR_BUFFER_SIZE2 3   // Buffer for number conversion
#define COUNTS_BUFFER_SIZE   6   // Buffer for counting dice
#define ECHO_BUFFER_SIZE     2   // Buffer for echo display

/* Category Input Processing */
#define FIRST_DIGIT         1    // First digit indicator
#define BASE_CHOICE         10   // Base for two-digit categories
#define MAX_SECOND_DIGIT    3    // Maximum second digit value
#define MIN_SECOND_DIGIT    0    // Minimum second digit value
#define CATEGORY_MIN        0    // Minimum category index

/* Array Indices and Offsets */
#define DICE_INDEX_0        0    // First die index
#define DICE_INDEX_1        1    // Second die index
#define DICE_INDEX_2        2    // Third die index
#define DICE_INDEX_3        3    // Fourth die index
#define DICE_INDEX_4        4    // Fifth die index
#define OFFSET_ONE          1    // Single position offset
#define OFFSET_TWO          2    // Two position offset
#define OFFSET_THREE        3    // Three position offset
#define SEQUENCE_START      2    // Starting position for sequence
#define CONSECUTIVE         1    // Gap for consecutive numbers

/* Utility Constants */
#define NO_DATA             0    // Default/empty value
#define THREE_DICE          3    // Three dice count
#define TWO_DICE           2    // Two dice count
#define YAHTZEE_DICE       5    // Dice needed for Yahtzee

/* Game State Structure */
typedef struct {
   uint8_t dice[NUM_DICE];           // Current dice values
   bool hold[NUM_DICE];              // Hold flags for each die
   uint16_t scores[NUM_CATEGORIES];  // Scores for each category
   bool used[NUM_CATEGORIES];        // Category usage flags
   uint8_t rolls_left;               // Remaining rolls this turn
   uint8_t turns_left;               // Remaining turns in game
} GameState;

/* Global Variables */
extern volatile uint16_t high_score;  // Stored high score

/* Function Prototypes */
void Error_Handler(void);
void print_start_animation(void);
uint8_t dice_roll(void);
void roll_yahtzee_dice(GameState* game);
void display_dice_status(GameState* game);
void display_scorecard(GameState* game);
void play_yahtzee(void);
void select_category(GameState* game);
uint8_t calculate_score(uint8_t category, uint8_t dice[]);
void sort_dice(uint8_t dice[]);

#endif /* INC_UART_H_ */
