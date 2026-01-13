/*
 * APP.c
 *
 *  Created on: Jan 28, 2023
 *      Author: mahmo
 */


// Built in Library
#define F_CPU 8000000UL
#include <util/delay.h>


// Library Layer
#include "../include/LIB/STD_TYPES.h"
#include "../include/LIB/BIT_MATH.h"

// MCAL
#include "../include/MCAL/DIO/DIO_Interface.h"
#include "../include/MCAL/ADC/ADC_Interface.h"
#include "../include/MCAL/EXTI/EXTI_Interface.h"
#include "../include/MCAL/TIMERS/TIMERS_Interface.h"
#include "../include/MCAL/GI/GI_Interface.h"
#include "../include/MCAL/UART/UART_Interface.h"
//HAL
#include "../include/HAL/LED/LED_Interface.h"
#include "../include/HAL/KEYPAD/KEYPAD_Interface.h"
#include "../include/HAL/LCD/LCD_Interface.h"
#include "../include/HAL/STEPPERMOTOR/STEPPERMOTOR_Interface.h"




/*******************************************/
//ID Passwords Saved
#define ID_1_PASSWORD	1111
#define ID_2_PASSWORD	5678
#define ID_3_PASSWORD	4863
#define ID_4_PASSWORD	3465
#define ID_5_PASSWORD	3984
#define ID_6_PASSWORD	4533
#define ID_7_PASSWORD	1378
#define ID_8_PASSWORD	4078
#define ID_9_PASSWORD	7353
#define ID_10_PASSWORD	4643
/********************************************/
// MACROS
#define Correct_Password	1
#define INCorrect_Password	2

#define LED1_ON     			'A'
#define LED1_OFF    			'a'
#define SERVO_MOTOR_CLK  		'B'
#define SERVO_MOTOR_ANTICLK 	'b'
#define ENTRY_MODE  			'E'
#define EXIT_MODE  				'e'
/*******************************************/
//Functions prototype
void Rotate_voidMotorClk(void);
void Rotate_voidMotorAntiClk(void);
void Unlock_voidDoor (void);
void Lock_voidDoor (void);
void HSERVO_voidSetAngle (u8 A_u8Angle);
void Entry_voidMode(void);
u8 Check_u8Password(u8 A_u8KeyPressed);
/*******************************************/
//Global Variables
u8 global_u8PositionIndex= 0;
// Uart Data
 enum U_Authentication{
	 NotAuthenticated,
	 Authenticated
 };
 u8 global_u8Authentication=NotAuthenticated;


/*******************************************/


