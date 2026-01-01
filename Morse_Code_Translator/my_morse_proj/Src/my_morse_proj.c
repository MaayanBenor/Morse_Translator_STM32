#include "my_morse_proj.h"
#include "main.h"


uint32_t Btn_press_time;
uint32_t Btn_release_time;
volatile uint8_t  Btn_event = 0;

uint32_t Btn_press_length;
uint32_t Btn_release_length;


// is called before the stm's while, basically overrides it.
void my_morse_proj_main() {
	print_welcome();
	while(1) {
		if(Btn_event){
			Btn_event = 0;
			print_button_press_difference_time(Btn_press_time, Btn_release_time);
			write_dit_dah(dit_dah_calc(Btn_press_time, Btn_release_time));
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
        }
        else
        {
        	Btn_release_time = HAL_GetTick();
        	Btn_event = 1;
            // button released
        }
    }
}

uint8_t dit_dah_calc(uint32_t Btn_press_time, uint32_t Btn_release_time){
	if((Btn_release_time - Btn_press_time) < DAH_LEN) {
		return DIT;
	}
	else {
		return DAH;
	}
}
void write_dit_dah(uint8_t dit_dah){
	//todo: write to the bitfield
	printf("%d \r\n", dit_dah);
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

