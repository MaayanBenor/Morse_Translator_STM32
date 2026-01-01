# Morse Translator using Timers on STM32
This project involves creating a Morse code translator using an STM32 microcontroller. The translator will convert the button input from the controller into text printed to the console.


### Day 1:
#### Goals:
* Configure the STM32 with all necessary timers, the button, UART.
* Start a local Git Repo.
#### What's Completed:
* Everything!


### 31/12 Day 2:
#### What's Completed:
* Created a separate folder for my .h and .c files
* Created my own main with and endless while loop so my code seemlesly injects into the stm32 infrastructure.
* Button interrupt on press and release, catching the call back.
* Functions to calculate weather the input was a Dit or a Dah based to HAL_GetTick.
* Created the BitField that will contain the Dits and Dahs as binary.
* Started working on UI in the terminal using ChatGPT for desgin.

#### TODO:
* Fix the double my_morse_proj/Src folder.
* Decide on how to implement intra and inter character spaces aswell as word spaces.
* Finish Functions:
  * write_dit_dah() and make it write to the bitfield
  * calc_dit_dat() // should it handle spaces?  

* After all the functionality is completly finished:

  * Use A dedicated timer instead of HAL_GetTick()
* Find a way to use VSCode for instead of the IDE
  



### BONUS FEATURES:
* A Led will turn on when pressing the button
* A Speaker will play when pressing the button
* An External button will be used for input
* The binary, morse and translation will be written to a file
* make the input of one device go to another via UART or I2C and they will translate and be able to communicate back via the same way. maybe something else that's creative. 

### 1/1/26 Day 3: 
#### Goals: 
* Start The TODO list from Day 2

#### What's Completed:
* Started using inttypes.h macros for printf.
* Tried to use VScode instead of cubeIDE but decided against it for now. 