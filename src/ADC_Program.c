/*
 * ADC_Program.c
 *
 *  Created on: Mar 8, 2023
 *      Author: mahmo
 */


#include "../include/LIB/STD_TYPES.h"
#include "../include/LIB/BIT_MATH.h"

#include "../include/MCAL/ADC/ADC_Interface.h"
#include "../include/MCAL/ADC/ADC_Private.h"
#include "../include/MCAL/ADC/ADC_Cfg.h"

/****************************************/
/* 1-Select Vref = AVCC					*/
/* 2-Right Adjustment					*/
/* 3-Disable Auto Trigger				*/
/* 4-Select Prescalar CLK/64			*/
/* 5-Enable ADC							*/
/* **************************************/
void MADC_voidInit(void)
{

	//1-Select Vref = AVCC
	CLR_BIT(ADMUX,ADMUX_REFS1);
	SET_BIT(ADMUX,ADMUX_REFS0);

	//2-Right Adjustment
	CLR_BIT(ADMUX,ADMUX_ADLAR);

	//3-Disable Auto Trigger
	CLR_BIT(ADCSRA,ADCSRA_ADATE);

	//4-Select Prescalar CLK/64

	SET_BIT(ADCSRA,ADCSRA_ADPS2);
	SET_BIT(ADCSRA,ADCSRA_ADPS1);
	CLR_BIT(ADCSRA,ADCSRA_ADPS0);

	//5-Enable ADC

	SET_BIT(ADCSRA,ADCSRA_ADEN);

}


/****************************************/
/* 1-I/P Validation						*/
/* 2-Select Channel						*/
/* 3-Start Conversion					*/
/* 4-Polling On Complete Flag			*/
/* 5-Clear INT Flag						*/
/* 6- Read Conversion Value				*/
/* 7- Return Conversion Value			*/
/* **************************************/
u16 MADC_u16GetDigitalValue (const u8 A_u8Channel)
{
	u16 local_u16DigitalValue =0;

	//1-I/P Validation
	if(A_u8Channel <32)
	{
		//2-Select Channel
		ADMUX &= ADC_CHANNEL_MASK;
		ADMUX |= A_u8Channel;

		//3-Start Conversion
		SET_BIT(ADCSRA,ADCSRA_ADSC);

		//4-Polling On Complete Flag
		while(GET_BIT(ADCSRA,ADCSRA_ADIF));

		//5-Clear INT Flag
		SET_BIT(ADCSRA,ADCSRA_ADIF);

		//6- Read Conversion Value
		local_u16DigitalValue =ADCLH;

	}

	//7- Return Conversion Value
	return local_u16DigitalValue;
}
