
#include <stdlib.h>

#include "htable.h"

void htable_clear(T_htable_t *t){
    T_htable_listitem *item, *next_item;
    
    for(unsigned i=0; i < t->htable_size; i++){
        item=t->ptr[i];
        
        /*uvolneni vsech polozek ze seznamu*/
        while(item != NULL){
            next_item=item->next;
            free(item->key);
            free(item);
            item=next_item;
        }
        
        t->ptr[i] = NULL;
    }
    
}
