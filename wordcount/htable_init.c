
#include <stdlib.h>

#include "htable.h"

T_htable_t *htable_init(unsigned size){
    T_htable_t *htable;
    
    htable = (T_htable_t *) malloc(sizeof(T_htable_t) + sizeof(T_htable_listitem *) * size);
    
    if(htable == NULL){
        return NULL;
    }
    
    /*Ulozeni velikosti tabulky*/
    htable->htable_size = size;
    
    /*nastaveni vsech ukazatelu na NULL*/
    for(unsigned i=0; i < size; i++){
        htable->ptr[i]=NULL;
    }
    
    return htable;
}
