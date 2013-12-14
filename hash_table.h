#ifndef HASH_TABLE_H
#define	HASH_TABLE_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "term.h"    
#define HASH_TABLE_SIZE 256

    //struktura pro polozku v seznamu
    typedef struct SHTableItem SHTableItem;

    struct SHTableItem {
        char *key;
        STerm data;
        //data will be Term
        struct SHTableItem *next;
    };


    //struktura pro seznam
    typedef struct SHashtTable SHashtTable;
    
    struct SHashtTable {
        unsigned htable_size;
        SHTableItem * ptr[];
    };

    unsigned int hashFunction(const char *str, unsigned htable_size);
    SHashtTable* htableInit(unsigned size);
    void htableClear(SHashtTable *t);
    void htableFree(SHashtTable *t);
    SHTableItem* htableLookup(SHashtTable *t, const char *key);
    SHTableItem* htableFind(SHashtTable *t, const char *key);
    void htableForeach(SHashtTable *t, void (*p_func)(SHTableItem *item));
    void htableRemove(SHashtTable *t, const char *key);
    void htableStatistics(SHashtTable *t);
    SHashtTable* htableCopy(SHashtTable *input);

#ifdef	__cplusplus
}
#endif

#endif	/* HASH_TABLE_H */

