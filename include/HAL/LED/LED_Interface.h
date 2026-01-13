/*
 * LED_Interface.h
 *
 *  Created on: Jan 28, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_HAL_LED_LED_INTERFACE_H_
#define INCLUDE_HAL_LED_LED_INTERFACE_H_

#define LED_ON  1
#define LED_OFF 0

void HLED_voidTurnOn(const u8 A_u8PortID, const u8 A_u8PinID);
void HLED_voidTurnOff(const u8 A_u8PortID, const u8 A_u8PinID);
void HLED_voidSetLedStatus(const u8 A_u8PortID, const u8 A_u8PinID, const u8 A_u8LedStatus);
void HLED_voidToggleLed(const u8 A_u8PortID, const u8 A_u8PinID);


#endif /* INCLUDE_HAL_LED_LED_INTERFACE_H_ */
