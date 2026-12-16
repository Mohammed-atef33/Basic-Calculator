/*
 *
 * file : DIO_prog.c
 * author : Mohammed Atef
 *
 *  
 *
 *
 */



#include "../../LIB/BIT_MATH.h"
#include "DIO_interface.h"
#include "DIO_cfg.h"
#include "DIO_priv.h"


uint8 DIO_u8Set_Pin_Direction(uint8 copy_u8Pin, uint8 copy_u8Port, uint8 copy_u8Direction){
	if(copy_u8Direction == PIN_OUTPUT){
		switch(copy_u8Port){
			case COPY_U8PORTA:SET_BIT(DDRA,copy_u8Pin);
			break;
			case COPY_U8PORTB:SET_BIT(DDRB,copy_u8Pin);
			break;
			case COPY_U8PORTC:SET_BIT(DDRC,copy_u8Pin);
			break;
			case COPY_U8PORTD:SET_BIT(DDRD,copy_u8Pin);
			break;
		}		
	}
	else if(copy_u8Direction == PIN_INPUT){
		switch(copy_u8Port){
			case COPY_U8PORTA:CLEAR_BIT(DDRA,copy_u8Pin);
			break;
			case COPY_U8PORTB:CLEAR_BIT(DDRB,copy_u8Pin);
			break;
			case COPY_U8PORTC:CLEAR_BIT(DDRC,copy_u8Pin);
			break;
			case COPY_U8PORTD:CLEAR_BIT(DDRD,copy_u8Pin);
			break;
		}	
		
	}
	else{
		
		
	}
	
}
uint8 DIO_u8Set_Pin_Value(uint8 copy_u8Pin, uint8 copy_u8Port, uint8 copy_u8Value){
	if(copy_u8Value == PIN_HIGH){
		switch(copy_u8Port){
			case COPY_U8PORTA:SET_BIT(PORTA,copy_u8Pin);
			break;
			case COPY_U8PORTB:SET_BIT(PORTB,copy_u8Pin);
			break;
			case COPY_U8PORTC:SET_BIT(PORTC,copy_u8Pin);
			break;
			case COPY_U8PORTD:SET_BIT(PORTD,copy_u8Pin);
			break;
		}		
	}
	else if(copy_u8Value == PIN_LOW){
		switch(copy_u8Port){
			case COPY_U8PORTA:CLEAR_BIT(PORTA,copy_u8Pin);
			break;
			case COPY_U8PORTB:CLEAR_BIT(PORTB,copy_u8Pin);
			break;
			case COPY_U8PORTC:CLEAR_BIT(PORTC,copy_u8Pin);
			break;
			case COPY_U8PORTD:CLEAR_BIT(PORTD,copy_u8Pin);
			break;
		}	
		
	}
	else{
		
		
	}
	
	
	
	
}
uint8 DIO_u8Read_Pin_Value(uint8 copy_u8Pin, uint8 copy_u8Port, uint8* copy_u8Value){
	switch(copy_u8Port){
					case COPY_U8PORTA:*copy_u8Value=READ_BIT(PINA,copy_u8Pin);
					break;
					case COPY_U8PORTB:*copy_u8Value=READ_BIT(PINB,copy_u8Pin);
					break;
					case COPY_U8PORTC:*copy_u8Value=READ_BIT(PINC,copy_u8Pin);
					break;
					case COPY_U8PORTD:*copy_u8Value=READ_BIT(PIND,copy_u8Pin);
					break;
				}
}

uint8 DIO_u8Toggle_Pin_Value(uint8 copy_u8Pin, uint8 copy_u8Port){
			switch(copy_u8Port){
				case COPY_U8PORTA:TOGGLE_BIT(PORTA,copy_u8Pin);
				break;
				case COPY_U8PORTB:TOGGLE_BIT(PORTB,copy_u8Pin);
				break;
				case COPY_U8PORTC:TOGGLE_BIT(PORTC,copy_u8Pin);
				break;
				case COPY_U8PORTD:TOGGLE_BIT(PORTD,copy_u8Pin);
				break;
			}
}


uint8 DIO_u8Set_Port_Direction(uint8 copy_u8Port, uint8 copy_u8Direction){
			switch(copy_u8Port){
				case COPY_U8PORTA:DDRA=copy_u8Direction;
				break;
				case COPY_U8PORTB:DDRB=copy_u8Direction;
				break;
				case COPY_U8PORTC:DDRC=copy_u8Direction;
				break;
				case COPY_U8PORTD:DDRD=copy_u8Direction;
				break;
			}

}

uint8 DIO_u8Set_Port_value(uint8 copy_u8Port, uint8 copy_u8Value){
	      switch(copy_u8Port){
					case COPY_U8PORTA:
						PORTA=copy_u8Value;
					break;
					case COPY_U8PORTB:
						PORTB=copy_u8Value;
					break;
					case COPY_U8PORTC:
						PORTC=copy_u8Value;
					break;
					case COPY_U8PORTD:
						PORTD=copy_u8Value;
					break;
				}
}