int main ()
{
/****************************************************************************/
/*						DIO Prefierals INIT							 		*/
/****************************************************************************/
/*	LCD:	DATA PORT			--> PORTC	PIN C0>C7	OUTPUT-LOW			*/
/*			CONTROL PORT(RS-RW)	--> PORTA	PIN A6,A7	OUTPUT-LOW    		*/
/*			CONTROL PORT(E)		--> PORTB	PIN B7		OUTPUT-LOW			*/
/*																			*/
/* ADC:		AVCC-->VCC		AREF-->Capacitor 1uf-->VCC						*/
/* LM35: 						--> PORTA	PIN A4		INPUT-FLOATING		*/
/* LDR:							--> PORTA	PIN A5		INPUT-FLOATING		*/
/* 																			*/
/* PWM: 	OC0					--> PORTB 	PIN B3		OUTPUT-LOW			*/
/* 																			*/
/* 			 																*/
/* EXTI:	EXTI2				--> PORTB	PIN B2		INPUT-PULLUP		*/
/* 			EXTI0				--> PORTD	PIN D2		INPUT-PULLUP		*/
/* 			EXTI1				--> PORTD	PIN D3		INPUT-PULLUP		*/
/* 																			*/
/* STEPPER Motor			--> PORTA 	PIN A0,A1,A2,A3	OUTPUT-LOW			*/
/*																			*/
/* UART						--> PORTD 	PIN D0,D1		OUTPUT-LOW			*/
/*																			*/
/* RED LED					--> PORTB	PIN B1			OUTPUT-LOW			*/
/* Buzzer 					--> PORTB	PIN B0			OUTPUT-LOW			*/
/* SERVO Motor 				--> PORTD	PIN	D5			OUTPUT-LOW			*/
/****************************************************************************/


 MDIO_voidInit();
 HLCD_voidInit();
 MADC_voidInit();
 Uart_Init();

 u16 local_u16TempDigitalValue=0;
 u16 local_u16TempValue=0;
 u16 local_u16LDRDigitalValue=0;
 u16 local_u16LightIntensityValue=0;
u16  local_u8LightPercent=0;

 // PWM Signal on timer0
 MTIMER0_voidInit();
 u8 local_u8PWMLED=0;

 //EXTI Config & Enable for Motor & Global Intterupt enable
// MEXTI_voidSetCfg(EXTI0,FALLING_EDGE);
// MEXTI_voidSetCfg(EXTI1,FALLING_EDGE);
// MEXTI_voidEnableINT(EXTI0);
// MEXTI_voidEnableINT(EXTI1);
// MEXI_voidSetCallBack(EXTI0,Rotate_voidMotorAntiClk);
// MEXI_voidSetCallBack(EXTI1,Rotate_voidMotorClk);


 // Timer1 On PWM for Servo
 MTIMER1_voidInit();
 MGI_voidEnable();
 //	Password Mode on EXTI2
 MEXTI_voidSetCfg(EXTI2,FALLING_EDGE);
 MEXTI_voidEnableINT(EXTI2);
 MEXI_voidSetCallBack(EXTI2,Entry_voidMode);


 u8 local_u8UartData=0;




while(1)
	{

	// Display Temp:  C LI:  % on screen
	 HLCD_voidGoToPos(ROW_ONE,1);
	 HLCD_voidSendString("Temperature:");
	 HLCD_voidGoToPos(ROW_ONE,15);
	 HLCD_voidSendString("C");
	 HLCD_voidGoToPos(ROW_TWO,1);
	 HLCD_voidSendString("Light:");
	 HLCD_voidGoToPos(ROW_TWO,10);
	 HLCD_voidSendString("%");

	// LM35 Temp Reading & display on LCD
	local_u16TempDigitalValue= MADC_u16GetDigitalValue(ADC4);
	local_u16TempValue =(local_u16TempDigitalValue * 50UL)/1024;
	HLCD_voidGoToPos(ROW_ONE,13);
	HLCD_voidDisplayNumber(local_u16TempValue);

	// LDR Light Intensity Readings & display on LCD
	local_u16LDRDigitalValue= MADC_u16GetDigitalValue(ADC5);
	local_u16LightIntensityValue =(local_u16LDRDigitalValue * 5000UL)/1024;
	local_u8LightPercent=(5000-local_u16LightIntensityValue)/50;
	HLCD_voidGoToPos(ROW_TWO,9);
	HLCD_voidSendString(" ");
	HLCD_voidGoToPos(ROW_TWO,7);
	HLCD_voidDisplayNumber(local_u8LightPercent);

	// PWM to LED Increase with decreasing light intensity
	local_u8PWMLED = 255-((255 *local_u8LightPercent)/100);
	 MTIMER0_voidSetOCRValue(local_u8PWMLED);

	 local_u8UartData = Uart_Receive();

	 if (local_u8UartData == ENTRY_MODE)
	 {
		 if(global_u8Authentication != Authenticated)
		 {
			 MDIO_voidSetPinValue(DIO_PORTB,PIN4,DIO_LOW);
			 MDIO_voidSetPinValue(DIO_PORTB,PIN4,DIO_HIGH);
		 }
		 else
		 {
			 Uart_DisplayString("Already Authenticated");
		 }
	 }
	 if (local_u8UartData == EXIT_MODE)
	 {
		 global_u8Authentication = NotAuthenticated;
		 Uart_DisplayString("HOME LOCKED");
	 }
	 if ((local_u8UartData == LED1_ON) && (global_u8Authentication == Authenticated))
	 {
		 HLED_voidTurnOn(DIO_PORTD,PIN6);
		 Uart_DisplayString("LED ON");
	 }
	 if ((local_u8UartData == LED1_OFF) && (global_u8Authentication == Authenticated))
	 {
		 HLED_voidTurnOff(DIO_PORTD,PIN6);
		 Uart_DisplayString("LED OFF");
	 }
	 if ((local_u8UartData == SERVO_MOTOR_CLK) && (global_u8Authentication == Authenticated))
	 {
		 Rotate_voidMotorClk();
		 Uart_DisplayString("Motor Revolved CLK");
	 }
	 if ((local_u8UartData == SERVO_MOTOR_ANTICLK) && (global_u8Authentication == Authenticated))
	 {
		 Rotate_voidMotorAntiClk();
		 Uart_DisplayString("Motor Revolved AntiCLK");
	 }
	}
		_delay_ms(500);
}

