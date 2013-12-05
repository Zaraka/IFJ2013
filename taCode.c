#include "taCode.h"
#include <stdlib.h>

tableTac* table_Init(){
    tableTac *table;
    table = (*tableTac) malloc(sizeof (tableTac));
    if (tableTac == NULL)
        return NULL;
    table.num = NULL;
    table.item = NULL;
    return table;
}
void tAdressCode_Insert(tAdressCode new,tableTac *table){
    table = (*tableTac) realloc(table, sizeof (tableTac));
    if (table == NULL) {
            table_Destroy(table); 
            return -1;
    }
    table->num = table->num + 1;
    table->item[table->num] = new;
}
void table_Destroy(tableTac *table){
    free(table);
    table->num = NULL;
    table->item = NULL;        
    table = NULL;
}
