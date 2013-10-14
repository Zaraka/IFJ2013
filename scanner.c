#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#include "scanner.h"
#include "term.h"


FILE *file;
int row, column;

SToken getToken() {
    SToken resultToken;
    resultToken.column = 0;
    resultToken.row = 0; 
    resultToken.data = NULL;
    resultToken.type = TOKEN_TYPE.LEX_START;

    bool loadNext = true;

    while (loadNext) {
        int character = fgetc(file);
        switch (resultToken.type) {
            case TOKEN_TYPE.LEX_START:
                switch (character) {
                    case '+':
                        resultToken.type = TOKEN_TYPE.PLUS;
                        break;
                    case '-':
                        resultToken.type = TOKEN_TYPE.MINUS;
                        break;
                    case '*':
                        resultToken.type = TOKEN_TYPE.MUL;
                        break;
                    case '/':
                        resultToken.type = TOKEN_TYPE.DIV;
                        break;
                    case '%':
                        resultToken.type = TOKEN_TYPE.MODULO;
                        break;
                    case '=':
                        resultToken.type = TOKEN_TYPE.ASSIGN;
                        break;
                    case '!':
                        resultToken.type = TOKEN_TYPE.NOT;
                        break;
                    case '$':
                        resultToken.type = TOKEN_TYPE.IDENT_START;
                        break;
                    default:
                        if (isalpha(character)) {
                            //can be aKEYWORD
                            resultToken.type = TOKEN_TYPE.WORD_START;
                            resultToken.data = (char*) malloc(1);
                            if (resultToken.data == NULL) {
                                resultToken.type = TOKEN_TYPE.ERROR_INTER;
                                free(resultToken.data);
                                loadNext = false;
                            }
                            resultToken.data[0] = character;
                        } else {
                            resultToken.type = TOKEN_TYPE.ERROR;
                            loadNext = false;
                        }
                        break;
                }
                break;
            case TOKEN_TYPE.PLUS:
                switch (character) {
                    case '+':
                        resultToken.type = TOKEN_TYPE.INC;
                        loadNext = false;
                        break;
                    case '=':
                        resultToken.type = TOKEN_TYPE.ASSIGN_PLUS;
                        loadNext = false;
                        break;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case TOKEN_TYPE.MINUS:
                switch (character) {
                    case '-':
                        resultToken.type = TOKEN_TYPE.DEC;
                        loadNext = false;
                        break;
                    case '=':
                        resultToken.type = TOKEN_TYPE.ASSIGN_MINUS;
                        loadNext = false;
                    default:
                        loadNext = false;
                }
                break;
            case TOKEN_TYPE.MUL:
                switch (character) {
                    case '=':
                        resultToken.type = TOKEN_TYPE.ASSIGN_MUL;
                        loadNext = false;
                        break;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case TOKEN_TYPE.DIV:
                switch (character) {
                    case '=':
                        resultToken.type = TOKEN_TYPE.ASSIGN_DIV;
                        loadNext = false;
                        break;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case TOKEN_TYPE.IDENT_START:
                if (isalpha(character) || character == '_') {
                    resultToken.type = TOKEN_TYPE.IDENT;
                    resultToken.data = (char*) malloc(1);
                    if (resultToken.data == NULL) {
                        resultToken.type = TOKEN_TYPE.ERROR_INTER;
                        free(resultToken.data);
                        loadNext = false;
                    }
                    resultToken.data[0] = character;
                } else {
                    resultToken.type = TOKEN_TYPE.ERROR;
                    loadNext = false;
                }
                break;
            case TOKEN_TYPE.IDENT:
                if (isalnum(character) || character == '_') {
                    resultToken.data = (char*) realloc(resultToken.data, resultToken.dataSize + 1);
                    if (resultToken.data == NULL) {
                        resultToken.type = TOKEN_TYPE.ERROR_INTER;
                        free(resultToken.data);
                        loadNext = false;
                    }
                    resultToken.data[resultToken.dataSize] = character;
                } else {
                    loadNext = false;
                }
                break;
            case TOKEN_TYPE.WORD_START:
                if(isalpha(character)){
                    resultToken.data = (char*) realloc(resultToken.data, resultToken.dataSize + 1);
                    if (resultToken.data == NULL) {
                        resultToken.type = TOKEN_TYPE.ERROR_INTER;
                        free(resultToken.data);
                        loadNext = false;
                    }
                    resultToken.data[resultToken.dataSize] = character;
                } else if (character == '\0'){
                    //check if it is a keyword
                }else {
                    resultToken.type = TOKEN_TYPE.ERROR;
                }
                break;
        }
    }

    return resultToken;
}

int initScanner(const char* filename) {
    file = fopen(filename, "r");
    row = 0;
    column = 0;
}

void destroyScanner() {
    fclose(file);
}