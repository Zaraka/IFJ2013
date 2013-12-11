#include "garbage_collector.h"
#include "scanner.h"

SStringCollector* initCollection(){
    SStringCollector* result = (SStringCollector*) malloc(sizeof(SStringCollector));
    if(result == NULL){
        return NULL;
    }
    
    result->collection = (SString**) malloc(sizeof(SString*));
}