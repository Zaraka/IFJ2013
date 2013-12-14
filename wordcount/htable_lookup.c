#include <stdlib.h>
#include <string.h>

#include "htable.h"


T_htable_listitem * htable_lookup(T_htable_t *t, const char *key){
    unsigned position, key_size;
    T_htable_listitem *item, *last;
    
    position = hash_function(key, t->htable_size);
    
    item = t->ptr[position];
    key_size=sizeof(char) * (strlen(key) + 1);
    
    /*hledani klice v tabulce*/
    while(item != NULL){
        if(strcmp(item->key, key) == 0){
            return item;
        }
        last=item;
        item = item->next;
    }
    
    item = (T_htable_listitem*) malloc(sizeof(T_htable_listitem));
    item->key= (char *) malloc(key_size);
    
    if(item == NULL){
        return NULL;
    }

    /*vytvoreni noveho zaznamu*/
    item->data=0;
    memcpy(item->key, key, key_size);
    item->next=NULL;

    if(t->ptr[position] == NULL){
        t->ptr[position]=item;
    }
    else{
        last->next=item;
    }
    
    return item;
}


