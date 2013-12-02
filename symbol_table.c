#include "symbol_table.h"

void sTableInit(STable *table){
    *table = NULL;
}

int sTablePush(STable *table){
    if(*table == NULL){
        SHTableItem table = (*SHTableItem) malloc(sizeof (struct SHTableItem));
        if(table == NULL){
            free(table);
            return -1;
        }
        table[0] = NULL;
        return 0;
    }
    
}

SHTableItem* sTableTop(STable *table){
    
}

void sTablePop(STable *table){
    
}

void sTableFlush(STable *table){
    
}

