/**
 * Projekt do předmětu IFJ překladač jazyka IFJ13
 * Členové týmu
 * xvanku00:20
 * xkrato35:20
 * xkucha21:20
 * xzadan00:20
 * xkrain02:20
 */

#include <stdio.h>
#include <stdlib.h>

#include "parser.h"


const int SIZE = 10;
int TEST = 1;

void printItem(SHTableItem *item) {
    printf("%d--%s--%s--%g", item->data.data.integer, item->data.data.boolean ? "true" : "false", item->data.data.string.string, item->data.data.real);
}

/*SHTableItem* initItem(SHTableItem *item, int i, bool boolean, char str[], double real) {
    SString strin;
    item->data.data.integer = i;
    item->data.data.boolean = boolean;
    strin = stringInit(str);
    item->data.data.string.string = strin.string;
    item->data.data.real = real;
    stringDestroy(&strin);
    return item;
}*/

int main(int argc,char** argv) {
    initializeGlobals();
    
    SHTableItem *item;
    SString str,key;
    int result = 10;
    
    SASS *tree;
    tree = (struct SASS *) malloc(sizeof(struct SASS));
    
    result = getASS(argv[1],tree);
    
    printf("%d----%d",argc,result);

    printf("TEST%d statis tabulky\n", TEST);
    htableStatistics(_functionsTable);
    
    
    printf("PENISPENISPENISSINEP");
    printf("TEST%d vlozenie klucov 1(15,true,hell,2.5)", TEST);
    key = stringInit("1");
    item = htableLookup(_functionsTable, key.string);
    item->data.data.integer = 15;
    item->data.data.boolean = true;
    str = stringInit("hell");
    item->data.data.string.string = str.string;
    item->data.data.real = 2.5;
    
 //   item = initItem(item, 15, true, "hell", 2.5);
    printItem(item);

stringDestroy(&str);
    item = htableFind(_functionsTable, "1");
    printf("KEY: %s\n", item->key);
    printf("DATA: %s\n", item->data.data.string.string);

    printf("==================================");
    printf("TEST%d najdenie prvku foo", TEST);


    freeGlobals();

}

