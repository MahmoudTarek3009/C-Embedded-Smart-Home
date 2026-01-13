/*
 * STEPPERMOTOR_Program.c
 *
 *  Created on: Feb 28, 2023
 *      Author: mahmo
 */

// Built in Library
#include <util/delay.h>
// Library Layer
#include "../include/LIB/STD_TYPES.h"
#include "../include/LIB/BIT_MATH.h"
// MCAL
#include "../include/MCAL/DIO/DIO_Interface.h"
// HAL
#include "../include/HAL/STEPPERMOTOR/STEPPERMOTOR_Interface.h"
#include "../include/HAL/STEPPERMOTOR/STEPPERMOTOR_Cfg.h"
#include "../include/HAL/STEPPERMOTOR/STEPPERMOTOR_Private.h"

#define F_CPU 8000000UL



void HSTEPPER_voidFullStepActivation ()
{
	//Step No. 1
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN1,DIO_LOW);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN2,DIO_HIGH);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN3,DIO_HIGH);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN4,DIO_HIGH);

	_delay_ms(STEPPER_ACTV_TIME);

	//Step No. 2
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN1,DIO_HIGH);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN2,DIO_LOW);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN3,DIO_HIGH);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN4,DIO_HIGH);

	_delay_ms(STEPPER_ACTV_TIME);

	//Step No. 3
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN1,DIO_HIGH);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN2,DIO_HIGH);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN3,DIO_LOW);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN4,DIO_HIGH);

	_delay_ms(STEPPER_ACTV_TIME);

	//Step No. 4
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN1,DIO_HIGH);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN2,DIO_HIGH);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN3,DIO_HIGH);
	MDIO_voidSetPinValue(STEPPER_PORT, STEPPER_PIN4,DIO_LOW);

	_delay_ms(STEPPER_ACTV_TIME);

}



void HSTEPPER_voidSetPosition (u16 A_u16Angle)
{
	u16 local_u16StepsNo = (((f32)A_u16Angle)/STEPPER_ANGLE_FULLSTEP);
	u16 local_u16Iteration = local_u16StepsNo/4;


	for (u16 i=0; i<local_u16Iteration ; i++)
	{
		HSTEPPER_voidFullStepActivation ();
	}
}
