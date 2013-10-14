#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#include "scanner.h"
#include "sstring.h"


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
                    case '<':
                        resultToken.type = TOKEN_TYPE.LESS_THAN;
                        break;
                    case '>':
                        resultToken.type = TOKEN_TYPE.MORE_THAN;
                        break;
                    case '?':
                        resultToken.type = TOKEN_TYPE.QUESTION;
                        break;
                    default:
                        if (isalpha(character)) {
                            //can be aKEYWORD
                            resultToken.type = TOKEN_TYPE.WORD_START;
                            resultToken.data = stringInit(character);
                        } else if (isdigit(character)) {
                            resultToken.type = TOKEN_TYPE.INT;
                            resultToken.data = stringInit(character);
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
            case TOKEN_TYPE.NOT:
                switch (character) {
                    case '=':
                        resultToken.type = TOKEN_TYPE.NOT_EQUAL;
                        loadNext = false;
                        break;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case TOKEN_TYPE.LESS_THAN:
                switch (character) {
                    case '=':
                        resultToken.type = TOKEN_TYPE.LESS_E_THAN;
                        loadNext = false;
                        break;
                    case '?':
                        resultToken.type = TOKEN_TYPE.PHP_START;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case TOKEN_TYPE.MORE_THAN:
                switch (character) {
                    case '=':
                        resultToken.type = TOKEN_TYPE.MORE_E_THAN;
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
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else {
                    resultToken.type = TOKEN_TYPE.ERROR;
                    loadNext = false;
                }
                break;
            case TOKEN_TYPE.IDENT:
                if (isalnum(character) || character == '_') {
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else {
                    loadNext = false;
                }
                break;
            case TOKEN_TYPE.WORD_START:
                if (isalpha(character)) {
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else if (character == '\0') {
                    //check if it is a keyword
                } else {
                    loadNext = false;
                }
                break;
            case TOKEN_TYPE.INT:
                if (isdigit(character)) {
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else if (character == '.') {
                    resultToken.type = TOKEN_TYPE.DOUBLE;
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else {
                    loadNext = false;
                }
                break;
            case TOKEN_TYPE.DOUBLE:
                if (isdigit(character)) {
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else {
                    loadNext = false;
                }
                break;
            case TOKEN_TYPE.QUESTION:
                switch (character) {
                    case '>':
                        resultToken.type = TOKEN_TYPE.PHP_END;
                        loadNext = false;
                        break;
                    default:
                        resultToken.type = TOKEN_TYPE.ERROR;
                        loadNext = false;
                }
                break;
        }
    }

    return resultToken;
}

bool initScanner(const char* filename) {
    file = fopen(filename, "r");
    if (file == NULL) {
        return false;
    }
    row = 0;
    column = 0;
    return true;
}

void destroyScanner() {
    fclose(file);
}