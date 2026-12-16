#include <stddef.h>
#include "STACK_interface.h"

StackState_t STACK_Init(Stack_t *stack){

	if(stack == NULL){
		return STACK_NULL_PTR;
	}
	stack->count = 0;                 /* the old contents are simply ignored */
	return STACK_OK;
}

StackState_t STACK_Push(Stack_t *stack, StackItem_t item){

	if(stack == NULL){
		return STACK_NULL_PTR;
	}
	if(stack->count >= STACK_SIZE){
		return STACK_FULL;            /* no room: refuse, do not write outside the array */
	}

	stack->data[stack->count] = item; /* store at the next free slot ... */
	stack->count++;                   /* ... then move the top up */
	return STACK_OK;
}

StackState_t STACK_Pop(Stack_t *stack, StackItem_t *item){

	if((stack == NULL) || (item == NULL)){
		return STACK_NULL_PTR;
	}
	if(stack->count == 0){
		return STACK_EMPTY;           /* nothing to remove */
	}

	stack->count--;                   /* move the top down ... */
	*item = stack->data[stack->count];/* ... and return the item that was on top */
	return STACK_OK;
}

StackState_t STACK_Peek(const Stack_t *stack, StackItem_t *item){

	if((stack == NULL) || (item == NULL)){
		return STACK_NULL_PTR;
	}
	if(stack->count == 0){
		return STACK_EMPTY;
	}

	*item = stack->data[stack->count - 1];
	return STACK_OK;
}

uint8_t STACK_IsEmpty(const Stack_t *stack){
	return (stack == NULL) || (stack->count == 0);
}

uint8_t STACK_IsFull(const Stack_t *stack){
	return (stack != NULL) && (stack->count >= STACK_SIZE);
}

uint8_t STACK_Count(const Stack_t *stack){
	return (stack == NULL) ? 0 : stack->count;
}
