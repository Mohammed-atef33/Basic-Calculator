#ifndef HAL_LCD_CLCD_CFG_H_
#define HAL_LCD_CLCD_CFG_H_



/*configure the CLCD sending mode 1- FOUR_BIT
*                                 2- EIGHT_BIT
**/
#define CLCD_MODE           FOUR_BIT

/*configure the CLCD RW pin connection 1- RW_PIN_DIO_CONNECTED
*                                      2- RW_GND_DIO_CONNECTED
**/
#define CLCD_RW_CONNECTION           RW_PIN_GND_CONNECTED


#if  CLCD_MODE == FOUR_BIT

#define CLCD_DATA_PORT      COPY_U8PORTA
#define CLCD_DATA_PIN4		PIN3
#define CLCD_DATA_PIN5 		PIN4
#define CLCD_DATA_PIN6		PIN5
#define CLCD_DATA_PIN7		PIN6

#elif CLCD_MODE == EIGHT_BIT

#define CLCD_DATA_PORT      COPY_U8PORTA

#else
#error Wrong CLCD_MODE configuration
#endif


#define  CLCD_CTRL_PORT     COPY_U8PORTA

#define CLCD_RS_PIN         PIN1
#define CLCD_EN_PIN         PIN2


#if CLCD_RW_CONNECTION ==   RW_PIN_DIO_CONNECTED
#define CLCD_RW_PIN         PIN3
#endif


#endif /* HAL_LCD_CLCD_CFG_H_ */
