#ifndef INTERPRET_H
#define	INTERPRET_H

#include <stdio.h>
#include "sstring.h"
#include "taCode.h"
#include "term.h"
#include "symbol_table.h"

#ifdef	__cplusplus
extern "C" {
#endif

	int interStart(STacTable *tacTable, SMapTable * mapTable, SHashTable *function);
  
	int InterDoOperation(STacItem *item, SHashtTable *table); 

    
#ifdef	__cplusplus
}
#endif

#endif	/* INTERPRET_H */

 
