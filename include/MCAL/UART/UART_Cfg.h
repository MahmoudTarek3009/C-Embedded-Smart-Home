/*
 * UART_Cfg.h
 *
 *  Created on: Jun 25, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_MCAL_UART_UART_CFG_H_
#define INCLUDE_MCAL_UART_UART_CFG_H_

#define UART_RX_PORT_PIN	DIO_PORTD,PIN0
#define UART_TX_PORT_PIN	DIO_PORTD,PIN1



/********************* USER CONFIGURATIONS *********************/

#define UART_RX_STATE       UART_ENABLED
#define UART_TX_STATE       UART_ENABLED
#define UART_FREQ_OSC       8000000UL
#define UART_BAUDRATE       9600UL
#define UART_CHAR_SIZE      8
#define UART_STOP_BITS      1
#define UART_PARITY_BIT     UART_PARITY_DISABLED


#endif /* INCLUDE_MCAL_UART_UART_CFG_H_ */
