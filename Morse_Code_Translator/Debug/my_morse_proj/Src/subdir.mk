################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../my_morse_proj/Src/Tools.c \
../my_morse_proj/Src/my_morse_proj.c 

OBJS += \
./my_morse_proj/Src/Tools.o \
./my_morse_proj/Src/my_morse_proj.o 

C_DEPS += \
./my_morse_proj/Src/Tools.d \
./my_morse_proj/Src/my_morse_proj.d 


# Each subdirectory must supply rules for building sources it contributes
my_morse_proj/Src/%.o my_morse_proj/Src/%.su my_morse_proj/Src/%.cyclo: ../my_morse_proj/Src/%.c my_morse_proj/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F756xx -c -I../Core/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Drivers/CMSIS/Include -I../my_morse_proj/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-my_morse_proj-2f-Src

clean-my_morse_proj-2f-Src:
	-$(RM) ./my_morse_proj/Src/Tools.cyclo ./my_morse_proj/Src/Tools.d ./my_morse_proj/Src/Tools.o ./my_morse_proj/Src/Tools.su ./my_morse_proj/Src/my_morse_proj.cyclo ./my_morse_proj/Src/my_morse_proj.d ./my_morse_proj/Src/my_morse_proj.o ./my_morse_proj/Src/my_morse_proj.su

.PHONY: clean-my_morse_proj-2f-Src

