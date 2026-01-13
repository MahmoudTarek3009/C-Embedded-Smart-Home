/*
 * LCD_Interface.h
 *
 *  Created on: Feb 3, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_HAL_LCD_LCD_INTERFACE_H_
#define INCLUDE_HAL_LCD_LCD_INTERFACE_H_

#define RS_COMMAND  0
#define RS_DATA		1

#define RW_READ		1
#define RW_WRITE	0

#define E_HIGH		1
#define E_LOW 		0

#define ROW_ONE		1
#define ROW_TWO		2





void HLCD_voidSendCommand (const u8 A_u8Command);
void HLCD_voidSendData    (const u8 A_u8Data);
void HLCD_voidInit (void);
void  HLCD_voidClearDisplay (void);

void HLCD_voidSendString (const u8 *A_pu8String);
void HLCD_voidGoToPos (const u8 A_u8RowNumber, const u8 A_u8ColNumber);
void HLCD_voidDisplayNumber (u32 A_u32Number);
void HLCD_voidSendSpecialPattern (const u8 *A_pu8PatternArr,const u8 A_u8PatternNum,const u8 A_u8RowNumber, const u8 A_u8ColNumber );

#endif /* INCLUDE_HAL_LCD_LCD_INTERFACE_H_ */
