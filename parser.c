#include "parser.h"
#include "error_codes.h"
#include "hash_table.h"

//Rules
int ruleStart(SToken token, SASSItem *tree);
int ruleStList(SToken token, SASSItem *tree);
int ruleStat(SToken token, SASSItem *tree);
int ruleIfList(SToken token, SASSItem *tree);
int ruleFuncList(SToken token, SASSItem *tree);
int ruleIdList(SToken token, SASSItem *tree);
int ruleAssignList(SToken token, SASSItem *tree);
int ruleIdidList(SToken token, SASSItem *tree);
int ruleItemList(SToken token, SASSItem *tree);

SHashtTable _globalTable, _functionsTable;

int parse(const char* filename) {
    if (!initScanner(filename)) {
        return ERR_INTERNAL;
    }
    
    //Parser should define Symbol table for functions and global symbol table

    SToken token = getToken();
    int result = ruleStat(token);
    if (result != 0) {
        return ERR_SYNTAX;
    }

    destroyScanner();
    return 0;
}

int testExpr(SToken token, SASSItem *tree) {
    if (token.type == LEX_IDENT || token.type == LEX_BRACKET_R_L) {
        return 1;
    } else {
        return 0;
    }
}

int ruleStart(SToken token, SASSItem *tree) {
    if (token.type == LEX_PHP_START) {
        SToken token = getToken();
        return ruleStList(token);
    } else {
        return -1;
    }
}

int ruleStList(SToken token, SASSItem *tree) {
    if (token.type == LEX_ENDOF) {
        return 0;
    } else if (token.type == LEX_KEYWORD && strcmp(token.data.string, "function") == 0) {
        SToken token = getToken();
        if (token.type == LEX_WORD) {
            token = getToken();
            if (token.type == LEX_BRACKET_R_L) {
                token = getToken();
                return ruleIdList(token);
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else if (token.type == LEX_IDENT || token.type == LEX_SEMICOLON || (token.type == LEX_KEYWORD && (strcmp(token.data.string, "return") == 0 || strcmp(token.data.string, "if") == 0 || strcmp(token.data.string, "while") == 0))) {
        int result = ruleStat(token);
        if (result == 0) {
            SToken token = getToken();
            ruleStList(token);
        } else {
            return result;
        }
    } else {
        return -1;
    }
    return 0;
}

int ruleStat(SToken token, SASSItem *tree) {
    if (token.type == LEX_KEYWORD && strcmp(token.data.string, "if") == 0) {
        token = getToken();
        if (token.type == LEX_BRACKET_R_L) {
            token = getToken();
            if (testExpr(token)) {
                //Call prec.
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else if (token.type == LEX_KEYWORD && strcmp(token.data.string, "while") == 0) {
        token = getToken();
        if (token.type == LEX_BRACKET_R_L) {
            if (testExpr(token)) {
                //Call prec.
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else if (token.type == LEX_IDENT) {
        token = getToken();
        if (token.type == LEX_ASSIGN) {
            token = getToken();
            return ruleAssignList(token);
        } else {
            return -1;
        }
    } else if (token.type == LEX_SEMICOLON) {
        token = getToken();
        return ruleStList(token);
    } else if (token.type == LEX_WORD) {
        token = getToken();
        if (token.type == LEX_BRACKET_R_L) {
            token = getToken();
            return ruleItemList(token);
        }
    } else {
        return -1;
    }
    return 0;
}

int ruleIfList(SToken token, SASSItem *tree) {
    if (token.type == LEX_BRACKET_C_R) {
        return 0;
    } else if (token.type == LEX_SEMICOLON) {
        SToken token = getToken();
        return ruleIfList(token);
    } else if (token.type == LEX_IDENT || token.type == LEX_SEMICOLON || (token.type == LEX_KEYWORD && (strcmp(token.data.string, "return") == 0 || strcmp(token.data.string, "if") == 0 || strcmp(token.data.string, "while") == 0))) {
        return ruleStat(token);
    } else {
        return -1;
    }
    return 0;
}

int ruleFuncList(SToken token, SASSItem *tree) {
    if (token.type == LEX_WORD) {
        SToken token = getToken();
        if (token.type == LEX_BRACKET_R_L) {
            token = getToken();
            return ruleItemList(token);
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

int ruleIdList(SToken token, SASSItem *tree) {
    if (token.type == LEX_IDENT) {
        return 0;
    } else {
        return -1;
    }
}

int ruleAssignList(SToken token, SASSItem *tree) {
    if (testExpr(token)) {
        //Call prec.
    } else {
        return -1;
    }
}

int ruleIdidList(SToken token, SASSItem *tree) {
    if (token.type == LEX_COMMA) {
        SToken token = getToken();
        if (token.type == LEX_BRACKET_R_L) {
            return 0;
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

int ruleItemList(SToken token, SASSItem *tree) {
    if (testExpr(token)) {
        //Call prec.
    } else if (token.type == LEX_COMMA) {
        SToken token = getToken();
        return ruleItemList(token);
    } else if (token.type == LEX_BRACKET_R_R) {
        return 0;
    } else {
        return -1;
    }
}

SASSItem* createLeaf(SToken token) {
    SASSItem* leaf = (SASSItem*) malloc(sizeof SASSItem);
    if(leaf == NULL){
        return NULL;
    } else {
        leaf->token = token;
        leaf->lItem = NULL;
        leaf->rItem = NULL;
        leaf->type = LEAF;
        return leaf;
    }
}

SASSItem* createTree(SToken token, SASSItem* left, SASSItem* right) {
    SASSItem* tree = (SASSItem*) malloc(sizeof SASSItem);
    if(tree == NULL){
        return NULL;
    } else {
        tree->token = token;
        tree->lItem = left;
        tree->rItem = right;
        tree->type = TREE;
        return tree;
    }
}

void destroySASSItem(SASSItem *item){
    if(item != NULL){
        //Destroy Token?
        free(item);
        item = NULL;
    }
}

SToken advGetToken(){
    SToken token = getToken();
    
    if(token.type == LEX_IDENT){
        //Handle Idents!
    } else if (token.type == LEX_WORD){
        //Handle functions
    }
}