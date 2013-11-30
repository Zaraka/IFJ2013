#include "parser.h"
#include "error_codes.h"

//Rules
int ruleStart(SToken token);
int ruleStList(SToken token);
int ruleStat(SToken token);
int ruleIfList(SToken token);
int ruleFuncList(SToken token);
int ruleIdList(SToken token);
int ruleAssignList(SToken token);
int ruleIdidList(SToken token);
int ruleItemList(SToken token);

int parse(const char* filename){
    if(!initScanner(filename)){
        return ERR_INTERNAL;
    }
    
    SToken token = getToken();
    int result = ruleStat(token);
    if(result != 0){
        return ERR_SYNTAX;
    }
    
    destroyScanner();
    return 0;
}

int testExpr(SToken token){
    return 0;
}

int ruleStart(SToken token) {
    if (token.type == LEX_PHP_START) {
        SToken token = getToken();
        return ruleStList(token);
    } else {
        return -1;
    }
}

int ruleStList(SToken token) {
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

int ruleStat(SToken token) {
    if (token.type == LEX_KEYWORD && strcmp(token.data.string, "if") == 0) {
        token = getToken();
        if (token.type == LEX_BRACKET_R_L) {
            //need to read exppersion here
        } else {
            return -1;
        }
    } else if (token.type == LEX_KEYWORD && strcmp(token.data.string, "while") == 0) {
        token = getToken();
        if (token.type == LEX_BRACKET_R_L) {
            //need to read exppersion here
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
    } else if(token.type == LEX_SEMICOLON) {
      token = getToken();
      return ruleStList(token);
    } else if(token.type == LEX_WORD){
        token = getToken();
        if(token.type == LEX_BRACKET_R_L){
            token = getToken();
            return ruleItemList(token);
        }
    } else {
        return -1;
    }
    return 0;
}

int ruleIfList(SToken token) {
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

int ruleFuncList(SToken token) {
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

int ruleIdList(SToken token) {
    if (token.type == LEX_IDENT) {
        return 0;
    } else {
        return -1;
    }
}

int ruleAssignList(SToken token) {
    //need to read exprresion here
    return 0;
}

int ruleIdidList(SToken token) {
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

int ruleItemList(SToken token) {
    //need to read exprresion here
    if (token.type == LEX_COMMA) {
        SToken token = getToken();
        return ruleItemList(token);
    } else if (token.type == LEX_BRACKET_R_R) {
        return 0;
    } else {
        return -1;
    }
}