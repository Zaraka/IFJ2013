#include "interpret.h"
#include <stdlib.h>
#include "error_codes.h" 


int interStart(STacTable *tacTable, SMapTable * mapTable, SHashTable *function){
  ip = 0;
  
  while(ip < table->list[0].size){
    
    
    
    ip++;
  }
  
  
}


int InterDoOperation(STacItem *item, SHashtTable *table){
     SHTableItem *destination, *paramF, *paramS;
    
     destination = htableLookup(table, item.destination.string);
     paramF = htableLookup(table, item.paramF.string); 
     paramS = htableLookup(table, item.paramS.string); 
     
     if(paramF->data.type != paramS->data.type){
       error = ;
       return 0;
     }
    
    if (item.name >= tac_ls && item.name <= tac_neq){
	if(paramF->data.type == INT && paramS->data.type == INT){
	  
	}else if(paramF->data.type == REAL && paramS->data.type == REAL){
	  
	}else if(paramF->data.type == STRING && paramS->data.type == STRING){
	  
	}else if(paramF->data.type == NIL && paramS->data.type == NIL){
	  
	}
    }
      
    
    switch(item.name){
	case tac_mul:
	    if((paramF->data.type == INT && paramS->data.type == INT) || (paramF->data.type == REAL && paramS->data.type == REAL)){
	      destination->data = paramF->data * paramS->data;
	    }else if( (paramF->data.type == REAL && paramS->data.type == INT) || (paramF->data.type == INT && paramS->data.type == REAL)){
	      destination->data = doubleval(paramF->data) * doubleval(paramS->data);
	    }else{
	      return ERR_ARR;
	    }
	  break;
	  
	case tac_div: 
	    if (paramS->data.type == INT && paramS->data.data == 0)
	      return ERR_DIVIDE_ZERO;
	    else (paramS->data.type == REAL && paramS->data.data == 0.0)
	      return ERR_DIVIDE_ZERO;
	      
	    if((paramF->data.type == INT && paramS->data.type == INT) || (paramF->data.type == REAL && paramS->data.type == REAL)){
	      destination->data = paramF->data / paramS->data;
	    }else if( (paramF->data.type == REAL && paramS->data.type == INT) || (paramF->data.type == INT && paramS->data.type == REAL)){
	      destination->data = doubleval(paramF->data) / doubleval(paramS->data);
	    }else{
	      return ERR_ARR;
	    }	  
	  break;
	  
	case tac_add: 
	    if((paramF->data.type == INT && paramS->data.type == INT) || (paramF->data.type == REAL && paramS->data.type == REAL)){
	      destination->data = paramF->data + paramS->data;
	    }else if( (paramF->data.type == REAL && paramS->data.type == INT) || (paramF->data.type == INT && paramS->data.type == REAL)){
	      destination->data = doubleval(paramF->data) + doubleval(paramS->data);
	    }else{
	      return ERR_ARR;
	    }	  
	  break;
	  
	case tac_sub:
	    if((paramF->data.type == INT && paramS->data.type == INT) || (paramF->data.type == REAL && paramS->data.type == REAL)){
	      destination->data = paramF->data - paramS->data;
	    }else if( (paramF->data.type == REAL && paramS->data.type == INT) || (paramF->data.type == INT && paramS->data.type == REAL)){
	      destination->data = doubleval(paramF->data) - doubleval(paramS->data);
	    }else{
	      return ERR_ARR;
	    }	  
	  break;
	  
	case tac_con:
	    if((paramF->data.type == STRING || paramS->data.type == STRING)){
	      destination->data = strval(paramF->data) - strval(paramS->data);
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
