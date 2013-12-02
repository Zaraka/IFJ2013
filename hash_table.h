#ifndef HASH_TABLE_H
#define	HASH_TABLE_H

#ifdef	__cplusplus
extern "C" {
#endif

#define HASH_TABLE_SIZE 256

    //struktura pro polozku v seznamu

    typedef struct htable_listitem {
        char *key;
        unsigned data;
        //data will be Term
        struct htable_listitem *next;

    } SHTableItem;


    //struktura pro seznam
    typedef struct SHashtTable SHashtTable;
    
    struct SHashtTable {
        unsigned htable_size;
        SHashtTable* parent;
        SHTableItem * ptr[];
    };

    unsigned int hashFunction(const char *str, unsigned htable_size);
    SHashtTable* htableInit(unsigned size, SHashtTable* parent);
    void htableClear(SHashtTable *t);
    void htableFree(SHashtTable *t);
    SHTableItem * htableLookup(SHashtTable *t, const char *key);
    void htableForeach(SHashtTable *t, void (*p_func)(SHTableItem *item));
    void htableRemove(SHashtTable *t, const char *key);
    void htableStatistics(SHashtTable *t);

#ifdef	__cplusplus
}
#endif

#endif	/* HASH_TABLE_H */

