/* 
 * File:   main.c
 * Author: radim
 *
 * Created on 16. duben 2013, 16:07
 */

#include <stdio.h>
#include <stdlib.h>

#include "htable.h"
#include "io.h"


#define MAX_LENGHT 255
/*
 * 
 */
void fill_table(T_htable_t *t);
void print_item(T_htable_listitem *item);

int main() {
    T_htable_t *table;

    table = htable_init(1024);

    fill_table(table);
    
    //htable_foreach(table, print_item);
    
    htable_statistics(table);
    
    htable_free(table);
    return (EXIT_SUCCESS);
}

void fill_table(T_htable_t *t){
    T_htable_listitem *item;
    char string[MAX_LENGHT];
    //int count;
    
    while(fgetword(string, MAX_LENGHT, stdin) != EOF){
        //count = fgetword(string, MAX_LENGHT, stdin);
        item = htable_lookup(t,string);
        item->data++;
    }
    
}

void print_item(T_htable_listitem *item){
    printf("%s\t%u\n", item->key,item->data);
}
