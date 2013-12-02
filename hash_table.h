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

    unsigned int hash_function(const char *str, unsigned htable_size);
    SHashtTable* htable_init(unsigned size, SHashtTable* parent);
    void htable_clear(SHashtTable *t);
    void htable_free(SHashtTable *t);
    SHTableItem * htable_lookup(SHashtTable *t, const char *key);
    void htable_foreach(SHashtTable *t, void (*p_func)(SHTableItem *item));
    void htable_remove(SHashtTable *t, const char *key);
    void htable_statistics(SHashtTable *t);

#ifdef	__cplusplus
}
#endif

#endif	/* HASH_TABLE_H */

