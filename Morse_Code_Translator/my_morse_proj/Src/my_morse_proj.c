#include "my_morse_proj.h"
#include "main.h"


volatile uint32_t Btn_press_time;
volatile uint32_t Btn_release_time;
volatile uint32_t old_Btn_release_time; // for calculating how long the button was not pressed for
volatile uint8_t  Btn_event = 0;

// Length 1 (2 entries)
static const char morse_len1[2] = {
    'E', // 0 (.)
    'T'  // 1 (-)
};

// Length 2 (4 entries)
static const char morse_len2[4] = {
    'I', // 00 (..)
    'A', // 01 (.-)
    'N', // 10 (-.)
    'M'  // 11 (--)
};

// Length 3 (8 entries)
static const char morse_len3[8] = {
    'S', // 000 (...)
    'U', // 001 (..-)
    'R', // 010 (.-.)
    'W', // 011 (.--)
    'D', // 100 (-..)
    'K', // 101 (-.-)
    'G', // 110 (--.)
    'O'  // 111 (---)
};

// Length 4 (16 entries)
static const char morse_len4[16] = {
    'H','V','F','?',   // 0000–0011
    'L','?','P','J',   // 0100–0111
    'B','X','C','Y',   // 1000–1011
    'Z','Q','?','?'    // 1100–1111
};

// Length 5 (32 entries)
static const char morse_len5[32] = {
    '5','4','?','?',   // 00000–00011
    '3','?','?','?',   // 00100–00111
    '2','?','?','?',   // 01000–01011
    '?','?','?','1',   // 01100–01111

    '6','?','?','?',   // 10000–10011
    '?','?','?','?',   // 10100–10111
    '7','?','?','8',   // 11000–11011
    '9','0','?','?'    // 11100–11111
};

// is called before the stm's while, basically overrides it.
void my_morse_proj_main() {


morse_bits_t morse_letter = {0};
int space_result = 0;

//uint32_t Btn_press_length;
//uint32_t Btn_release_length;

	print_welcome();
	while(1) {
		if(Btn_event){
			Btn_event = 0;															// reset flag

			//print to console the time difference and DIT/DAH
			//print_button_press_difference_time(Btn_press_time, Btn_release_time);	// print press length
			//write_dit_dah_to_debug(dit_dah_calc(Btn_press_time, Btn_release_time)); // prints 1/0 to console

			// check if printing is needed
			space_result = space_calc(Btn_press_time, old_Btn_release_time);
			//writes to morse_letter
			if(space_result == INTRA_SPACE){
				write_to_morse_bits_t(dit_dah_calc(Btn_press_time, Btn_release_time), &morse_letter);
			}
			//prints and resets morse_letter
			else{
				print_morse_bits_t(&morse_letter, space_result);						// prints and resets bits and index
			}

		}
	}
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == USER_Btn_Pin)
    {
        if (HAL_GPIO_ReadPin(USER_Btn_GPIO_Port, USER_Btn_Pin) == GPIO_PIN_SET)
        {
            // button pressed
        	Btn_press_time = HAL_GetTick();
        	HAL_GPIO_TogglePin(LD1_GPIO_Port,LD1_Pin);
        }
        else
        {
        	old_Btn_release_time = Btn_release_time;
        	Btn_release_time = HAL_GetTick();
        	HAL_GPIO_TogglePin(LD1_GPIO_Port,LD1_Pin);
        	Btn_event = 1;
            // button released
        }
    }
}

uint8_t dit_dah_calc(const uint32_t Btn_press_time, const uint32_t Btn_release_time){
	if((Btn_release_time - Btn_press_time) < DAH_LEN) {
		return DIT;
	}
	else {
		return DAH;
	}
}

void write_dit_dah_to_debug(const uint8_t dit_dah){
	printf("%d \r\n", dit_dah);
}

void write_to_morse_bits_t(const uint8_t dit_dah, morse_bits_t *m_letter){
// write bit using a mask
		m_letter->bits |= (dit_dah << m_letter->index);
		m_letter->index++;

// there aren't any letters in morse that are more then 5 dit_dahs
	if(m_letter->index > 4){
		print_morse_bits_t(m_letter, WORD_SPACE); // also resets m_letter
	}

}

int space_calc(const uint32_t Btn_press_time, const uint32_t old_Btn_release_time){
	uint32_t difference = Btn_press_time - old_Btn_release_time; //how long the button was not pressed for

	if(difference < INTER_SPACE_LEN) {
			return INTRA_SPACE; // DIFFERENCE == INTRA_SPACE_LEN (means waiting for next dit/dah)
		}
	else if(difference > WORD_SPACE_LEN){
		return WORD_SPACE;	// DIFFERENCE == WORD_SPACE_LEN (means to print the character AND a space
	}
	else {  // difference == INTER_SPACE_LEN
		return INTER_SPACE;	// DIFFERENCE == INTER_SPACE_LEN (means to print the character but NO space
	}
}

void print_morse_bits_t(morse_bits_t *m_letter, const int space_result){
//	print the morse letter
	printf("%c\r\n", decode_morse(m_letter->bits, m_letter->index));

//	check if space is needed, if so print it.
	if(space_result == WORD_SPACE) {
		printf(" \r\n");
		//printf("print_morse_bits_t - space_result == wordspace\r\n");
	}

//	reset bits and index
	m_letter->bits = 0;
	m_letter->index = 0;

}

char decode_morse(const uint8_t bits, const uint8_t length)
{
    switch (length)
    {
        case 1: return morse_len1[bits];
        case 2: return morse_len2[bits];
        case 3: return morse_len3[bits];
        case 4: return morse_len4[bits];
        case 5: return morse_len5[bits];
        default: return '?';
    }
}


void print_welcome(){
	printf(
	    "\r\n"
	    "╔══════════════════════════════════════════════╗\r\n"
	    "║        MORSE CODE TRANSLATOR (STM32)         ║\r\n"
	    "╠══════════════════════════════════════════════╣\r\n"
	    "║ Timing configuration (milliseconds):         ║\r\n"
	    "║                                              ║\r\n"
	    "║   Unit length      : %4lu ms                 ║\r\n"
	    "║   Dit (.)          : %4lu ms  (1 unit)       ║\r\n"
	    "║   Dah (-)          : %4lu ms  (3 units)      ║\r\n"
	    "║   Intra-symbol gap : %4lu ms                 ║\r\n"
	    "║   Inter-letter gap : %4lu ms                 ║\r\n"
	    "║                                              ║\r\n"
	    "╚══════════════════════════════════════════════╝\r\n\r\n",
	    (unsigned long)UNIT_LEN,
	    (unsigned long)DIT_LEN,
	    (unsigned long)DAH_LEN,
	    (unsigned long)INTRA_SPACE_LEN,
	    (unsigned long)INTER_SPACE_LEN
	);


}


//Debug Functions

void print_button_press_times(uint32_t Btn_press_time, uint32_t Btn_release_time){
	printf("Btn_press_time = %" PRIu32 "ms \r\nBtn_release_time = %" PRIu32 "ms\r\n",Btn_press_time, Btn_release_time);

}

void print_button_press_difference_time(uint32_t Btn_press_time, uint32_t Btn_release_time){
	printf("press time = %" PRIu32 "ms\r\n\n",(Btn_release_time - Btn_press_time));
}

