/*
 * LED_Program.c

 *
 *  Created on: Jan 28, 2023
 *      Author: mahmo
 */

// Built in Library
#include <util/delay.h>

// Library Layer
#include "../include/LIB/STD_TYPES.h"
#include "../include/LIB/BIT_MATH.h"
//MCAL
#include "../include/MCAL/DIO/DIO_Interface.h"
//LED
#include "../include/HAL/LED/LED_Interface.h"
#include "../include/HAL/LED/LED_Private.h"
#include "../include/HAL/LED/LED_Cfg.h"



void HLED_voidTurnOn(const u8 A_u8PortID, const u8 A_u8PinID){
	 MDIO_voidSetPinDirection (A_u8PortID,A_u8PinID,DIO_OUTPUT);
	 MDIO_voidSetPinValue     (A_u8PortID,A_u8PinID,LED_ON);
}

void HLED_voidTurnOff(const u8 A_u8PortID, const u8 A_u8PinID){
	 MDIO_voidSetPinDirection (A_u8PortID,A_u8PinID,DIO_OUTPUT);
	 MDIO_voidSetPinValue     (A_u8PortID,A_u8PinID,LED_OFF);
}

void HLED_voidSetLedStatus(const u8 A_u8PortID, const u8 A_u8PinID, const u8 A_u8LedStatus){
	MDIO_voidSetPinValue     (A_u8PortID,A_u8PinID,A_u8LedStatus);
}

void HLED_voidToggleLed(const u8 A_u8PortID, const u8 A_u8PinID){
	MDIO_voidTogglePin (A_u8PortID, A_u8PinID);
}
