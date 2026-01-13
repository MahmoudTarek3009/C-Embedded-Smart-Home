/*
 * DIO_Interface.h
 *
 *  Created on: Jan 28, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_MCAL_DIO_DIO_INTERFACE_H_
#define INCLUDE_MCAL_DIO_DIO_INTERFACE_H_

#define DIO_PORTA 0
#define DIO_PORTB 1
#define DIO_PORTC 2
#define DIO_PORTD 3

#define PIN0      0
#define PIN1      1
#define PIN2      2
#define PIN3      3
#define PIN4      4
#define PIN5      5
#define PIN6      6
#define PIN7      7

#define DIO_OUTPUT		1
#define DIO_INPUT		0

#define DIO_HIGH 		 1
#define DIO_LOW 		 0


#define DIO_PULLUP 		1
#define DIO_FLOATING	0



void MDIO_voidInit(void);


/******************************************************************************/
/* Function: MDIO_voidSetPinDirection                        				  */
/* I/P Parameters: A_u8Port,  A_u8Pin, A_u8Direction			          	  */
/* Returns:N/A				                                				  */
/* Desc:This Function Sets the direction of a given pin				       	  */
/******************************************************************************/
/* Options																	  */
/******************************************************************************/
/* A_u8Port     : DIO_PORTA - DIO_PORTB - DIO_PORTC - DIO_PORTD 			  */
/* A_u8Pin      : PIN0 ... PIN7       			                          	  */
/* A_u8Direction: DIO_INPUT - DIO_OUTPUT                        			  */
/******************************************************************************/
void MDIO_voidSetPinDirection (const u8 A_u8Port, const u8 A_u8Pin, const u8 A_u8Direction);
void MDIO_voidSetPinValue     (const u8 A_u8Port, const u8 A_u8Pin, const u8 A_u8Value);

u8 MDIO_u8GetPinValue(const u8 A_u8Port, const u8 A_u8Pin);

void MDIO_voidSetPortDirection (const u8 A_u8Port, const u8 A_u8Direction);
void MDIO_voidSetPortValue (const u8 A_u8Port, const u8 A_u8Value);
void MDIO_voidTogglePin (const u8 A_u8Port, const u8 A_u8Pin);
u8 MDIO_u8GetPortValue (const u8 A_u8Port);

#endif /* INCLUDE_MCAL_DIO_DIO_INTERFACE_H_ */
