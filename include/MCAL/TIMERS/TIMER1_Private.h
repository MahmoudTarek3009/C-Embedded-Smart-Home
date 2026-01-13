/*
 * TIMER1_Private.h
 *
 *  Created on: Mar 25, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_MCAL_TIMERS_TIMER1_PRIVATE_H_
#define INCLUDE_MCAL_TIMERS_TIMER1_PRIVATE_H_



#define TCCR1A 		(*((volatile u8 *)0x4F))
#define TCCR1B		(*((volatile u8 *)0x4E))
#define TCNT1		(*((volatile u16 *)0x4C))
#define OCR1A 		(*((volatile u16 *)0x4A))
#define OCR1B 		(*((volatile u16 *)0x48))
#define ICR1 		(*((volatile u16 *)0x46))
#define TIMSK 		(*((volatile u8 *)0x59))
#define TIFR 		(*((volatile u8 *)0x58))


#endif /* INCLUDE_MCAL_TIMERS_TIMER1_PRIVATE_H_ */
