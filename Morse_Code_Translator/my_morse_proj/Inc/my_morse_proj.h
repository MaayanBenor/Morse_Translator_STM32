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
#define INTRA_SPACE_LEN  (UNIT_LEN * 3) // Space between symbols in the same letter
#define INTER_SPACE_LEN  (UNIT_LEN * 7) // Space between letters


typedef struct {
    uint8_t bit1 : 1;
    uint8_t bit2 : 1;
    uint8_t bit3 : 1;
    uint8_t bit4 : 1;
    uint8_t bit5 : 1;
    uint8_t bit6 : 1;
    uint8_t reserved : 2;

} morse_bits_t;

void my_morse_proj_main();
uint8_t dit_dah_calc(uint32_t Btn_press_time, uint32_t Btn_release_time);
void write_dit_dah(uint8_t dit_dah); //add morse_bit_t to param
void print_morse_bits_t(morse_bits_t);
void print_button_press_times(uint32_t Btn_press_time, uint32_t Btn_release_time);
void print_button_press_difference_time(uint32_t Btn_press_time, uint32_t Btn_release_time);
void print_welcome();
#endif
