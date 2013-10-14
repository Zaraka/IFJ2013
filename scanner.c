#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#include "scanner.h"
#include "sstring.h"


FILE *file;
int _row, _column;

SToken getToken() {
    SToken resultToken;
    resultToken.column = 0;
    resultToken.row = 0; 
    //resultToken.data = NULL;
    resultToken.type = LEX_START;

    bool loadNext = true;

    while (loadNext) {
        int character = fgetc(file);
        switch (resultToken.type) {
            case LEX_START:
                switch (character) {
                    case '+':
                        resultToken.type = PLUS;
                        break;
                    case '-':
                        resultToken.type = MINUS;
                        break;
                    case '*':
                        resultToken.type = MUL;
                        break;
                    case '/':
                        resultToken.type = DIV;
                        break;
                    case '%':
                        resultToken.type = MODULO;
                        break;
                    case '=':
                        resultToken.type = ASSIGN;
                        break;
                    case '!':
                        resultToken.type = NOT;
                        break;
                    case '$':
                        resultToken.type = IDENT_START;
                        break;
                    case '<':
                        resultToken.type = LESS_THAN;
                        break;
                    case '>':
                        resultToken.type = MORE_THAN;
                        break;
                    case '?':
                        resultToken.type = QUESTION;
                        break;
                    case EOF:
                        resultToken.type = ENDOF;
                        loadNext = false;
                        break;
                    case '\n':
                        resultToken.type = NEWLINE;
                        loadNext = false;
                        break;
                    default:
                        if (isalpha(character)) {
                            //can be a KEYWORD
                            resultToken.type = WORD_START;
                            resultToken.data = stringInit(character);
                        } else if (isdigit(character)) {
                            resultToken.type = INT;
                            resultToken.data = stringInit(character);
                        } else {
                            resultToken.type = ERROR;
                            loadNext = false;
                        }
                        break;
                }
                break;
            case PLUS:
                switch (character) {
                    case '+':
                        resultToken.type = INC;
                        loadNext = false;
                        break;
                    case '=':
                        resultToken.type = ASSIGN_PLUS;
                        loadNext = false;
                        break;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case MINUS:
                switch (character) {
                    case '-':
                        resultToken.type = DEC;
                        loadNext = false;
                        break;
                    case '=':
                        resultToken.type = ASSIGN_MINUS;
                        loadNext = false;
                    default:
                        loadNext = false;
                }
                break;
            case MUL:
                switch (character) {
                    case '=':
                        resultToken.type = ASSIGN_MUL;
                        loadNext = false;
                        break;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case DIV:
                switch (character) {
                    case '=':
                        resultToken.type = ASSIGN_DIV;
                        loadNext = false;
                        break;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case NOT:
                switch (character) {
                    case '=':
                        resultToken.type = NOT_EQUAL;
                        loadNext = false;
                        break;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case LESS_THAN:
                switch (character) {
                    case '=':
                        resultToken.type = LESS_E_THAN;
                        loadNext = false;
                        break;
                    case '?':
                        resultToken.type = PHP_START;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case MORE_THAN:
                switch (character) {
                    case '=':
                        resultToken.type = MORE_E_THAN;
                        loadNext = false;
                        break;
                    default:
                        loadNext = false;
                        break;
                }
                break;
            case IDENT_START:
                if (isalpha(character) || character == '_') {
                    resultToken.type = IDENT;
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else {
                    resultToken.type = ERROR;
                    loadNext = false;
                }
                break;
            case IDENT:
                if (isalnum(character) || character == '_') {
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else {
                    loadNext = false;
                }
                break;
            case WORD_START:
                if (isalpha(character)) {
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else if (character == '\0') {
                    //check if it is a keyword
                } else {
                    loadNext = false;
                }
                break;
            case INT:
                if (isdigit(character)) {
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else if (character == '.') {
                    resultToken.type = DOUBLE;
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else {
                    loadNext = false;
                }
                break;
            case DOUBLE:
                if (isdigit(character)) {
                    resultToken.data = stringAddChar(resultToken.data, character);
                } else {
                    loadNext = false;
                }
                break;
            case QUESTION:
                switch (character) {
                    case '>':
                        resultToken.type = PHP_END;
                        loadNext = false;
                        break;
                    default:
                        resultToken.type = ERROR;
                        loadNext = false;
                }
                break;
        }
        
        resultToken.row = _row;
        resultToken.column = _column;
        
        //lets update global vars and tokens data
        if(resultToken.type == NEWLINE){
            _row++;
            _column = 0;
        } else {
            _column++;
        }
    }

    return resultToken;
}

bool initScanner(const char* filename) {
    file = fopen(filename, "r");
    if (file == NULL) {
        return false;
    }
    _row = 0;
    _column = 0;
    return true;
}

void destroyScanner() {
    fclose(file);
}