/* 
 * File:   symbol_table.h
 * Author: zaraka
 *
 * Created on 20. listopad 2013, 16:34
 */

#ifndef SYMBOL_TABLE_H
#define	SYMBOL_TABLE_H

#include "hash_table.h"
#include <stdlib.h>

#ifdef	__cplusplus
extern "C" {
#endif

    
    //Symbol table stack
    typedef struct {
        SHashtTable *data;
	int top;
    }STable;
        
    STable* sTableInit();
    int sTablePush(STable *table, SHashtTable hashTable);
    SHashtTable* sTableTop(STable *table);
    void sTablePop(STable *table);
    void sTableFlush(STable *table);
    


#ifdef	__cplusplus
}
#endif

#endif	/* SYMBOL_TABLE_H */

