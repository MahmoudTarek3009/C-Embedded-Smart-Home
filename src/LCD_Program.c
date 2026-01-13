/*
 * LCD_Program.c

 *
 *  Created on: Feb 3, 2023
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
#include "../include/HAL/LCD/LCD_Interface.h"
#include "../include/HAL/LCD/LCD_Private.h"
#include "../include/HAL/LCD/LCD_Cfg.h"

#define F_CPU 8000000UL


void HLCD_voidSendCommand (const u8 A_u8Command){
	// Set RS-->0     R/W--->0
	MDIO_voidSetPinValue(LCD_CONTROL_PORT, LCD_RS_PIN,RS_COMMAND);

	MDIO_voidSetPinValue(LCD_CONTROL_PORT, LCD_RW_PIN,RW_WRITE);

	// send command
	MDIO_voidSetPortValue(LCD_DATA_PORT,A_u8Command);

	// set pulse on E for 2msec

	MDIO_voidSetPinValue(LCD_CONTROL_PORT_E, LCD_E_PIN,E_HIGH);

	_delay_ms(E_DELAY);

	MDIO_voidSetPinValue(LCD_CONTROL_PORT_E, LCD_E_PIN,E_LOW);

}


void HLCD_voidSendData    (const u8 A_u8Data){
	// Set RS-->1     R/W--->0
	MDIO_voidSetPinValue(LCD_CONTROL_PORT, LCD_RS_PIN,RS_DATA);

	MDIO_voidSetPinValue(LCD_CONTROL_PORT, LCD_RW_PIN,RW_WRITE);

	// send Data
	MDIO_voidSetPortValue(LCD_DATA_PORT,A_u8Data);

	// set pulse on E for 2msec
	MDIO_voidSetPinValue(LCD_CONTROL_PORT_E, LCD_E_PIN,E_HIGH);

	_delay_ms(E_DELAY);

	MDIO_voidSetPinValue(LCD_CONTROL_PORT_E, LCD_E_PIN,E_LOW);
}


void HLCD_voidInit (void){

	// Wait for more than 30 ms
	_delay_ms(INIT_VDD_DELAY);

	//Function set

	HLCD_voidSendCommand (FUNCTION_SET);

	//Display delay wait more than 39us
	_delay_ms(1);

	//Display on/off Control
	HLCD_voidSendCommand (DISPLAY_CONTROL);

	//Display delay wait more than 39us
	_delay_ms(1);

	//Display Clear
	HLCD_voidSendCommand (DISPLAY_CLEAR);

	// Wait for more than 1.53 ms
	_delay_ms(E_DELAY);

	//Entry Mode set
	HLCD_voidSendCommand (ENTRY_MODE_SET);




}


void  HLCD_voidClearDisplay (void){

	//Display Clear
		HLCD_voidSendCommand (DISPLAY_CLEAR);

	// Wait for more than 1.53 ms
	_delay_ms(E_DELAY);
}


void HLCD_voidSendString (const u8 *A_pu8String){
	while (*A_pu8String != '\0')
	{

	HLCD_voidSendData(*A_pu8String++);

	}

}

void HLCD_voidGoToPos (const u8 A_u8RowNumber, const u8 A_u8ColNumber){
	if ((A_u8RowNumber<=2) && (A_u8ColNumber<=16))
	{
		switch (A_u8RowNumber)
			{
			case ROW_ONE: HLCD_voidSendCommand(LCD_ROW_1_ADDRESS + A_u8ColNumber); break;
			case ROW_TWO: HLCD_voidSendCommand(LCD_ROW_2_ADDRESS + A_u8ColNumber); break;
			}
	}
	else
	{
		//Nothing
	}

}

void HLCD_voidDisplayNumber (u32 A_u32Number){
	u32 local_u32Number = 1;
	  if (A_u32Number == 0)
	  {
		  HLCD_voidSendData('0');
	  }
	  else
	  {
		  while (A_u32Number != 0)
		  {
			  local_u32Number = ((local_u32Number*10)+(A_u32Number%10));
			  A_u32Number = A_u32Number / 10;
		  }
		  while (local_u32Number !=1)
		  {
			  HLCD_voidSendData((local_u32Number%10)+48);
			  local_u32Number = local_u32Number /10;
		  }
	  }

}

void HLCD_voidSendSpecialPattern (const u8 *A_pu8PatternArr,const u8 A_u8PatternNum,const u8 A_u8RowNumber, const u8 A_u8ColNumber ){
	// CGRAM Address --> 0 to 63  --> need 6 bits from bit 0 to bit 5
	u8 local_u8Counter ,local_u8CGRAMAddress = A_u8PatternNum * 8;
	SET_BIT(local_u8CGRAMAddress,6);
	// Send command to set CGRAM Address
	HLCD_voidSendCommand(local_u8CGRAMAddress);

	for (local_u8Counter=0; local_u8Counter < 8; local_u8Counter++)
	{
		// Send Byte from Pattern Array
		HLCD_voidSendData(A_pu8PatternArr[local_u8Counter]);
	}

	// Send Command to Set the DDRAM Address
	HLCD_voidGoToPos(A_u8RowNumber, A_u8ColNumber);
	// Display The required Pattern from CGRAM
	HLCD_voidSendData(A_u8PatternNum);
}

