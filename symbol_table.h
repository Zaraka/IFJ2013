/* 
 * File:   symbol_table.h
 * Author: zaraka
 *
 * Created on 20. listopad 2013, 16:34
 */

#ifndef SYMBOL_TABLE_H
#define	SYMBOL_TABLE_H

#include <stdlib.h>

#include "hash_table.h"

#ifdef	__cplusplus
extern "C" {
#endif

    
    //Symbol table stack
    typedef struct {
        SHashtTable *data;
	int top;
    }STable;
        
    /**
     * Will initialize Symbol Table
     * @return new symbol table
     */
    STable* sTableInit();
    
    /**
     * Push new hashTable into Symbol Table
     * @param table
     * @return 
     */
    int sTablePush(STable *table);
    
    /**
     * Will return top table in stack
     * @param table
     * @return top hash table
     */
    SHashtTable* sTableTop(STable *table);
    
    /**
     * Will destroy top item in stack
     * @param table
     */
    void sTablePop(STable *table);
    
    /**
     * Will destroy all items in stack
     * This should be called as destryoing symbol table
     * @param table
     */
    void sTableFlush(STable *table);
    


#ifdef	__cplusplus
}
#endif

#endif	/* SYMBOL_TABLE_H */

