/*
 * KEYPAD_Cfg.h
 *
 *  Created on: Feb 24, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_HAL_KEYPAD_KEYPAD_CFG_H_
#define INCLUDE_HAL_KEYPAD_KEYPAD_CFG_H_

#define ROW_NO 4
#define COL_NO 3

//SET as Output High
#define KEYPAD_ROW_PORT 	DIO_PORTA
//SET as INPUT PULL-UP
#define KEYPAD_COL_PORT		DIO_PORTB

#define KEYPADS_KEYS {	{'1', '2', '3'}, \
						{'4', '5', '6'}, \
						{'7', '8', '9'}, \
						{'*', '0', '#'}  };

#define ROW0	PIN0
#define ROW1	PIN1
#define ROW2	PIN2
#define ROW3	PIN3

#define COL0	PIN5
#define COL1	PIN6
#define COL2	PIN7


#define KEYPAD_ROWS {ROW0,ROW1,ROW2,ROW3}
#define KEYPAD_COLS {COL0,COL1,COL2}



#define DEBOUNCING_DELAY 30



#endif /* INCLUDE_HAL_KEYPAD_KEYPAD_CFG_H_ */
