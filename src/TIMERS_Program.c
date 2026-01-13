/*
  * TIMERS_Program.c
 *
 *  Created on: Mar 18, 2023
 *      Author: mahmo
 */


// Built in Library
#include <util/delay.h>
// Library Layer
#include "../include/LIB/STD_TYPES.h"
#include "../include/LIB/BIT_MATH.h"
// MCAL
#include "../include/MCAL/TIMERS/TIMERS_Interface.h"
#include "../include/MCAL/TIMERS/TIMERS_Private.h"
#include "../include/MCAL/TIMERS/TIMERS_Cfg.h"
#include "../include/MCAL/TIMERS/TIMER1_Private.h"

#define F_CPU 8000000UL


#define NULL (void*)0
void (*Timer0_OVF_CALLBACK)(void)  =NULL;
void (*Timer0_CTC_CALLBACK)(void) =NULL;


void MTIMER0_voidInit (void)
{
//Normal Mode
#if TIMER0_MODE == NORMAL

	//Set Wave Generation Mode to Normal Mode
	CLR_BIT(TCCR0,3);
	CLR_BIT(TCCR0,6);

	//Turn On OVF Interrupt
	SET_BIT(TIMSK,0);
	CLR_BIT(TIMSK,1);
	// Start Timer
	TCCR0 &= 0b11111000;
	TCCR0 |= CLK_CFG;


// CTC Mode
#elif TIMER0_MODE == CTC
	// Set Wave Generation Mode to CTC Mode
	SET_BIT(TCCR0,3);
	CLR_BIT(TCCR0,6);

	// Turn On OVF Interrupt
	CLR_BIT(TIMSK,0);
	SET_BIT(TIMSK,1);

	// Set compare match init value--> must be CFG
	OCR0 = OCR0_VALUE;

	// Start Timer
	TCCR0 &= 0b11111000;
	TCCR0 |= CLK_CFG;

#elif TIMER0_MODE == PHASE_CORRECT
#elif TIMER0_MODE == PWM

	// Set Wave Generation Mode to fast PWM Mode
	SET_BIT(TCCR0,3);
	SET_BIT(TCCR0,6);

	// Turn off OVF & CTC Interrupt
	CLR_BIT(TIMSK,0);
	CLR_BIT(TIMSK,1);

	// Set compare match init value--> must be CFG
	OCR0 = OCR0_VALUE;

	// Start Timer and set OC0 PIN Cfg
	TCCR0 &= 0b11001000;
	TCCR0 |= (CLK_CFG	| (FAST_PWM_OC0_PIN_CFG <<4));

#endif

}

void MTIMER0_voidStopTimer (void)
{
	TCCR0 &= 0b11111000;
}


void MTIMER0_voidSetPreLoadValue (const u8 A_u8PreLoadValue)
{
	TCNT0 =	A_u8PreLoadValue;
}

void MTIMER0_voidSetOVFCallback (void (*ptrToFunc)(void))
{
	if (ptrToFunc != NULL)
	{
		Timer0_OVF_CALLBACK =ptrToFunc;
	}
}

void __vector_11 (void)	__attribute__((signal));
void __vector_11 (void)
{
	if(Timer0_OVF_CALLBACK != NULL)
	{
	Timer0_OVF_CALLBACK();
	}
}


/*************************************************************/
void MTIMER0_voidSetOCRValue (const u8 A_u8OCRValue)
{
	OCR0 = A_u8OCRValue;
}


void MTIMER0_voidSetCTCCallback (void (*ptrToFunc)(void))
{
	if (ptrToFunc != NULL)
	{
		Timer0_CTC_CALLBACK = ptrToFunc;
	}
}


void __vector_10 (void)	__attribute__((signal));
void __vector_10 (void)
{
	if(Timer0_CTC_CALLBACK != NULL)
	{
		Timer0_CTC_CALLBACK();
	}
}

/*************************************************************/
void MTIMER1_voidInit (void)
{
	// Select Timer 1 mode ---> 14
	CLR_BIT(TCCR1A,0);
	SET_BIT(TCCR1A,1);
	SET_BIT(TCCR1B,3);
	SET_BIT(TCCR1B,4);

	// select HW Action on OC1A --> Non-Inverting
	CLR_BIT(TCCR1A,6);
	SET_BIT(TCCR1A,7);
	// Set top value of ICR1
	ICR1= SIGNAL_LENGTH_ICR1;
	// Set Angle of Servo --> OCR1 Value
	OCR1A = INIT_OCR1A_VALUE;
	// Start Timer
	CLR_BIT(TCCR1B,2);
	SET_BIT(TCCR1B,1);
	CLR_BIT(TCCR1B,0);

}

void MTIMER1_voidSetOCR1AValue (u16 A_u16OCR1AValue)
{
	OCR1A = A_u16OCR1AValue;
}
