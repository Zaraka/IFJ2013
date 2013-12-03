#include "symbol_table.h"

#define TABALL 64

STable* sTableInit() {
    STable *table;
    table = (*STable) malloc(sizeof (STable));
    if (table == NULL)
        return NULL;
    table->data = (*SHashtTable) malloc(sizeof (SHashtTable) * TABALL);
    if (table->data == NULL) {
        free(table);
        return NULL;
    }
    table->top = -1;
    return stack;
}

int sTablePush(STable *table) {
    table->top++;
    if (stack->top % (TABALL - 1) == 0) {
        table->data = (*SHashtTable) realloc(table->data, sizeof (SHashtTable) * TABALL * (1 + (sizeof (SHashtTable) / TABALL)));
        if (table->data == NULL) {
            free(table);
            return -1;
        }
    }

    SHashtTable hashTable;
    table->data[table->top] = hashTable;
    return 1;
}

SHashtTable* sTableTop(STable *table) {
    if (table->top == -1)
        return NULL;
    return &(table->data[table->top]);
}

void sTablePop(STable *table) {
    if (stack->top == -1)
        return NULL;
    table->top--;
}

void sTableFlush(STable *table) {
    free(table->data);
    free(table);
    table = NULL;
}

