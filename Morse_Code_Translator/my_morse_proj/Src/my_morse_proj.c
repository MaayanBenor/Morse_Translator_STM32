#include "my_morse_proj.h"
#include "main.h"



// is called before the stm's while, basically overrides it.
void my_morse_proj_main() {

uint32_t Btn_press_time;
uint32_t Btn_release_time;
uint32_t old_Btn_release_time; // for calculating how long the button was not pressed for
volatile uint8_t  Btn_event = 0;
int space_result = 0;

morse_bits_t morse_letter = {0};

//uint32_t Btn_press_length;
//uint32_t Btn_release_length;


	print_welcome();
	while(1) {
		if(Btn_event){
			Btn_event = 0;															// reset flag
			print_button_press_difference_time(Btn_press_time, Btn_release_time);	// print press length
			space_result = space_calc(Btn_press_time, old_Btn_release_time);		// check if printing is needed
			if(space_result != INTRA_SPACE){
				print_morse_bits_t(morse_letter, space_result);						// prints and resets bits and index
			}

			write_dit_dah_to_debug(dit_dah_calc(Btn_press_time, Btn_release_time)); // prints 1/0 to console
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


// increment index

// check if greater then 4, if so print with a space.
	if(index > 4){
		print_morse_bits_t(m_letter, WORD_SPACE);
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

void print_morse_bits_t(const * m_letter, const int space_result){
//	print the morse letter

//	check if space is needed, if so print it.
	if(space_result == 2) {
		printf(" ");
	}

//	reset bits and index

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

