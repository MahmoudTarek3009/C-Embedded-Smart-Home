/*
 * TIMERS_Cfg.h
 *
 *  Created on: Mar 18, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_MCAL_TIMERS_TIMERS_CFG_H_
#define INCLUDE_MCAL_TIMERS_TIMERS_CFG_H_


/*
 *	  	 NORMAL
 *		 PHASE_CORRECT,
 *		 CTC,
 *		 PWM
 */
#define TIMER0_MODE		PWM


/*
 	STOP_TIMER,
	NO_PRESCALER,
	PRESCALER_8,
	PRESCALER_64,
	PRESCALER_256,
	PRESCALER_1024,
	EXTERNAL_CLK_FALLING,
	EXTERNAL_CLK_RISING,
 */

#define CLK_CFG 	PRESCALER_8


#define OCR0_VALUE 200


/*
* 	NORMAL
	NON_INVERTING
	INVERTING
 */
#define FAST_PWM_OC0_PIN_CFG	NON_INVERTING


/*****************************************/
/*         For Timer1 					*/
/***************************************/

#define SIGNAL_LENGTH_ICR1		19999

#define INIT_OCR1A_VALUE		1500

#endif /* INCLUDE_MCAL_TIMERS_TIMERS_CFG_H_ */
