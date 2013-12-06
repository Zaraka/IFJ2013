#ifndef INTERPRET_H
#define	INTERPRET_H

#include <stdio.h>
#include "sstring.h"
#include "taCode.h"
#include "term.h"
#include "symbol_table.h"
#include "hash_table.h"

#ifdef	__cplusplus
extern "C" {
#endif
	typedef struct StermStack{
	  STerm *data;
	  int size;
	}StermStack;
  
  
	int interStart(STacTable *tacTable, SMapTable * mapTable, SHashTable *function);
  
	int InterDoOperation(STacItem *item, SHashtTable *table); 

	StermStack* termStackInit();
	
	void termStackDestroy(StermStack *stack);
	
	STerm termStackPop(StermStack *stack);
	
	int termStackPush(StermStack *stack, STerm term);
	
	
#ifdef	__cplusplus
}
#endif

#endif	/* INTERPRET_H */

 
