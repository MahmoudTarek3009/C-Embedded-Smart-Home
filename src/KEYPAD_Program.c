/*
 * KEYPAD_Program.c
 *
 *  Created on: Feb 24, 2023
 *      Author: mahmo
 */


//Standard library
#include <util/delay.h>
// Library Layer
#include "../include/LIB/STD_TYPES.h"
#include "../include/LIB/BIT_MATH.h"
// MCAL
#include "../include/MCAL/DIO/DIO_Interface.h"

// HAL
#include "../include/HAL/KEYPAD/KEYPAD_Interface.h"
#include "../include/HAL/KEYPAD/KEYPAD_Private.h"
#include "../include/HAL/KEYPAD/KEYPAD_Cfg.h"


#define F_CPU 8000000UL


u8 global_u8ArrKeypadValues [ROW_NO][COL_NO]= KEYPADS_KEYS ;

u8 global_u8ArrRows [ROW_NO]=KEYPAD_ROWS;
u8 global_u8ArrCols [COL_NO]=KEYPAD_COLS;



u8 HKEYPAD_u8GETPressedKey (void){
	u8 local_u8RowCounter , local_u8ColCounter ,local_u8KeyValue= KEY_NOT_PRESSED,
		local_u8PinValue, local_u8Flag = FLAG_DOWN;

	for (local_u8RowCounter=0; local_u8RowCounter<ROW_NO ; local_u8RowCounter++){

		MDIO_voidSetPinValue(KEYPAD_ROW_PORT,global_u8ArrRows [local_u8RowCounter],DIO_LOW);

		for (local_u8ColCounter=0; local_u8ColCounter<COL_NO; local_u8ColCounter++){

			local_u8PinValue= MDIO_u8GetPinValue(KEYPAD_COL_PORT,global_u8ArrCols[local_u8ColCounter]);

			if (local_u8PinValue==KEY_PRESSED)
			{
				_delay_ms(DEBOUNCING_DELAY);
				while(local_u8PinValue==KEY_PRESSED)
				{
					local_u8PinValue= MDIO_u8GetPinValue(KEYPAD_COL_PORT,global_u8ArrCols[local_u8ColCounter]);
				}
				local_u8KeyValue= global_u8ArrKeypadValues[local_u8RowCounter][local_u8ColCounter];
				local_u8Flag= FLAG_RAISED_UP;
				break;
			}

			}
		MDIO_voidSetPinValue(KEYPAD_ROW_PORT,global_u8ArrRows [local_u8RowCounter],DIO_HIGH);
			if (local_u8Flag==FLAG_RAISED_UP)
			{
			break;
			}


}

		return local_u8KeyValue;
}
