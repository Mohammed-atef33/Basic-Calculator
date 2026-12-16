/*
 * KEYPAD_interface.h
 *
 *  Created on: Aug 14, 2024
 *      Author: M7D
 */

#ifndef HAL_KEYPAD_KEYPAD_INTERFACE_H_
#define HAL_KEYPAD_KEYPAD_INTERFACE_H_



/*********************************Includes section*****************************************/

#include "../../MCAL/DIO/DIO_interface.h"


/***************************Macros definition section***************************************/


/***********************Macro function definition section**********************************/

#define KEYPAD_ROWS     4
#define KEYPAD_COLUMNS  4




/************************Data types declaration section**************************************/

typedef struct{

	uint8 row_pins[KEYPAD_ROWS];
	uint8 row_ports[KEYPAD_ROWS];
	uint8 column_pins[KEYPAD_COLUMNS];
	uint8 column_ports[KEYPAD_COLUMNS];

}keypad_t;




/*************************Functions declaration section***************************************/

uint8 KEYPAD_U8INIT(const keypad_t * keypad_cfg);
uint16 KEYPAD_u16ReadBtn(const keypad_t * keypad_cfg, uint8 *copy_u8button);

#endif /* HAL_KEYPAD_KEYPAD_INTERFACE_H_ */
