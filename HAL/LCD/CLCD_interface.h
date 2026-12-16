/******************************************************************************
 *
 * Module: CLCD
 *
 * File Name: CLCD_interface.h
 *
 * Description: Header file for the CLCD driver
 *
 * Author: Mohammed Atef
 *
 *******************************************************************************/

#ifndef HAL_LCD_CLCD_INTERFACE_H_
#define HAL_LCD_CLCD_INTERFACE_H_

/*********************************Includes section*****************************************/
#include <util/delay.h>
#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"
#include "../../MCAL/DIO/DIO_interface.h"

/***************************Macros definition section***************************************/


/***********************Macro function definition section**********************************/


/************************Data types declaration section**************************************/



/*************************Functions declaration section***************************************/
void CLCD_voidSendCommand(uint8 Copy_u8Command);
void CLCD_voidSendData(uint8 Copy_u8Data);
void CLCD_voidSendString(const char*string);
void CLCD_voidSendNumbers(sint32 number);
void CLCD_voidSendSpecialCharacter(const uint8 *copy_pu8pattern,uint8 copy_u8LocalLocationNum);
void CLCD_voidGoToXY(uint8 copy_u8LocalX,uint8 copy_u8LocalY);
void CLCD_voidInit(void);

#endif /* HAL_LCD_CLCD_INTERFACE_H_ */