void Entry_voidMode(void)
{
	static u8 local_u8Trial=0;
	u8 local_u8status=0;
	//KEYPAD Pressed key
	u8 local_u8NumberPressed=0;
	Uart_DisplayString("Enter Password");
	HLCD_voidClearDisplay();
	HLCD_voidGoToPos(ROW_ONE,1);
	HLCD_voidSendString("Enter Password:");
	HLCD_voidGoToPos(ROW_TWO,1);

	while(1)
	{
		do {local_u8NumberPressed= Uart_Receive();}
		while (local_u8NumberPressed==255);
		 Uart_Transmit(local_u8NumberPressed);
		HLCD_voidSendString("*");
		 local_u8NumberPressed= local_u8NumberPressed-48;
		 local_u8status=Check_u8Password(local_u8NumberPressed);
			 if(local_u8status==Correct_Password)
			 {
				 Uart_DisplayString("Correct Password");
				 HLCD_voidClearDisplay();
				 HLCD_voidGoToPos(ROW_TWO,1);
				 HLCD_voidSendString("Welcome HOME!");
				 Uart_DisplayString("Welcome HOME!");
				 Unlock_voidDoor();
				 global_u8Authentication = Authenticated;
				 local_u8Trial=0;
				 HLCD_voidClearDisplay();

				 break;
			 }
			 else if(local_u8status==INCorrect_Password)
			 {
				 local_u8Trial++;
				 if(local_u8Trial<3)
				 {
				 Uart_DisplayString("Wrong Password");
				 Uart_DisplayString("Please ReEnter");
				 Entry_voidMode();
				 break;
				 }
				 else
				 {
				 Lock_voidDoor();
				 break;
				 }
			 }


	}

}
// Function to check for Password after it is Fully Entered
u8 Check_u8Password(u8 A_u8NumberPressed)
{
	u8 local_u8status=0;
	static u8 local_u8Counter=0;
	static u8 PassArr[4];
	PassArr[local_u8Counter]=A_u8NumberPressed;
	local_u8Counter++;
	if(local_u8Counter ==4)
	{
		 u16 local_u16Password =0;
		    for(u8 z=0; z<4; z++)
		    {
		    	local_u16Password= local_u16Password *10 +PassArr[z];
		    }

		    switch (local_u16Password)
		    {
		    case ID_1_PASSWORD  :
		    case ID_2_PASSWORD  :
		    case ID_3_PASSWORD  :
		    case ID_4_PASSWORD  :
		    case ID_5_PASSWORD  :
		    case ID_6_PASSWORD  :
		    case ID_7_PASSWORD  :
		    case ID_8_PASSWORD  :
		    case ID_9_PASSWORD  :
		    case ID_10_PASSWORD : local_u8status=Correct_Password;break;
		    default: 			  local_u8status=INCorrect_Password;break;
		    }


		local_u8Counter=0;
	}

	return local_u8status;
}


void Rotate_voidMotorAntiClk(void)
{
	u8 local_u8Angle=0;
	global_u8PositionIndex--;
	if (global_u8PositionIndex <=6 )
	{
		local_u8Angle= 30*global_u8PositionIndex;
		HSERVO_voidSetAngle(local_u8Angle);
	}
	else
	{
		global_u8PositionIndex=0;
	}

}
void Rotate_voidMotorClk(void)
{
	u8 local_u8Angle=0;
	global_u8PositionIndex++;
	if (global_u8PositionIndex <=6 )
	{
		local_u8Angle= 30*global_u8PositionIndex;
		HSERVO_voidSetAngle(local_u8Angle);
	}
	else
	{
		global_u8PositionIndex=6;
	}

}


void Unlock_voidDoor (void)
{
	HSTEPPER_voidSetPosition(90);
}

void Lock_voidDoor (void)
{
	u8 local_u8AlarmSec=0;
	while(1)
	{
	HLED_voidToggleLed(DIO_PORTB,PIN1);
	MDIO_voidSetPinValue(DIO_PORTB,PIN0,DIO_HIGH);
	_delay_ms(250);
	HLED_voidToggleLed(DIO_PORTB,PIN1);
	_delay_ms(250);
	HLED_voidToggleLed(DIO_PORTB,PIN1);
	MDIO_voidSetPinValue(DIO_PORTB,PIN0,DIO_LOW);
	_delay_ms(250);
	HLED_voidToggleLed(DIO_PORTB,PIN1);
	_delay_ms(250);
	local_u8AlarmSec++;
	if(local_u8AlarmSec == 5)
	{
		break;
	}

	}
}


void HSERVO_voidSetAngle (u8 A_u8Angle)
{
	if (A_u8Angle <= 180)
	{
		u16 local_u16OCRValue = (((A_u8Angle*2000UL))/180) + 500;
		MTIMER1_voidSetOCR1AValue(local_u16OCRValue);
		_delay_ms (200);
	}
}

