#include <stdlib.h>

#include "htable.h"

void htable_foreach(T_htable_t *t, void (*p_func)(T_htable_listitem *item)){
    T_htable_listitem *item;
    
    for(unsigned i=0; i < t->htable_size; i++){
        item=t->ptr[i];
        
        while(item != NULL){
            p_func(item);
            item=item->next;
        }
    }
    
}

