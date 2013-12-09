#include "ass_to_tac.h"

int ident;

int convStart(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, SASSItem *tree){
    int *ip = 0, actualTable = 0;
    ident = 0;
    
    
    return 0;
}

int convRekRun(STacTable *tacTable, SMapTable * mapTable, SHashtTable *function, SASSItem *tree, int actualTable, int *ip){
    char buffer[32];
    
    /*switch(tree.token.type){
  case LEX_PLUS:**/
    if(tree.token.type <= LEX_NOT_EQUAL){
          if(tree->lItem->token.type != LEX_IDENT && tree->rItem->token.type != LEX_IDENT){
              convRekRun(tacTable, mapTable, function, tree->lItem, actualTable, ip);
              convRekRun(tacTable, mapTable, function, tree->rItem, actualTable, ip);

              sprintf(buffer, "%d", ident - 2);
              tacTable->list[actualTable].item[ip].paramF = stringInit(buffer);
              sprintf(buffer, "%d", ident - 1);
              tacTable->list[actualTable].item[ip].paramS = stringInit(buffer);
              sprintf(buffer, "%d", ident);

          }else if(tree->rItem->token.type != LEX_IDENT){
              convRekRun(tacTable, mapTable, function, tree->rItem, actualTable, ip);


              tacTable->list[actualTable].item[ip].paramF = tree->lItem->token.data;
              sprintf(buffer, "%d", ident - 1);
              tacTable->list[actualTable].item[ip].paramS = stringInit(buffer);
              sprintf(buffer, "%d", ident);

          }else if(tree->lItem->token.type != LEX_IDENT){
              convRekRun(tacTable, mapTable, function, tree->lItem, actualTable, ip);

              tacTable->list[actualTable].item[ip].paramS = tree->rItem->token.data;
              sprintf(buffer, "%d", ident - 1);
              tacTable->list[actualTable].item[ip].paramF = stringInit(buffer);
              sprintf(buffer, "%d", ident);

          }else{
              tacTable->list[actualTable].item[ip].paramF = tree->lItem->token.data;
              tacTable->list[actualTable].item[ip].paramS = tree->rItem->token.data;
              tacTable->list[actualTable].item[ip].paramF = stringInit(buffer);
              sprintf(buffer, "%d", ident);
          }
          switch(tree.token.type){
                case LEX_MUL:
                    tacTable->list[actualTable].item[ip].name = tac_mul;
                break;
                case LEX_DIV:
                    tacTable->list[actualTable].item[ip].name = tac_div;
                break;                
                case LEX_PLUS:
                    tacTable->list[actualTable].item[ip].name = tac_add;
                break;
                case LEX_LESS_THAN:
                    tacTable->list[actualTable].item[ip].name = tac_ls;
                break;
                case LEX_MORE_THAN:
                    tacTable->list[actualTable].item[ip].name = tac_gr;
                break;
                case LEX_LESS_E_THAN:
                    tacTable->list[actualTable].item[ip].name = tac_lse;
                break;
                case LEX_MORE_E_THAN:
                    tacTable->list[actualTable].item[ip].name = tac_gre;
                break;   
                case LEX_EQUAL:
                    tacTable->list[actualTable].item[ip].name = tac_eq;
                break;
                case LEX_NOT_EQUAL:
                    tacTable->list[actualTable].item[ip].name = tac_neq;
                break;                
    
          }
      
    }
      //tacTable->list->item[ip].;
      
  /*break;
    
    }*/
  
  
    return 0;
}
