#include "garbage_collector.h"
#include "scanner.h"

STokenCollector* initCollection(){
    STokenCollector* result = (STokenCollector*) malloc(sizeof(STokenCollector));
    if(result == NULL){
        return NULL;
    }
    
    result->collection = (SToken**) malloc(sizeof(SToken*));
}