#include "extenStack.h"
#include "scanner.h"
#include "sstring.h"


sizeOfBlocks = 128;

void stackPrint( tStack* ptrstack) {
	int maxi = ptrstack->top;

	printf ("--- BOTTOM [ ");
	for ( int i=0; i<=maxi; i++ )
		put_string(ptrstack->token[i]->data, NULL);
	printf (" ] TOP ---\n");
}

SExtenStack* stackInit(){
    SExtenStack *stack = (*SExtenStack) malloc(sizeof(SExtenStack));
    if(stack == NULL)
      return NULL;
    stack->data = (*SToken) malloc(sizeof(SToken) * sizeOfBlocks);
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
