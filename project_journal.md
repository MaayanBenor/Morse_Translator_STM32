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
* Button interrupt on press and release, catching in the call back.
  * Saving press time, release time, and turning on a Btn_event flag.  
  That way calculations happen in the while loop and not in the callback.
* Functions to calculate weather the input was a Dit or a Dah based to HAL_GetTick.
* Created the BitField that will contain the Dits and Dahs as binary.
* Started working on UI in the terminal using ChatGPT for desgin.

#### TODO:
* Decide on how to implement intra and inter character spaces aswell as word spaces.
* Finish Functions:
  * write_dit_dah() and make it write to the bitfield
  * calc_dit_dat() // should it handle spaces?  

* After all the functionality is completly finished:

  * Use A dedicated timer instead of HAL_GetTick()



### BONUS FEATURES:
* A Led will turn on when pressing the button
* A Speaker will play when pressing the button
* An External button will be used for input
* The binary, morse and translation will be written to a file
* make the input of one device go to another via UART or I2C and they will translate and be able to communicate back via the same way. maybe something else that's creative. 
* Find a way to use VSCode for instead of the IDE
* Fix the double my_morse_proj/Src folder.
  


### 1/1/26 Day 3: 
#### Goals: 
* Start The TODO list from Day 2

#### What's Completed:
* Started using inttypes.h macros for printf.
* Tried to use VScode instead of cubeIDE but decided against it for now. 

### 2/1/26 Day 4: 
#### Goals: 
* Continue with the TODO list from Day 2


#### What's Completed:
* From the Bonus Features: now a Green LED will light on for as long as the button is pressed, mimicking morse communication through light siganls. 
* Decided how to implement spaces:
   1) created space_clac func that checks if a space is needed based on time between presses. returns 0 for no need, 1 for inter-character space, 2 for word space.
   2) check if return value != 0, if so print_morse_bits_t.
* made func skeletons for print_morse_bits_t() and write_to_morse_bits_t() while working with Single Responsibility Rule.
* Removed magic numbers by adding #defines.


#### TODO: 
* Const correctness, in everything including functions. 
* When to use & in functions.
* Function notation (comments explaining what they do).
* Optimize if statements, specifically for the most common occournce first if that is the best thing to do.
* finish the print & write functions using bitwise operations: 
  * writing with bit shift and mask.
* Figure out the logic of dit_dat_calc and wether it should calc spaces and make space_calc redundent.


### 15/1/26 Day 5: 
#### Goals: 
* Continue with the TODO list from Day 4


#### What's Completed:
* finish the print & write functions using bitwise operations: 
  * writing with bit shift and mask.



#### TODO: 
* Test the timing and accuracy of the print and write functions, maybe write a whole word and only then print it? 
Right now it just feels bad.
* Fix bug: the first time there is a press there is an automatic print of ?. This is happening because I check when the button is pressed if the last press happend enough time ago to count as a WORD_SPACE and then it prints. 
* Const correctness, in everything including functions. 
* When to use & in functions.
* Function notation (comments explaining what they do).
* Optimize if statements, specifically for the most common occournce first if that is the best thing to do.
* Figure out the logic of dit_dat_calc and wether it should calc spaces and make space_calc redundent.


