#include <stdlib.h>
#include <string.h>

#include "htable.h"

void htable_remove(T_htable_t *t, const char *key){
    T_htable_listitem *item, *last=NULL;
    unsigned position;
    
    position = hash_function(key, t->htable_size);
    
    item = t->ptr[position];
    
    while(item != NULL){
        if(strcmp(item->key, key) == 0){
            if(last == NULL){
                t->ptr[position]=item->next;       
            }
            else{
                last->next=item->next;
            }
            free(item->key);
            free(item);
            break;
        }
        last=item;
        item = item->next;
    }

}