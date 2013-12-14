
#include <stdlib.h>

#include "htable.h"

void htable_free(T_htable_t *t){
    
    htable_clear(t);
    free(t);
    
}

