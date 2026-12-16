/*
 *
 * file : BIT_MATH.h
 * author : Mohammed Atef
 *
 *  
 *
 *
 */



#ifndef BIT_MATH_H
#define BIT_MATH_H

#define SET_BIT(Reg_Value,Bit_Number)       (Reg_Value|=(1<<Bit_Number))
#define CLEAR_BIT(Reg_Value,Bit_Number)     (Reg_Value&=~(1<<Bit_Number))             
#define TOGGLE_BIT(Reg_Value,Bit_Number)    (Reg_Value ^=(1<<Bit_Number))
#define READ_BIT(Reg_Value,Bit_Number)      ((Reg_Value>>Bit_Number)&1)


 
#endif
