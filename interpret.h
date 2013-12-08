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
	typedef struct STermStack{
	  STerm *data;
	  int size;
	}STermStack;
  
  
	int interStart(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function);
  
	int interRekRun(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, int actualTable, STermStack *stack);
	
	int interDoOperation(STacItem *item, SHashtTable *table); 

	STermStack* termStackInit();
	
	void termStackDestroy(STermStack *stack);
	
	STerm termStackPop(STermStack *stack);
	
	int termStackPush(STermStack *stack, STerm term);
	
	int checkInBuildFunction(SMapTable * mapTable, SHashtTable *table, STermStack *stack);
	//bool interCheckZero(STerm term);
	
#ifdef	__cplusplus
}
#endif

#endif	/* INTERPRET_H */

 
