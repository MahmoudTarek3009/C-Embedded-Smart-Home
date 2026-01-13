/*
 * EXTI_Interface.h
 *
 *  Created on: Mar 3, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_MCAL_EXTI_EXTI_INTERFACE_H_
#define INCLUDE_MCAL_EXTI_EXTI_INTERFACE_H_



#define EXTI0 0
#define EXTI1 1
#define EXTI2 2

#define LOW_LEVEL 		0
#define LOGICAL_CHANGE 	1
#define FALLING_EDGE 	2
#define RISING_EDGE 	3


void MEXTI_voidSetCfg (const u8 A_u8EXTI, const u8 A_u8SenseControl);
void MEXTI_voidEnableINT (const u8 A_u8EXTI);
void MEXTI_voidDisableINT (const u8 A_u8EXTI);
void MEXTI_voidClearFlag (const u8 A_u8EXTI);
void MEXI_voidSetCallBack (const u8 A_u8EXTI, void (*ptrToFunc)(void));
#endif /* INCLUDE_MCAL_EXTI_EXTI_INTERFACE_H_ */
