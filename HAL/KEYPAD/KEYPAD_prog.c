/*
 * KEYPAD_prog.c
 *
 *  Created on: Aug 14, 2024
 *      Author: M7D
 */



#include "../KEYPAD/KEYPAD_interface.h"


uint8 keypad_buttons[KEYPAD_ROWS][KEYPAD_COLUMNS] = {{'7','8','9','/'},
													  {'4','5','6','*'},
													  {'1','2','3','-'},
													  {'C','0','=','+'}};

uint8 keypad_uint8buttons[KEYPAD_ROWS][KEYPAD_COLUMNS] = {{7,8,9,'/'},
														  {4,5,6,'*'},
														  {1,2,3,'-'},
														  {'C',0,'=','+'}};

uint8 KEYPAD_U8INIT(const keypad_t * keypad_cfg){
	for(uint8 c_count=0; c_count<KEYPAD_COLUMNS;c_count++){

		DIO_u8Set_Pin_Direction(keypad_cfg->column_pins[c_count],keypad_cfg->column_ports[c_count],PIN_OUTPUT);
		DIO_u8Set_Pin_Value(keypad_cfg->column_pins[c_count],keypad_cfg->column_ports[c_count],PIN_HIGH);

	}
	for(uint8 row_count=0; row_count<KEYPAD_ROWS; row_count++){

		DIO_u8Set_Pin_Direction(keypad_cfg->row_pins[row_count],keypad_cfg->row_ports[row_count],PIN_INPUT);
		DIO_u8Set_Pin_Value(keypad_cfg->row_pins[row_count],keypad_cfg->row_ports[row_count],PIN_PULL_UP);

	}


}

uint16 KEYPAD_u16ReadBtn(const keypad_t *keypad_cfg, uint8 *copy_u8button) {
	*copy_u8button = 0xff;
	uint8 local_u8BtnIntegerVal = 0xff;

	for (uint8 c_count = 0; c_count < KEYPAD_COLUMNS; c_count++) {

		DIO_u8Set_Pin_Value(keypad_cfg->column_pins[c_count],keypad_cfg->column_ports[c_count],PIN_LOW);

		for (uint8 row_count = 0; row_count < KEYPAD_ROWS; row_count++) {
			uint8 c_pin = 1;
			DIO_u8Read_Pin_Value(keypad_cfg->row_pins[row_count],keypad_cfg->row_ports[row_count],&c_pin);
			if (c_pin == 0) {
				*copy_u8button = keypad_buttons[row_count][c_count];
				 local_u8BtnIntegerVal =keypad_uint8buttons[row_count][c_count];
				break;

			}
		}
		DIO_u8Set_Pin_Value(keypad_cfg->column_pins[c_count],keypad_cfg->column_ports[c_count],PIN_HIGH);

	}

	return local_u8BtnIntegerVal;
}

