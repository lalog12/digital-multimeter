// Engineer: Eduardo Gallegos 
// Date: 12/8/2024 
#include "main.h"      
#include "uart.h"      
#include "rng.h"       
#include "i2c.h"       
// Function prototypes 
// Core system deFinitions 
// UART interface functions 
// Random number generator 
// I2C EEPROM interface 
void SystemClock_Config(void);  // System clock configuration 
// Used to display high score 
volatile uint16_t high_score = 0; 
/******************************************************************************* 
* Main Program Entry 
* 
* Initializes system components and runs main game loop: 
* - Configures hardware peripherals 
* - Sets up system clock 
* - Initializes EEPROM for score storage 
* - Configures UART for user interface 
* - Sets up RNG for dice rolling 
* - Runs continuous game loop 
*   - Shows start animation 
*   - Plays complete game of Yahtzee 
*   - Repeats after game completion 
* 
* Program Flow: 
* 1. System initialization 
* 2. Peripheral setup 
* 3. Infinite game loop 
*******************************************************************************/ 
int main(void) { 
	// Initialize system and hardware 
	HAL_Init();               
	SystemClock_Config();     
	EEPROM_init();           
	UART_init();             
	RNG_init();              
	// Main game loop
	while (1) { 
		print_start_animation();   
		play_yahtzee();           
	} 
} 
// Display welcome animation 
// Run complete game of Yahtzee 
/******************************************************************************* 
* Die Rolling Function 
* 
* Generates and displays a random die roll with ASCII art visualization. 
* Performs the following: 
* - Generates random number 1-6 using RNG 
* - Clears screen and positions cursor 
* - Displays animated rolling sequence 
* - Shows final die face using ASCII box drawing 
* - Pauses briefly to show result 
* 
* Returns: 
* - uint8_t : The final die roll value (1-6) 
*******************************************************************************/ 
uint8_t dice_roll(void) { 
	uint8_t roll_value; 
	// Generate random die roll between 1-6 
	roll_value = (RNG_retrieve() % DICE_SIDES) + DICE_MIN; 
	// Clear screen and position cursor 
	UART_print(CLEAR); 
	UART_print(CURSORTL); 
	UART_print("*********ROLLING THE DIE*********"); 
	UART_print("\r\n\r\n"); 
	// Draw top border of die 
	UART_print("+-------+"); 
	UART_print("\r\n"); 
	// Display die face based on roll value 
	switch(roll_value) { 
		case 1: 
			UART_print("|       |"); 
			UART_print("\r\n"); 
			UART_print("|   O   |"); 
			UART_print("\r\n"); 
			UART_print("|       |"); 
			break; 
		case 2: 
			UART_print("|   O   |"); 
			UART_print("\r\n"); 
			UART_print("|       |"); 
			UART_print("\r\n"); 
			UART_print("|   O   |"); 
			break; 
		case 3: 
			UART_print("|   O   |"); 
			UART_print("\r\n"); 
			UART_print("|   O   |"); 
			UART_print("\r\n"); 
			UART_print("|   O   |"); 
			break; 
		case 4: 
			UART_print("| O   O |"); 
			UART_print("\r\n"); 
			UART_print("|       |"); 
			UART_print("\r\n"); 
			UART_print("| O   O |"); 
			break; 
		case 5: 
			UART_print("| O   O |"); 
			UART_print("\r\n"); 
			UART_print("|   O   |"); 
			UART_print("\r\n"); 
			UART_print("| O   O |"); 
			break; 
		case 6: 
			UART_print("| O   O |"); 
			UART_print("\r\n"); 
			UART_print("| O   O |"); 
			UART_print("\r\n"); 
			UART_print("| O   O |"); 
			break; 
	} 
	// Draw bottom border of die 
	UART_print("\r\n"); 
	UART_print("+-------+"); 
	UART_print("\r\n"); 
	// Pause to show final result 
	HAL_Delay(DELAY_200_MS); 
	return roll_value; 

} 
/******************************************************************************* 
* Start-up Animation Display 
* 
* Shows animated welcome sequence for game start: 
* - Clears screen and positions cursor 
* - Displays animated title appearance 
* - Shows rolling dice animation sequence 
* - Waits for user input to begin game 
* 
* Animation Sequence: 
* 1. Clear screen and pause 
* 2. Animated title reveal 
* 3. Multiple frames of rolling dice 
* 4. Loading message animation 
* 5. Wait for keypress 
* 
* Animation Frames: 
* - Uses ASCII art for dice visualization 
* - 3 unique animation frames 
* - Repeats for specified number of cycles 
*******************************************************************************/ 
void print_start_animation(void) { 
	UART_print(CLEAR); 
	// Clear screen 
	UART_print(CURSORTL); 
	HAL_Delay(DELAY_500_MS);  // Initial pause 
	// First frame - Game title appearing 
	UART_print("*********"); 
	HAL_Delay(DELAY_200_MS); 
	UART_print("YAHTZEE"); 
	HAL_Delay(DELAY_200_MS); 
	UART_print("*********"); 
	UART_print("\r\n\r\n"); 
	HAL_Delay(DELAY_500_MS); 
	// Animated dice roll 
	const char* rolling_frames[] = { 
	"  Loading...\r\n" 
	"   .------.\r\n" 
	"  /      /|\r\n" 
	" /      / |\r\n" 
	"+------+  |\r\n" 
	"|      |  +\r\n" 
	"|      | /\r\n" 
	"+------+/\r\n", 
	"  Loading...\r\n" 
	"   .------.\r\n" 
	"  /  o o /|\r\n" 
	" /  o   / |\r\n" 
	"+------+  |\r\n" 
	"|  o   |  +\r\n" 
	"|    o | /\r\n" 
	"+------+/\r\n", 
	"  Loading...\r\n" 
	"   .------.\r\n" 
	"  / o  o /|\r\n" 
	" /   o  / |\r\n" 
	"+------+  |\r\n" 
	"| o  o |  +\r\n" 
	"|  o   | /\r\n" 
	"+------+/\r\n" 
	}; 
	// Show rolling animation 
	for(uint8_t i = 0; i < ANIMATION_CYCLES; i++) { 
		for(uint8_t frame = 0; frame < FRAMES_PER_CYCLE; frame++) { 
			UART_print(CURSORTL); 
			UART_print("*********YAHTZEE*********"); 
			UART_print("\r\n\r\n"); 
			UART_print(rolling_frames[frame]); 
			HAL_Delay(DELAY_200_MS); 
		} 
	} 
	UART_print("\r\n\r\n"); 
	// Final message 
	UART_print("Press any key to start..."); 
	newDataReceived = NO_DATA; 
	while(newDataReceived == NO_DATA); 
	UART_print(CURSORTL); // Reset cursor position 
} 
/******************************************************************************* 
* Display Yahtzee Menu 
* 
* Displays the main game menu with player options: 
* - Clears screen and positions cursor 
* - Shows game title 
* - Lists all available player actions with numbers 
* - Each option is displayed on a new line for clarity 
* 
* Menu Options: 
* 1. Roll Dice 
* 2. Hold/Unhold Dice 
* 3. Choose Category 
* 4. View Scorecard 
* 5. Exit Game 
*******************************************************************************/ 
void display_yahtzee_menu(void) { 
	// Clear screen and position cursor at top 
	UART_print(CLEAR); 
	UART_print(CURSORTL); 
	// Display game title with spacing 
	UART_print("*********YAHTZEE*********\r\n\r\n"); 
	// Display menu options 
	UART_print("[1] Roll Dice\r\n"); 
	UART_print("[2] Hold/Unhold Dice\r\n"); 
	UART_print("[3] Choose Category\r\n"); 
	UART_print("[4] View Scorecard\r\n"); 
	UART_print("[5] Exit Game\r\n\r\n"); 
} 
/******************************************************************************* 
* Roll Multiple Yahtzee Dice 
* 
* Rolls all non-held dice and updates game state. 
* - Iterates through all 5 dice 
* - Checks hold flag for each die 
* - Rolls only unheld dice using dice_roll() 
* - Updates dice values in game state 
* - Decrements remaining rolls for this turn 
* 
* Parameters: 
* - GameState* game : Pointer to game state containing dice values and hold flags 
*******************************************************************************/ 
void roll_yahtzee_dice(GameState* game) { 
	// Roll each die that isn't being held 
	for(uint8_t i = 0; i < NUM_DICE; i++) { 
		if(!game->hold[i]) {            
		// Check if die is not held 
		game->dice[i] = dice_roll(); // Roll and store new value 
		} 
	} 
	// Decrement remaining rolls for this turn 
	game->rolls_left--; 
} 
/******************************************************************************* 
* Display Dice Status 
* 
* Shows current state of all dice and their hold status: 
* - Prints current value of each die (1-6) 
* - Shows hold status for each die position 
* - H indicates held dice 
* - - indicates dice available to roll 
* 
* Parameters: 
* - GameState* game : Pointer to game state containing dice values and hold flags 
*******************************************************************************/ 
void display_dice_status(GameState* game) { 
	// Display current value of each die 
	UART_print("\r\nCurrent Dice: "); 
	for(uint8_t i = 0; i < NUM_DICE; i++) { 
		char num = game->dice[i] + '0';    
		transmitUART(num);                 
		UART_print(" ");                   
	} 
	// Display hold status for each die 
	UART_print("\r\nHold Status:  "); 
	for(uint8_t i = 0; i < NUM_DICE; i++) { 
		// Convert to ASCII 
		// Send single character 
		// Add spacing 
		UART_print(game->hold[i] ? "H " : "- ");  // H for held, - for not held 
	} 
	UART_print("\r\n"); 
} 


