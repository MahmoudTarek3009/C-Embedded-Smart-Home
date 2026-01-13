/*
 * LCD_Cfg.h
 *
 *  Created on: Feb 3, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_HAL_LCD_LCD_CFG_H_
#define INCLUDE_HAL_LCD_LCD_CFG_H_

#define LCD_DATA_PORT       DIO_PORTC
//FOR RS & RW Pins
#define LCD_CONTROL_PORT    DIO_PORTA
//FOR E pin
#define LCD_CONTROL_PORT_E	DIO_PORTB

#define LCD_RS_PIN			PIN6
#define LCD_RW_PIN			PIN7
#define LCD_E_PIN			PIN7


/*** One line display---->0        Two line display--->1   */
#define LINE_DISPLAY   		1


/*** Set character font 5x7 dots--->0    Set character font 5x10 dots--->1  ***/
#define CHARACTER_FONT		0

/*** The display data remain in the DD-RAm when display is OFF by
   Setting--->1 				Erase--->0 */
#define DISPLAY_STATUS 1

// Cursor Display----> 1         Cursor Hide------> 0
#define CURSOR_DISPLAY 0

// Cursor Blink----> 1         Cursor Off blink------>0
#define CURSOR_BLINK 1

// Cursor Move direction	 To the Right--->1		To the Left--->0
#define CURSOR_MOVE_DIRECTION 1

// display character shift to LEFT----> 1    Display doesnot shift----> 0
#define DISPLAY_SHIFT_MOVE  0

#endif /* INCLUDE_HAL_LCD_LCD_CFG_H_ */
