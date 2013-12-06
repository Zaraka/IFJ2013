#include "taCode.h"
#include <stdlib.h>
#include "error_codes.h"

#define TacBlockList 256  
#define TacBlockTable 64 

    STacItem STacCreateItem(int name, SString destination, SString paramF, SString paramS, int label){
	STacItem item;
	
	item.name = name;
	item.destination = destination;
	item.paramF = paramF;
	item.paramS = paramS;
	item.label = label;
	
	return item;
    }

    STacList STacList_Init(){
	STacList list;
	//list = (STacList*) malloc(sizeof(STacList));
	//if (list == NULL)
	//    return NULL;
	
	list.item = (STacItem*) malloc(sizeof(STacItem) * TacBlockList);
	if (list.item == NULL){
	    list.size = -1;
	    return list;
	}
	list.size = 0;
	return list;
    }

    STacTable STacTableInit(){
	STacTable table;
	
	//table = (STacTable*) malloc(sizeof(STacTable));
	//if (table == NULL)
	//    return NULL;
	
	table.list = (STacList*) malloc(sizeof(STacList) * TacBlockTable);
	if (table.list == NULL){
	    table.size = -1;
	    return table;
	}
	table.size = 0;
	
	return table;
    }


    void STacListDestroy(STacList *list){
	free(list->item);
	//free(list);
	list = NULL;
    }

    void STacTableDestroy(STacTable *table){
	for(int i = 0; i < table->size; i++){
	    STacListDestroy(&table->list[i]);
	}
      free(table->list);
      //free(table);
      table = NULL;
    }

    int STacItemInsert(STacList *list, STacItem item){
      
      if(list->size == -1){
	    //free(table);
	    return ERR_INTERNAL;
      }
      
      if((++(list->size) % TacBlockList) == 0){
	  list->item = (STacItem*) realloc(list->item, sizeof(STacItem) * TacBlockList * (list->size / TacBlockList + 1));
	  if(list->item == NULL){
	    //free(list);
	    return ERR_INTERNAL;
	  }
      }
      
      list->item[list->size] = item;
      return 0; 
    }
    
    int STacListInsert(STacTable *table, STacList list){
      if(table->size == -1){
	    //free(table);
	    return ERR_INTERNAL;
      }
      
      if((++(table->size) % TacBlockTable) == 0){
	  table->list = (STacList*) realloc(table->list, sizeof(STacList) * TacBlockTable * (table->size / TacBlockTable + 1));
	  if(table->list == NULL){
	    //free(table);
	    return ERR_INTERNAL;
	  }
      }
      
      table->list[table->size] = list;
      return 0;       
      
      return 0; 
    }
    
    int STacFindLabel(STacTable *table, int label, int actualItem, int actualList){
	for(int i = actualItem; i < table->list[actualList].size ; i++){
	    if( table->list[actualList].item[i].label == label )
	      return i;
	    else if(table->list[actualList].item[i].label > label)
	      break;
	      
	}
      
	for(int i = actualItem; i > 0; i--){
	    if( table->list[actualList].item[i].label == label )
	      return i;      
	}
      
      return 0;
    }
