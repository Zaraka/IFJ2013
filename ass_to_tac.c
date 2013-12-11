#include "ass_to_tac.h"

int _ident, _label;

int convASS2TAC(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, SASSItem *tree) {
    int actualTable = 0;
    _ident = 0;
    _label = 0;
    
    convRekRun(tacTable, mapTable, function,tree, actualTable );
    
    return 0;
}

int convRekRun(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, SASSItem *tree, int actualTable ) {
    char buffer[32];
    STacItem item;
    int lastLabel, lastPos;
    SHTableItem tableItem;
    
    /*switch(tree.token.type){
  case LEX_PLUS:**/
    if (tree.token.type <= LEX_NOT_EQUAL) {
        if (tree->lItem->token.type != LEX_IDENT && tree->rItem->token.type != LEX_IDENT) {
            convRekRun(tacTable, mapTable, function, tree->lItem, actualTable );
            sprintf(buffer, "%d", _ident);
            item.paramF = stringInit(buffer);
            
            convRekRun(tacTable, mapTable, function, tree->rItem, actualTable );
             sprintf(buffer, "%d", _ident);
            item.paramS = stringInit(buffer);
            
            _ident++;
            sprintf(buffer, "%d", _ident);
            item.destination = stringInit(buffer);

        } else if (tree->rItem->token.type != LEX_IDENT) {
            convRekRun(tacTable, mapTable, function, tree->rItem, actualTable );

            item.paramF = tree->lItem->token.data;
            sprintf(buffer, "%d", _ident);
            item.paramS = stringInit(buffer);
            _ident++;
            sprintf(buffer, "%d", _ident);
            item.destination = stringInit(buffer);

        } else if (tree->lItem->token.type != LEX_IDENT) {
            convRekRun(tacTable, mapTable, function, tree->lItem, actualTable );

            item.paramS = tree->rItem->token.data;
            sprintf(buffer, "%d", _ident);
            item.paramF = stringInit(buffer);
            _ident++;
            sprintf(buffer, "%d", _ident);
            item.destination = stringInit(buffer);

        } else {
            item.paramF = tree->lItem->token.data;
            item.paramS = tree->rItem->token.data;
            _ident++;
            sprintf(buffer, "%d", _ident);
            item.paramF = stringInit(buffer);

        }
        switch (tree.token.type) {
            case LEX_MUL:
                item.name = tac_mul;
                break;
            case LEX_DIV:
                item.name = tac_div;
                break;
            case LEX_PLUS:
                item.name = tac_add;
                break;
            case LEX_MINUS:
                item.name = tac_sub;
                break;
            case LEX_LESS_THAN:
                item.name = tac_ls;
                break;
            case LEX_MORE_THAN:
                item.name = tac_gr;
                break;
            case LEX_LESS_E_THAN:
                item.name = tac_lse;
                break;
            case LEX_MORE_E_THAN:
                item.name = tac_gre;
                break;
            case LEX_EQUAL:
                item.name = tac_eq;
                break;
            case LEX_NOT_EQUAL:
                item.name = tac_neq;
                break;

        }
        STacItemInsert(tacTable->list[actualTable], item);

    } else if (tree.token.type == LEX_BEFORE_AFTER) {
        if(tree->lItem != NULL)
                convRekRun(tacTable, mapTable, function, tree->lItem, actualTable );
        if(tree->rItem != NULL)
                convRekRun(tacTable, mapTable, function, tree->rItem, actualTable );

    } else if (tree.token.type == LEX_IF) {
        convRekRun(tacTable, mapTable, function, tree->lItem, actualTable );

        item.name = tac_if;
        item.destination = NULL;
        sprintf(buffer, "%d", _ident);
        item.paramF = stringInit(buffer);
        sprintf(buffer, "%d", ++_label);
        item.paramS = stringInit(buffer);
        STacItemInsert(tacTable->list[actualTable], item);
        _ident++;

        convRekRun(tacTable, mapTable, function, tree->rItem, actualTable );

    } else if (tree.token.type == LEX_BIT_LOGIC) {
        lastLabel = _label;
        convRekRun(tacTable, mapTable, function, tree->lItem, actualTable );

        lastPos = tacTable->list[actualTable].size;

        convRekRun(tacTable, mapTable, function, tree->rItem, actualTable );

        tacTable->list[actualTable].item[lastPos + 1].label = lastLabel;

    } else if (tree.token.type == LEX_ASSIGN) {
        if (tree->rItem->token.type != LEX_IDENT) {
            convRekRun(tacTable, mapTable, function, tree->rItem, actualTable );
            printf(buffer, "%d", _ident);
            item.paramF = stringInit(buffer);

        } else {
            item.paramF = tree->rItem->token.data;
        }



        item.name = tac_mov;
        item.destination = tree->lItem->token.data;
        item.paramS = NULL;

        STacItemInsert(tacTable->list[actualTable], item);
        _ident++;

    } else if (tree.token.type == LEX_WHILE) {
        _label++;
        lastLabel = _label;
        lastPos = tacTable->list[actualTable].size;
        convRekRun(tacTable, mapTable, function, tree->lItem, actualTable );
        tacTable->list[actualTable].item[lastPos + 1].label = lastLabel;

        _label++;
        lastLabel = _label;
        item.name = tac_if;
        item.destination = NULL;
        sprintf(buffer, "%d", _ident);
        item.paramF = stringInit(buffer);
        sprintf(buffer, "%d", lastLabel);
        item.paramS = stringInit(buffer);
        STacItemInsert(tacTable->list[actualTable], item);
        _ident++;

        convRekRun(tacTable, mapTable, function, tree->rItem, actualTable );

        tacTable->list[actualTable].item[tacTable->list[actualTable].size - 1].label = lastLabel;

    } else if (tree.token.type == LEX_FUNCTION) {
        
        tableItem = htableLookup(function, tree->token.data);
        actualTable = tableItem.data.data.integer;
        
        if(tree->rItem != NULL)
                convRekRun(tacTable, mapTable, function, tree->rItem, actualTable );
        
        
        
    } else if (tree.token.type == LEX_FUNCTION_CALL) {
        
    }

    //tacTable->list->item[ip].;

    /*break;
    
      }*/


    return 0;
}
