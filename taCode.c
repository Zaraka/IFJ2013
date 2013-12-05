#include "taCode.h"
#include <stdlib.h>

STacList* STacList_Init(){
    STacList *list;
    list = (*STacList) malloc(sizeof (STacList));
    if (list == NULL)
        return NULL;
    tab->tables = (*table) malloc(sizeof (*TAB_SIZE));
    if (tab->tables == NULL) {
        free(tab);
        return NULL;
    }
    tab->size = sizeof(tab->tables);
    return tab;
}
void tAdressCode_Insert(tAdressCode new,table *tab){ 
     if(tab->size >=  TAB_SIZE){
         tab->tables = (*table) realloc(tab->tables, sizeof (table) * TAB_SIZE * (1 + (sizeof (table) / TAB_SIZE)));
         if (tab->tables == NULL) {
                table_Destroy(tab); 
                return -1;
         }
     }
     tab->size = sizeof(tab->tables);
     tab->tables->item = new;
}
void table_Destroy(table *tab){
    free(tab);
    free(tab->tables);
    tab = NULL;
}
