#include "garbage_collector.h"
#include "sstring.h"

#define BUFFER_SIZE 128 //128 strings for a block

SStringCollector* initCollection(){
    SStringCollector* result = (SStringCollector*) malloc(sizeof(SStringCollector));
    if(result == NULL){
        return NULL;
    }

    result->collection = (SString**) malloc(sizeof(SString*) * BUFFER_SIZE);
    if(result->collection == NULL){
        free(result);
        return NULL;
    }
    result->size = 0;
    return result;
}

void insertToCollector(SString* string){
    //if(result)
}

void flushCollector(SStringCollector* collector){
    
    free(collector);
}