/******************************************************************************
 *
 * Module: CLCD
 *
 * File Name: CLCD_prv.h
 *
 * Description: private header file for the CLCD driver
 *
 * Author: Mohammed Atef
 *
 *******************************************************************************/

#ifndef CLCD_PRV_H_
#define CLCD_PRV_H_


#define FOUR_BIT       1
#define EIGHT_BIT      2

#define RW_PIN_DIO_CONNECTED  1
#define RW_PIN_GND_CONNECTED  2



static void CLCD_voidSendDataOnHalfPort(uint8 Copy_u8Data);
static void CLCD_voidSendEnablePulse(void);


#endif /* CLCD_PRV_H_ */
