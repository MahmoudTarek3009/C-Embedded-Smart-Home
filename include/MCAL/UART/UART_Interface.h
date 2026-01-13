/*
 * UART_Interface.h
 *
 *  Created on: Jun 25, 2023
 *      Author: mahmo
 */

#ifndef INCLUDE_MCAL_UART_UART_INTERFACE_H_
#define INCLUDE_MCAL_UART_UART_INTERFACE_H_


#define UART_PARITY_DISABLED    0
#define UART_PARITY_ODD         1
#define UART_PARITY_EVEN        2



#define UART_DISBLED            0
#define UART_ENABLED            1

typedef enum {
    UART_INT_SOURCE_RX,
    UART_INT_SOURCE_TX,
    UART_INT_SOURCE_DATA_REG_EMPTY
} Uart_InterruptSourceType;

void Uart_Init                  (void);
void Uart_SetBaudRate           (u16 value);
void Uart_Transmit              (u8 data);
void Uart_DisplayString			(const char* str);
u8   Uart_Receive               (void);
void Uart_EnableNotification    (Uart_InterruptSourceType source);
void Uart_DisableNotification   (Uart_InterruptSourceType source);
void Uart_SetTransmitCallback   (void (*funcPtr) (void));
void Uart_SetDataEmptyCallback  (void (*funcPtr) (void));
void Uart_SetReceiveCallback    (void (*funcPtr) (u8));
void Uart_SendNumber            (s32 number);

#endif /* INCLUDE_MCAL_UART_UART_INTERFACE_H_ */
