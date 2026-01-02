#ifndef INC_MY_MORSE_PROJ_H_
#define INC_MY_MORSE_PROJ_H_
#include <inttypes.h>
#include "stm32f7xx_hal.h"
#include <stdio.h>

extern UART_HandleTypeDef huart3;	//Change to match your UART number

#define UART_DEBUG &huart3				//Debug UART
#define GPIO_USER_BUTTON GPIO_PIN_13	//User button's pin number

#define DIT 0					   // Dit is represented as 0 in Binary
#define DAH 1					   // Dah is represented as 1 in Binary
#define UNIT_LEN 		 120       //Base time unit in milliseconds
#define DIT_LEN          UNIT_LEN  // Dit duration (1 Unit length
#define DAH_LEN          (UNIT_LEN* 3) // Dah duration (3 Unit lengths)
#define INTRA_SPACE_LEN  UNIT_LEN     // Space between symbols in the same letter
#define INTER_SPACE_LEN  (UNIT_LEN * 3) // Space between letters
#define WORD_SPACE_LEN   (UNIT_LEN * 7) // Space between words
#define WORD_SPACE 2					// the value of word space
#define INTER_SPACE 1					// the value of inter-character space
#define INTRA_SPACE 0					// the calue of intra-character space

typedef struct {
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
    uint8_t bit2 : 1;
    uint8_t bit3 : 1;
    uint8_t bit4 : 1;

    uint8_t index : 3;
    //numbers 1-5 (0-4?)represent which bit to write to next.
    //this leaves us with 3 bits that can be used to signal if a space is required?

} morse_bits_t;

void my_morse_proj_main();
uint8_t dit_dah_calc(const uint32_t Btn_press_time, const uint32_t Btn_release_time);
int space_calc(const uint32_t Btn_press_time, const uint32_t Btn_release_time);
void write_dit_dah_to_debug(const uint8_t dit_dah);
void write_to_morse_bits_t(const uint8_t dit_dah, morse_bits_t *m_letter);

void print_morse_bits_t(const * morse_bits_t, const int space_result);
void print_button_press_times(uint32_t Btn_press_time, uint32_t Btn_release_time);
void print_button_press_difference_time(uint32_t Btn_press_time, uint32_t Btn_release_time);
void print_welcome();
#endif