/******************************************************************************* 
* Display Yahtzee Scorecard 
* 
* Shows complete game scorecard with: 
* - All 13 scoring categories and their current values 
* - Marks unused categories with -- 
* - Calculates and displays running total score 
* - Updates and displays high score from EEPROM 
* - Formats all numbers as 2-3 digit displays 
* 
* Parameters: 
* - GameState* game : Pointer to game state containing scores and category usage 
* 
* Notes: 
* - Updates EEPROM if new high score is achieved 
* - Uses number to string conversion for score display 
* - Categories are displayed in standard Yahtzee order 
*******************************************************************************/ 
void display_scorecard(GameState* game) { 
	char num_str[NUM_STR_BUFFER_SIZE1]; 
	// Define category names in standard order 
	const char* categories[] = { 
	"Ones", "Twos", "Threes", "Fours", "Fives", "Sixes", 
	"3 of a Kind", "4 of a Kind", "Full House", 
	"Small Straight", "Large Straight", "Yahtzee", "Chance" 
	}; 
	// Clear screen and display header 
	UART_print(CLEAR); 
	UART_print(CURSORTL); 
	UART_print("*********SCORECARD*********\r\n\r\n"); 
	// Display each category and its score 
	for(uint8_t i = 0; i < NUM_CATEGORIES; i++) { 
		UART_print(categories[i]); 
		UART_print(": "); 
		if(game->used[i]) { 
			// Convert score to 2-digit string 
			num_str[0] = (game->scores[i] / TENS_DIVISOR) + '0'; 
			num_str[1] = (game->scores[i] % TENS_DIVISOR) + '0'; 
			num_str[2] = '\0'; 
			UART_print(num_str); 
		} 
		else { 
			UART_print("--");  
		} 
		UART_print("\r\n"); 
	} 
	// Calculate total score 
	uint16_t total = NO_DATA; 
	// Mark unused categories 
	for(uint8_t i = 0; i < NUM_CATEGORIES; i++) { 
		if(game->used[i]) total += game->scores[i]; 
	} 
	// Handle high score 
	high_score = EEPROM_read(HIGH_SCORE_ADDR); 
	if (total > high_score) { 
		high_score = total; 
		EEPROM_write(HIGH_SCORE_ADDR, total); 
		HAL_Delay(EEPROM_WRITE_DELAY_MS); 
	} 
	// Display total score (3 digits) 
	UART_print("\r\nTotal Score: "); 
	num_str[0] = (total / HUNDREDS_DIVISOR) + '0'; 
	num_str[1] = (total / TENS_DIVISOR % TENS_DIVISOR) + '0'; 
	num_str[2] = (total % TENS_DIVISOR) + '0'; 
	num_str[3] = '\0'; 
	UART_print(num_str); 
	UART_print("\r\n"); 
	// Display high score (3 digits) 
	num_str[0] = (high_score / HUNDREDS_DIVISOR) + '0'; 
	num_str[1] = (high_score / TENS_DIVISOR % TENS_DIVISOR) + '0'; 
	num_str[2] = (high_score % TENS_DIVISOR) + '0'; 
	num_str[3] = '\0'; 
	UART_print("\r\nHigh Score: "); 
	UART_print(num_str); 
	UART_print("\r\n"); 
} 
/******************************************************************************* 
* Yahtzee Game Main Loop 
* 
* Controls the main game flow and state for an entire game of Yahtzee. 
* - Initializes new game state 
* - Displays menu and processes user input 
* - Manages rolls, turns, and dice selection 
* - Handles scoring and category selection 
* - Tracks game progression until completion 
* - Shows final score and handles game over 
* 
* Game Flow: 
* 1. Shows main menu with options 
* 2. Displays current rolls/turns remaining 
* 3. Shows dice status (values and holds) 
* 4. Processes player actions: 
*    - Rolling dice 
*    - Holding/unholding dice 
*    - Selecting scoring categories 
*    - Viewing scorecard 
*    - Exiting game 
* 5. Continues until all categories used 
* 
* Game Rules: 
* - 13 turns total (one per scoring category) 
* - 3 rolls allowed per turn 
* - Player can hold any dice between rolls 
* - Must roll at least once before scoring 
* - Game ends when all categories are used 
*******************************************************************************/ 
void play_yahtzee(void) { 
	// Initialize new game state 
	GameState game = {NO_DATA}; 
	game.rolls_left = MAX_ROLLS_PER_TURN; 
	game.turns_left = NUM_CATEGORIES; 
	char choice; 
	// Main game loop - continues while categories remain 
	while(game.turns_left > 0) { 
		display_yahtzee_menu(); 
		// Display current game status 
		UART_print("Rolls left: "); 
		transmitUART(game.rolls_left + '0'); 
		UART_print("\r\nTurns left: "); 
		// Convert turns remaining to string display 
		char num_str[NUM_STR_BUFFER_SIZE2]; 
		num_str[0] = (game.turns_left / TENS_DIVISOR ) + '0';  // Tens digit 
		num_str[1] = (game.turns_left % TENS_DIVISOR ) + '0';  // Ones digit 
		num_str[2] = '\0';                                      
		UART_print(num_str); 
		UART_print("\r\n\n"); 
		display_dice_status(&game); 
		// Get and process player input 
		UART_print("\r\nEnter choice: "); 
		newDataReceived = NO_DATA; 
		while(!newDataReceived); 
		choice = receivedChar; 
		// Handle player actions 
		switch(choice) { 
			case '1':   
				// Roll dice if rolls remain 
				if(game.rolls_left > 0) { 
					roll_yahtzee_dice(&game); 
				} 
				else { 
					// String terminator 
					UART_print("\r\nNo rolls left! Choose a category.\r\n"); 
					HAL_Delay(DELAY_1000_MS); 
				} 
				break; 
			case '2':   
				// Toggle hold status for selected die 
				UART_print("\r\nEnter die number (1-5): "); 
				newDataReceived = NO_DATA; 
				while(!newDataReceived); 
				choice = receivedChar; 
				if(choice >= '1' && choice <= '5') { 
					uint8_t die = choice - '1'; 
					game.hold[die] = !game.hold[die]; 
				} 
				break; 
			case '3':   
				// Select scoring category if dice were rolled 
				if(game.rolls_left < MAX_ROLLS_PER_TURN) { 
					select_category(&game); 
					game.rolls_left = MAX_ROLLS_PER_TURN; 
					game.turns_left--; 
					// Reset dice and hold states for next turn 
					for(uint8_t i = 0; i < NUM_DICE; i++) { 
						game.hold[i] = false; 
						game.dice[i] = NO_DATA; 
					} 
				} 
				else { 
					UART_print("\r\nYou must roll at least once!\r\n"); 
					HAL_Delay(DELAY_1000_MS); 
				} 
				break; 

			case '4':   
				// View current scorecard 
				display_scorecard(&game); 
				UART_print("\r\nPress any key to continue..."); 
				newDataReceived = NO_DATA; 
				while(!newDataReceived); 
				break; 

			case '5':   
				return; 
		} 
	} 
	// Exit game early 
	// Handle game over sequence 
	display_scorecard(&game); 
	UART_print("\r\nGame Over!\r\n"); 
	UART_print("Press any key to exit..."); 
	newDataReceived = NO_DATA; 
	while(!newDataReceived); 
	HAL_Delay(DELAY_2000_MS); 
} 
/******************************************************************************* 
* Select Scoring Category 
* 
* Handles category selection and scoring process: 
* - Displays list of unused categories 
* - Processes player input (including 2-digit numbers) 
* - Validates category selection 
* - Calculates and records score for chosen category 
* 
* Parameters: 
* - GameState* game : Pointer to current game state 
* 
* Category Processing: 
* - Displays categories 1-13 
* - Handles two-digit input (10-13) 
* - Only shows unused categories 
* - Validates selection before scoring 
* - Updates game state with new score 
*******************************************************************************/ 
void select_category(GameState* game) { 
	UART_print("\r\nSelect category:\r\n"); 
	// Define category names with numbers 
	const char* categories[] = { 
		"1. Ones", "2. Twos", "3. Threes", "4. Fours", "5. Fives", "6. Sixes", 
		"7. Three of a Kind", "8. Four of a Kind", "9. Full House", 
		"10. Small Straight", "11. Large Straight", "12. Yahtzee", "13. Chance" 
	}; 
	// Display only unused categories 
	for(uint8_t i = 0; i < NUM_CATEGORIES; i++) { 
		if(!game->used[i]) { 
			UART_print(categories[i]); 
			UART_print("\r\n"); 
		} 
	} 
	// Get and process player selection 
	UART_print("\r\nEnter category number: "); 
	newDataReceived = NO_DATA; 
	while(!newDataReceived); 
	uint8_t choice = receivedChar - '0'; 
	// Handle two-digit category numbers (10-13) 
	if(choice == FIRST_DIGIT) { 
		UART_print("1");  
		// Echo first digit 
		newDataReceived = NO_DATA; 
		while(!newDataReceived);  // Wait for second digit 
		uint8_t second_digit = receivedChar - '0'; 
		if(second_digit >= MIN_SECOND_DIGIT && second_digit <= MAX_SECOND_DIGIT) { 
			choice = BASE_CHOICE + second_digit; 
			char echo_buffer[ECHO_BUFFER_SIZE] = {receivedChar, '\0'}; 
			UART_print(echo_buffer);  
			// Echo second digit 
		} 
	} 
	choice--;  // Convert to 0-based array index 
	// Validate and process category selection 
	if(choice >= CATEGORY_MIN && choice < NUM_CATEGORIES && !game->used[choice]) { 
		game->scores[choice] = calculate_score(choice, game->dice); 
		game->used[choice] = true; 
	} 
} 
	/******************************************************************************* 
	* Calculate Yahtzee Score 
	* 
	* Calculates score for chosen category based on current dice values. 
	* Handles all standard Yahtzee scoring combinations: 
	* - Upper section (Ones through Sixes) 
	* - Three/Four of a Kind 
	* - Full House 
	* - Small/Large Straight 
	* - Yahtzee 
	* - Chance 
	* 
	* Parameters: 
	* - uint8_t category : Selected scoring category (0-12) 
	* - uint8_t dice[]   : Array of current dice values 
	* 
	* Returns: 
	* - uint8_t : Calculated score for the category 
	* 
	* Scoring Logic: 
	* - Upper section: Sum of matching dice 
	* - 3/4 of Kind: Sum of all dice if combination found 
	* - Full House: 25 points 
	* - Small Straight: 30 points (sequence of 4) 
	* - Large Straight: 40 points (sequence of 5) 
	* - Yahtzee: 50 points 
	* - Chance: Sum of all dice 
	*******************************************************************************/ 
	uint8_t calculate_score(uint8_t category, uint8_t dice[]) { 
	uint8_t score = NO_DATA; 
	uint8_t counts[COUNTS_BUFFER_SIZE] = {NO_DATA};  // Array to track dice counts 
	// Count occurrences of each dice value 
	for(uint8_t i = 0; i < NUM_DICE; i++) { 
		counts[dice[i]-1]++; 
	} 
	switch(category) { 
		case 0: // Ones 
		case 1: // Twos 
		case 2: // Threes 
		case 3: // Fours 
		case 4: // Fives 
		case 5: // Sixes 
			return counts[category] * (category + 1); 

		case 6: // Three of a kind 
			for(uint8_t i = 0; i < DICE_FACE_MAX; i++) { 
				if(counts[i] >= THREE_OF_A_KIND) { 
					for(uint8_t j = 0; j < NUM_DICE; j++) { 
						score += dice[j]; 
					} 
					return score; 
				} 
			} 
			break; 
		case 7: // Four of a kind 
			for(uint8_t i = 0; i < DICE_FACE_MAX; i++) { 
				if(counts[i] >= FOUR_OF_A_KIND) { 
					for(uint8_t j = 0; j < NUM_DICE; j++) { 
						score += dice[j]; 
					} 
					return score; 
				} 
			} 
			break; 
		case 8: // Full house 
			{ 
				bool has_three = false; 
				bool has_two = false; 
				for(uint8_t i = 0; i < DICE_FACE_MAX; i++) { 
					if(counts[i] == THREE_DICE) has_three = true; 
					if(counts[i] == TWO_DICE) has_two = true; 
				} 
				if(has_three && has_two) return FULL_HOUSE_SCORE; 
			} 
			break; 
		case 9: // Small straight 
			sort_dice(dice); 
			for(uint8_t i = 0; i < SEQUENCE_START; i++) { 
				if(dice[i] + CONSECUTIVE == dice[i+OFFSET_ONE] && 
				dice[i+OFFSET_ONE] + CONSECUTIVE == dice[i+OFFSET_TWO] && 
				dice[i+OFFSET_TWO] + CONSECUTIVE == dice[i+OFFSET_THREE]) { 
					return SMALL_STRAIGHT_SCORE; 
				} 
			} 
			break; 
		case 10: // Large straight 
			sort_dice(dice); 
			if(dice[DICE_INDEX_0] + CONSECUTIVE == dice[DICE_INDEX_1] && 
			dice[DICE_INDEX_1] + CONSECUTIVE == dice[DICE_INDEX_2] && 
			dice[DICE_INDEX_2] + CONSECUTIVE == dice[DICE_INDEX_3] && 
			dice[DICE_INDEX_3] + CONSECUTIVE == dice[DICE_INDEX_4]) { 
				return LARGE_STRAIGHT_SCORE; 
			} 
			break; 
		case 11: // Yahtzee 
			for(uint8_t i = 0; i < DICE_FACE_MAX; i++) { 
				if(counts[i] == YAHTZEE_DICE) return YAHTZEE_SCORE; 
			} 
			break;

		case 12: // Chance 
			for(uint8_t i = 0; i < NUM_DICE; i++) { 
				score += dice[i]; 
			} 
			return score; 
	} 
	return NO_DATA;  // Return 0 if no score combination found 
} 

/******************************************************************************* 
* Sort Dice Array 
* 
* Implements bubble sort to arrange dice values in ascending order. 
* - Used for checking straight combinations 
* - Modifies array in-place 
* - Required for scoring small and large straights 
* 
* Parameters: 
* - uint8_t dice[] : Array of dice values to be sorted 
* 
* Implementation: 
* - Uses standard bubble sort algorithm 
* - Makes N-1 passes through the array 
* - Swaps adjacent elements if out of order 
*******************************************************************************/ 
void sort_dice(uint8_t dice[]) { 
	// Outer loop for number of passes 
	for(uint8_t i = 0; i < NUM_DICE - OFFSET_ONE; i++) { 
		// Inner loop for pairwise comparisons 
		for(uint8_t j = 0; j < NUM_DICE - i - OFFSET_ONE; j++) { 
			// Swap if elements are out of order 
			if(dice[j] > dice[j + OFFSET_ONE]) { 
				uint8_t temp = dice[j]; 
				dice[j] = dice[j + OFFSET_ONE]; 
				dice[j + OFFSET_ONE] = temp; 
			} 
		} 
	} 
}