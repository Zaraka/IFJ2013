#include <stdio.h>
#include <stdlib.h>

#include "htable.h"

void htable_statistics(T_htable_t *t){
    unsigned max=0, min=0, all=0, counter=0, first=1;
    T_htable_listitem *item;
    
    
    for(unsigned i=0; i < t->htable_size; i++){
        item=t->ptr[i];
        counter = 0;
        while(item != NULL){
            counter++;
            item=item->next;
        }
        if(first == 1){
            first = 0;
            max = counter;
            min = counter;
        }
        all += counter;
        if(counter < min)
            min = counter;
        if(counter > max)
            max = counter;
    }
    
    printf("maximalni delka seznamu je: %u\n", max);
    printf("minimalni delka seznamu je: %u\n", min);
    printf("prumerna delka seznamu je: %f\n", (double)all/t->htable_size);
}
