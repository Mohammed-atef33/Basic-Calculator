/******************************************************************************
 *
 * Module: CLCD
 *
 * File Name: CLCD_prog.c
 *
 * Description: Source file for the CLCD driver
 *
 * Author: Mohammed Atef
 *
 *******************************************************************************/

#include "../LCD/CLCD_cfg.h"
#include "../LCD/CLCD_interface.h"
#include "../LCD/CLCD_prv.h"

static void CLCD_voidSendEnablePulse(void){
	DIO_u8Set_Pin_Value(CLCD_EN_PIN,CLCD_CTRL_PORT,PIN_HIGH);
	_delay_ms(2);
	DIO_u8Set_Pin_Value(CLCD_EN_PIN,CLCD_CTRL_PORT,PIN_LOW);
}

static void CLCD_voidSendDataOnHalfPort(uint8 Copy_u8Data){
	DIO_u8Set_Pin_Value(CLCD_DATA_PIN4,CLCD_DATA_PORT,READ_BIT(Copy_u8Data,0));
	DIO_u8Set_Pin_Value(CLCD_DATA_PIN5,CLCD_DATA_PORT,READ_BIT(Copy_u8Data,1));
	DIO_u8Set_Pin_Value(CLCD_DATA_PIN6,CLCD_DATA_PORT,READ_BIT(Copy_u8Data,2));
	DIO_u8Set_Pin_Value(CLCD_DATA_PIN7,CLCD_DATA_PORT,READ_BIT(Copy_u8Data,3));
}

void CLCD_voidSendCommand(uint8 Copy_u8Command){


	/*Set RS pin to low send command option in the LCD*/
	 DIO_u8Set_Pin_Value(CLCD_RS_PIN,CLCD_CTRL_PORT,PIN_LOW);

	/*Set RW pin to low write on the LCD*/
	 DIO_u8Set_Pin_Value(CLCD_RW_PIN,CLCD_CTRL_PORT,PIN_LOW);

#if  CLCD_MODE == EIGHT_BIT
	/*Send command on data pins*/
	DIO_u8Set_Port_value(CLCD_DATA_PORT,Copy_u8Command);

	/*Send enable pulse on the enable pin*/
	CLCD_voidSendEnablePulse();

#elif CLCD_MODE == FOUR_BIT
	/*Send the first 4 bits from the command*/
	CLCD_voidSendDataOnHalfPort(Copy_u8Command>>4);
	/*Send enable pulse on the enable pin*/
	CLCD_voidSendEnablePulse();
	/*Send the last 4 bits from the command*/
	CLCD_voidSendDataOnHalfPort(Copy_u8Command);
	/*Send enable pulse on the enable pin*/
	CLCD_voidSendEnablePulse();
#endif

}


void CLCD_voidSendData(uint8 Copy_u8Data){

    /*Set RS pin to high send data option in the LCD*/
	 DIO_u8Set_Pin_Value(CLCD_RS_PIN,CLCD_CTRL_PORT,PIN_HIGH);

	/*Set RW pin to high write on the LCD*/
	 DIO_u8Set_Pin_Value(CLCD_RW_PIN,CLCD_CTRL_PORT,PIN_LOW);

#if  CLCD_MODE == EIGHT_BIT
	/*Send data on data pins*/
	DIO_u8Set_Port_value(CLCD_DATA_PORT,Copy_u8Data);

	/*Send enable pulse on the enable pin*/
	static void CLCD_voidSendEnablePulse();

#elif CLCD_MODE == FOUR_BIT
	/*Send the first 4 bits from the command*/
	CLCD_voidSendDataOnHalfPort(Copy_u8Data>>4);
	/*Send enable pulse on the enable pin*/
	CLCD_voidSendEnablePulse();
	/*Send the last 4 bits from the command*/
	CLCD_voidSendDataOnHalfPort(Copy_u8Data);
	/*Send enable pulse on the enable pin*/
	CLCD_voidSendEnablePulse();
#endif

}

void CLCD_voidSendString(const char*string){

	/*copy the address of the first character*/
	char*ch= string;

	/*send each character separately till the end of string*/
	while(*ch!= '\0'){
		CLCD_voidSendData(*ch);
		ch++;
	}
}

void CLCD_voidSendNumbers(sint32 num){

	/*convert the multi-digit int to string to get the ASCII code for each digit*/
	char str [12];
	snprintf(str, sizeof(str), "%ld", num);

	/*Send the string*/
	CLCD_voidSendString(str);
}

void CLCD_voidGoToXY(uint8 copy_u8X,uint8 copy_u8Y){

	//DDRAM memory address to write on specific location
	uint8 u8LocalAddress =0;

	if(copy_u8Y == 0){
		u8LocalAddress = copy_u8X;
	}
	else if(copy_u8Y == 1){
		u8LocalAddress = copy_u8X+(0x40);
	}
	else{
		//return error state
	}
	CLCD_voidSendCommand(SET_BIT(u8LocalAddress,7));
}

void CLCD_voidSendSpecialCharacter(const uint8 *copy_pu8pattern,uint8 copy_u8LocalLocationNum){

	uint8 u8LocalCGRAMAddress =  copy_u8LocalLocationNum*8;

	/*Set bit 6 for CGRAM address*/
	SET_BIT(u8LocalCGRAMAddress,6);

	/*Send the CGRAM address to the LCD to write at it*/
	CLCD_voidSendCommand(u8LocalCGRAMAddress);

	/*send the special character pattern inside the CGRAM memory*/
	for(uint8 u8LocalCounter=0; u8LocalCounter<8; u8LocalCounter++){
		CLCD_voidSendData(copy_pu8pattern[u8LocalCounter]);
	}

	/*go back to the DDRAM to display data on the LCD*/
	CLCD_voidGoToXY(0,0);

	/*Display the character*/
	CLCD_voidSendData(copy_u8LocalLocationNum);

}


void CLCD_voidInit(void){

	/*wait for more than 30ms after power on*/
	_delay_ms(40);
#if  CLCD_MODE == EIGHT_BIT
	/*Function set command: 2 lines font size= 5x7 */
	CLCD_voidSendCommand(0b00111000);
#elif  CLCD_MODE == FOUR_BIT
	CLCD_voidSendDataOnHalfPort(0b0010);
	CLCD_voidSendEnablePulse();
	CLCD_voidSendDataOnHalfPort(0b0010);
	CLCD_voidSendEnablePulse();
	CLCD_voidSendDataOnHalfPort(0b1000);
	CLCD_voidSendEnablePulse();
#endif

	/*Display ON/OFF control display:on, cursor:off, blink cursor:off*/
	CLCD_voidSendCommand(0b00001100);

	/*Clear Display*/
	CLCD_voidSendCommand(1);
}


