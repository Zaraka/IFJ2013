/* 
 * File:   htable.h
 * Author: radim
 *
 * Created on 18. duben 2013, 15:52
 */

#ifndef HTABLE_H
#define	HTABLE_H

//struktura pro polozku v seznamu
 typedef struct htable_listitem{
     char *key;
     unsigned data;
     struct htable_listitem *next;
     
 }T_htable_listitem;

 
 //struktura pro seznam
typedef struct htable_t{
    unsigned htable_size;
    T_htable_listitem *ptr[];
}T_htable_t;

unsigned int hash_function(const char *str, unsigned htable_size); //hashovaci funkce
T_htable_t * htable_init(unsigned size);
void htable_clear(T_htable_t *t);
void htable_free(T_htable_t *t);
T_htable_listitem * htable_lookup(T_htable_t *t, const char *key);
void htable_foreach(T_htable_t *t, void (*p_func)(T_htable_listitem *item));
void htable_remove(T_htable_t *t, const char *key);
void htable_statistics(T_htable_t *t);

#endif	/* HTABLE_H */

