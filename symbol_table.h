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
        SHashtTable *stack;
    }STable;
    
    void sTableInit(STable *table);
    int sTablePush(STable *table);
    SHTableItem* sTableTop(STable *table);
    void sTablePop(STable *table);
    void sTableFlush(STable *table);
    


#ifdef	__cplusplus
}
#endif

#endif	/* SYMBOL_TABLE_H */

