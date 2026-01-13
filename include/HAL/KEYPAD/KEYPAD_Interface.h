/*
 * KEYPAD_Interface.h
 *
 *  Created on: Feb 24, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_HAL_KEYPAD_KEYPAD_INTERFACE_H_
#define INCLUDE_HAL_KEYPAD_KEYPAD_INTERFACE_H_



#define KEY_PRESSED 0
#define KEY_NOT_PRESSED 255

#define FLAG_RAISED_UP 1
#define FLAG_DOWN 0


u8 HKEYPAD_u8GETPressedKey (void);


#endif /* INCLUDE_HAL_KEYPAD_KEYPAD_INTERFACE_H_ */


