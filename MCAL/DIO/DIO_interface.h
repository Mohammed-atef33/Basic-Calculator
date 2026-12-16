/*
 *
 * file : DIO_interface.h
 * author : Mohammed Atef
 *
 *  
 *
 *
 */

#ifndef DIO_INTERFACE_H
#define DIO_INTERFACE_H

#include "DIO_reg.h"
#include "../../LIB/STD_TYPES.h"


#define PIN0  0
#define PIN1  1
#define PIN2  2
#define PIN3  3
#define PIN4  4
#define PIN5  5
#define PIN6  6
#define PIN7  7

#define PIN_INPUT  0
#define PIN_OUTPUT 1

#define PIN_FLOATING  0
#define PIN_PULL_UP 1

#define PIN_HIGH  1
#define PIN_LOW   0

#define PORT_INPUT  0
#define PORT_OUTPUT 0xff

#define PORT_HIGH  0xff
#define PORT_LOW   0x00


#define COPY_U8PORTA   0
#define COPY_U8PORTB   1
#define COPY_U8PORTC   2
#define COPY_U8PORTD   3



uint8 DIO_u8Set_Pin_Direction(uint8 copy_u8Pin, uint8 copy_u8Port, uint8 copy_u8Direction);
uint8 DIO_u8Set_Pin_Value(uint8 copy_u8Pin, uint8 copy_u8Port, uint8 copy_u8Value);
uint8 DIO_u8Read_Pin_Value(uint8 copy_u8Pin, uint8 copy_u8Port, uint8* copy_u8Value);
uint8 DIO_u8Toggle_Pin_Value(uint8 copy_u8Pin, uint8 copy_u8Port);

uint8 DIO_u8Set_Port_Direction(uint8 copy_u8Port, uint8 copy_u8Direction);
uint8 DIO_u8Set_Port_value(uint8 copy_u8Port, uint8 copy_u8Value);
 



#endif
