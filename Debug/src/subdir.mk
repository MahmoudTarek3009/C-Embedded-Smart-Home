################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/ADC_Program.c \
../src/APP.c \
../src/DIO_program.c \
../src/EXTI_Program.c \
../src/GI_Program.c \
../src/KEYPAD_Program.c \
../src/LCD_Program.c \
../src/LED_Program.c \
../src/STEPPERMOTOR_Program.c \
../src/TIMERS_Program.c \
../src/UART_Program.c 

OBJS += \
./src/ADC_Program.o \
./src/APP.o \
./src/DIO_program.o \
./src/EXTI_Program.o \
./src/GI_Program.o \
./src/KEYPAD_Program.o \
./src/LCD_Program.o \
./src/LED_Program.o \
./src/STEPPERMOTOR_Program.o \
./src/TIMERS_Program.o \
./src/UART_Program.o 

C_DEPS += \
./src/ADC_Program.d \
./src/APP.d \
./src/DIO_program.d \
./src/EXTI_Program.d \
./src/GI_Program.d \
./src/KEYPAD_Program.d \
./src/LCD_Program.d \
./src/LED_Program.d \
./src/STEPPERMOTOR_Program.d \
./src/TIMERS_Program.d \
./src/UART_Program.d 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: AVR Compiler'
	avr-gcc -Wall -g2 -gstabs -O0 -fpack-struct -fshort-enums -ffunction-sections -fdata-sections -std=gnu99 -funsigned-char -funsigned-bitfields -mmcu=atmega32 -DF_CPU=8000000UL -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


