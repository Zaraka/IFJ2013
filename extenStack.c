#include "extenStack.h"
#include <stdlib.h>
#include <stdio.h>


void stackPrint( SExtenStack* ptrstack) {
	int maxi = ptrstack->top;

	printf ("--- BOTTOM [ ");
	for ( int i=0; i<=maxi; i++ )
		put_string(ptrstack->data->token[i].data, NULL);
	printf (" ] TOP ---\n");
}

SExtenStack* stackInit(){
    SExtenStack *stack = (SExtenStack*) malloc(sizeof(SExtenStack));
    if(stack == NULL)
      return NULL;
    stack->data = (SExtenStackData*) malloc(sizeof(SExtenStackData) * sizeOfBlocks);
    if(stack->data == NULL){
      free(stack);
      return NULL;
    }
    stack->top = -1;
    return stack;
}

void stackDestroy(SExtenStack* stack){
    free(stack->data);
    free(stack);
    stack = NULL;
}

void stackPush(SExtenStack* stack, SExtenStackData token){
    stack->top++;
    if(stack->top % (sizeOfBlocks - 1) == 0){
	stack->data = (SExtenStackData*) realloc(stack->data, sizeof(SExtenStackData) * sizeOfBlocks * (1 + (sizeof(SExtenStackData) / sizeOfBlocks)));
	if(stack->data == NULL){
	free(stack);
	return;
	}
    }
    
    stack->data[stack->top] = token;
}

SExtenStackData* stackTop(SExtenStack* stack){
    if(stack->top == -1)
      return NULL;
      
    return (stack->data[stack->top]);
}

SExtenStackData* stackPop(SExtenStack* stack){
    if(stack->top == -1)
      return NULL;
    
    return (stack->data[stack->top--]);
}


SExtenStackData* stackGetFirstTerm(SExtenStack* stack){
    if (stack->top == -1)
      return NULL;
    
    int current = stack->top;
    
    while(stack->data[stack->top].type == NON_TERM){
      current--;
      if(current < 0){
	return NULL;	
      }
    }
    
    return (stack->data[current]);
}


