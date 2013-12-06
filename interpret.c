#include "interpret.h"
#include <stdlib.h>
#include "error_codes.h" 

#define sizeOftermStackBlocks 128

int interStart(STacTable *tacTable, SMapTable * mapTable, SHashTable *function){
  ip = 0;
  
  while(ip < table->list[0].size){
    
    
    
    ip++;
  }
  
  
}


int InterDoOperation(STacItem *item, SHashtTable *table){
     SHTableItem *destination, *paramF, *paramS;
    
     destination = htableLookup(table, item->destination.string);
     paramF = htableLookup(table, item->paramF.string); 
     paramS = htableLookup(table, item->paramS.string); 
     

    
    if (item->name >= tac_ls && item->name <= tac_neq){
	if(paramF->data.type == INT && paramS->data.type == INT){
	  
	}else if(paramF->data.type == REAL && paramS->data.type == REAL){
	  
	}else if(paramF->data.type == STRING && paramS->data.type == STRING){
	  
	}else if(paramF->data.type == NIL && paramS->data.type == NIL){
	  
	}else if(paramF->data.type == BOOL && paramS->data.type == BOOL){
	
	}else{
	}
    }      
    
    switch(item->name){
	case tac_mul:
	    if(paramF->data.type == INT && paramS->data.type == INT){ 
		destination->data.data.integer = paramF->data.data.integer * paramS->data.data.integer;
	    
	    }else if(paramF->data.type == REAL && paramS->data.type == REAL){
	      destination->data.data.real = paramF->data.data.real * paramS->data.data.real;
	      
	    }else if(paramF->data.type == REAL && paramS->data.type == INT){ 
	      destination->data.data.real = paramF->data.data.real * doubleval(paramS->data);
	    
	    }else if(paramF->data.type == INT && paramS->data.type == REAL){
	      destination->data.data.real = doubleval(paramF->data) * paramS->data.data.real;
	      
	    }else{
	      return ERR_ARR;
	    }	 
	  break;
	  
	case tac_div: 
	    if (paramS->data.type == INT && paramS->data.data.integer == 0)
	      return ERR_DIVIDE_ZERO;
	    else if(paramS->data.type == REAL && paramS->data.data.real == 0.0)
	      return ERR_DIVIDE_ZERO;
	      
	    if(paramF->data.type == INT && paramS->data.type == INT){ 
		destination->data.data.integer = paramF->data.data.integer / paramS->data.data.integer;
	    
	    }else if(paramF->data.type == REAL && paramS->data.type == REAL){
	      destination->data.data.real = paramF->data.data.real / paramS->data.data.real;
	      
	    }else if(paramF->data.type == REAL && paramS->data.type == INT){ 
	      destination->data.data.real = paramF->data.data.real / doubleval(paramS->data);
	    
	    }else if(paramF->data.type == INT && paramS->data.type == REAL){
	      destination->data.data.real = doubleval(paramF->data) / paramS->data.data.real;
	      
	    }else{
	      return ERR_ARR;
	    }	  
	  break;
	  
	case tac_add: 
	    if(paramF->data.type == INT && paramS->data.type == INT){ 
		destination->data.data.integer = paramF->data.data.integer + paramS->data.data.integer;
	    
	    }else if(paramF->data.type == REAL && paramS->data.type == REAL){
	      destination->data.data.real = paramF->data.data.real + paramS->data.data.real;
	      
	    }else if(paramF->data.type == REAL && paramS->data.type == INT){ 
	      destination->data.data.real = paramF->data.data.real + doubleval(paramS->data);
	    
	    }else if(paramF->data.type == INT && paramS->data.type == REAL){
	      destination->data.data.real = doubleval(paramF->data) + paramS->data.data.real;
	      
	    }else{
	      return ERR_ARR;
	    }	   
	  break;
	  
	case tac_sub:
	    if(paramF->data.type == INT && paramS->data.type == INT){ 
		destination->data.data.integer = paramF->data.data.integer - paramS->data.data.integer;
	    
	    }else if(paramF->data.type == REAL && paramS->data.type == REAL){
	      destination->data.data.real = paramF->data.data.real - paramS->data.data.real;
	      
	    }else if(paramF->data.type == REAL && paramS->data.type == INT){ 
	      destination->data.data.real = paramF->data.data.real - doubleval(paramS->data);
	    
	    }else if(paramF->data.type == INT && paramS->data.type == REAL){
	      destination->data.data.real = doubleval(paramF->data) - paramS->data.data.real;
	      
	    }else{
	      return ERR_ARR;
	    } 
	  break;
	  
	case tac_con:
	    if(paramF->data.type == STRING || paramS->data.type == STRING){
	      destination->data.data.string = concate_string(strval(paramF->data), strval(paramS->data));
	    }else{
	      return ERR_ARR;
	    }	  	  
	  break;
	  
	case tac_ls: 
	  break;
	case tac_gr: 
	  break;
	case tac_lse: 
	  break;
	case tac_gre: 
	  break;
	case tac_eq: 
	  break;
	case tac_neq: 
	  break;
    }
    return 0;
}


StermStack* termStackInit(){
  StermStack *stack;

  stack = (StermStack*) malloc(sizeof(StermStack));
  if(stack == NULL)
    return NULL;
  
  stack->data = (STerm*) malloc(sizeof(STerm) * sizeOftermStackBlocks);
  if(stack->data == NULL){
    free(stack);
    return NULL;
  }
  
  stack->size = -1;
  return stack;
}
	
void termStackDestroy(StermStack *stack){
  free(stack->data);
  free(stack);
}
	
STerm termStackPop(StermStack *stack){
  return stack->data[stack->size--];
}
	
int termStackPush(StermStack *stack, STerm term){
  stack->size++;
  
  if(stack->size % (sizeOftermStackBlocks) == 0){
    stack->data = (STerm*) realloc(stack->data, sizeof(STerm) * sizeOftermStackBlocks * (1 + (stack->size / sizeOftermStackBlocks)));
    if(stack->data == NULL){
      free(stack);
      return ERR_INTERNAL;
    }
  }
  
  stack->data[stack->size] = term;
  return 0;
}