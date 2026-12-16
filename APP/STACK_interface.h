#ifndef STACK_INTERFACE_H
#define STACK_INTERFACE_H

#include "../LIB/STD_TYPES.h"

/* Maximum number of items the stack can hold */
#define STACK_SIZE      16

/* Type of one stack item: change it to int16_t, a struct, ... as you need */
typedef uint8 StackItem_t;

typedef struct{
	StackItem_t data[STACK_SIZE];
	uint8     count;          /* number of items stored = index of the next free slot */
}Stack_t;

typedef enum{
	STACK_OK = 0,
	STACK_FULL,                 /* push on a full stack  (overflow)  */
	STACK_EMPTY,                /* pop or peek on an empty stack (underflow) */
	STACK_NULL_PTR
}StackState_t;

StackState_t STACK_Init(Stack_t *stack);
StackState_t STACK_Push(Stack_t *stack, StackItem_t item);
StackState_t STACK_Pop(Stack_t *stack, StackItem_t *item);
StackState_t STACK_Peek(const Stack_t *stack, StackItem_t *item);   /* read the top without removing it */

uint8_t STACK_IsEmpty(const Stack_t *stack);
uint8_t STACK_IsFull(const Stack_t *stack);
uint8_t STACK_Count(const Stack_t *stack);

#endif /* STACK_INTERFACE_H */
