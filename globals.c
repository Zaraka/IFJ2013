#include "globals.h"
#include "hash_table.h"
#include "parser.h"
#include "error_codes.h"

SHashtTable *_functionsTable;
SMapTable *_map;

int initializeGlobals() {
    _functionsTable = htableInit(HASH_TABLE_SIZE);
    if (_functionsTable == NULL) {
        destroyScanner();
        return ERR_INTERNAL;
    }
    _map = initSMap();
    if (_map == NULL) {
        htableFree(_functionsTable);
        destroyScanner();
        return ERR_INTERNAL;
    }

    return 0;
}

void freeGlobals() {
    htableFree(_functionsTable);
    _functionsTable = NULL;
    destroySMap(_map);
    _map = NULL;
}