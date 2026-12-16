/*
 * main.c
 *
 *  Created on: 6 Dec 2026
 *      Author: PC
 */

#include "../MCAL/DIO/DIO_interface.h"
#include "../HAL/LCD/CLCD_interface.h"
#include "../HAL/KEYPAD/KEYPAD_interface.h"
#include "STACK_interface.h"



void AppInit();
void Calc_voidDivByZeroError(void);


/*Variable to read keypad data*/
uint8 btn = 0xff;

uint8 prevOperation = 0xff;

/*Variable to store integer value of btn*/
uint8 uint16btn = 0;

uint8 op1 = 0;
uint8 operation = '\0';
uint8 isOperand1Scanned = 0;
uint16 op2 = 0;
sint16 res =0;


/*Keypad buttons selection*/
keypad_t keypad1 = {
	.row_pins = {PIN4,PIN5,PIN6,PIN7},
	.column_pins = {PIN2,PIN3,PIN4,PIN5},
	.row_ports = {COPY_U8PORTB,COPY_U8PORTB,COPY_U8PORTB,COPY_U8PORTB},
	.column_ports = {COPY_U8PORTD,COPY_U8PORTD,COPY_U8PORTD,COPY_U8PORTD},
};


Stack_t OperationStack;


void main(void){


	AppInit();
	STACK_Init(&OperationStack);



	while(1){

		/*Wait until new button is pressed*/
		while(btn == 0xff)
		uint16btn = KEYPAD_u16ReadBtn(&keypad1, &btn);

		/*Check if new button pressed*/
		if(btn != 0xff ){
			/*Check if clear button pressed*/
			if(btn == 'C'){
				/*Restart operation*/
				op1 = 0;
				operation = '\0';
				prevOperation = 0xff;
				op2 = 0;
				res =0;

				/*Clear display*/
				CLCD_voidSendCommand(1);
				_delay_ms(200);
				/*return the button to initial state*/
				btn = 0xff;
			}
			else{
				/*display on CLCD*/
				CLCD_voidSendData(btn);

				if((btn != '*')&&(btn != '/')&&(btn != '-')&&(btn != '+')&&(btn != '=')){
					op1 = (op1 *10)  + uint16btn;
				}
				else if((btn == '-')||(btn == '+')||(btn == '*')||(btn == '/')){


					if(prevOperation == '*'){
						uint8 tempOperation =0;
						uint8 temp =0;
						/*Pop the prevOperation*/
						STACK_Pop(&OperationStack, &tempOperation);
						/*Pop the previous Operand to perform operation*/
						STACK_Pop(&OperationStack, &temp);
						/*Perform with current operand*/
						op1*= temp;

					}
					else if(prevOperation =='/'){
						uint8 tempOperation =0;
						uint8 temp =0;

						if(op1 == 0){                             /* the divisor is zero */
							Calc_voidDivByZeroError();
							btn = 0xff;
							continue;                             /* skip the pushes below */
						}

						/*Pop the prevOperation*/
						STACK_Pop(&OperationStack, &tempOperation);
						/*Pop the previous Operand to perform operation*/
						STACK_Pop(&OperationStack, &temp);
						/*Perform with current operand*/
						op1= temp/op1;
					}

					/*Push the constructed operand*/
					STACK_Push(&OperationStack, op1);
					/*Push the + or - operation*/
					STACK_Push(&OperationStack, btn);
					/*Make the operand zero to construct the next operand*/
					op1 = 0;
					/*Save the operation before the current operation*/
					prevOperation = btn;
				}

				else if(btn == '='){

					if(prevOperation == '*'){
						uint8 tempOperation =0;
						uint8 temp =0;
						/*Pop the prevOperation*/
						STACK_Pop(&OperationStack, &tempOperation);
						/*Pop the previous Operand to perform operation*/
						STACK_Pop(&OperationStack, &temp);
						/*Perform with current operand*/
						op1*= temp;
						/*Last operand*/
						STACK_Push(&OperationStack, op1);

					}
					else if(prevOperation =='/'){
						uint8 tempOperation =0;
						uint8 temp =0;

						if(op1 == 0){                             /* the divisor is zero */
							Calc_voidDivByZeroError();
							btn = 0xff;
							continue;                             /* skip the pushes below */
						}
						/*Pop the prevOperation*/
						STACK_Pop(&OperationStack, &tempOperation);
						/*Pop the previous Operand to perform operation*/
						STACK_Pop(&OperationStack, &temp);
						/*Perform with current operand*/
						temp/=op1 ;
						STACK_Push(&OperationStack, temp);
					}

					else{
						/*Last operand*/
						STACK_Push(&OperationStack, op1);
					}

					/*Display result*/
					CLCD_voidGoToXY(0,1);
					uint8 PlusOrMinus = 0;
					uint8 prevNumber = 0;

					while(!STACK_IsEmpty(&OperationStack)){

						/*STACK_Pop(&OperationStack, &Number);*/
						STACK_Pop(&OperationStack, &PlusOrMinus);
						if(PlusOrMinus == '+'){
							//STACK_Pop(&OperationStack, &Number);
							res += prevNumber;
							//prevNumber = Number;
						}
						else if(PlusOrMinus == '-'){
							//STACK_Pop(&OperationStack, &Number);
							res -= prevNumber;
							//prevNumber = Number;
						}
						else if((PlusOrMinus != '-')&&(PlusOrMinus != '+')){
							prevNumber = PlusOrMinus;

						}
						if(STACK_IsEmpty(&OperationStack)){
							res += prevNumber;
						}


					}

					CLCD_voidSendNumbers(res);
					op1 = 0;
					op2 = 0;
					res = 0;
					prevOperation = 0xff;
				}
				_delay_ms(200);
				/*return the button to initial state*/
				btn = 0xff;

			}

		}


	}
}


void AppInit(){
	/*Keypad pin initialization*/
	KEYPAD_U8INIT(&keypad1);
	/*LCD pins initialization*/
	DIO_u8Set_Port_Direction(COPY_U8PORTA, PORT_OUTPUT);
	CLCD_voidInit();

}


void Calc_voidDivByZeroError(void){
	CLCD_voidGoToXY(0, 1);
	CLCD_voidSendString("Error: div by 0 ");  /* 16 characters: also erases old text on line 2 */
	_delay_ms(1500);                          /* keep the message readable */
	CLCD_voidSendCommand(1);                  /* clear the display, as the 'C' key does */
	op1 = 0;
	op2 = 0;
	res = 0;
	operation = '\0';
	prevOperation = 0xff;
	STACK_Init(&OperationStack);
}



