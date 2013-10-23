/* 
 * File:   test_scanner.c
 * Author: nikita.vanku
 *
 * Created on October 15, 2013, 12:54 PM
 */

#include <stdio.h>
#include <stdlib.h>

#include "scanner.h"


void printToken(SToken token){
    if(token.type == LEX_INT || token.type == LEX_DOUBLE || token.type == LEX_STRING || token.type == LEX_IDENT || token.type == LEX_KEYWORD || token.type == LEX_WORD){
        printf("TYPE %s DATA SIZE %d DATA %s ROW %d COLUMN %d\n", getTokenType(token.type), token.data.stringSize, token.data.string, token.row, token.column);
        for(int i = 0; i < stringStrlen(token.data);i++){
            printf("'%c' ", token.data.string[i]);
        }
        if(token.data.string[stringStrlen(token.data)] != '\0'){
            printf("String not ended!\n");
        }
        //put_string(token.data, NULL);
        printf("\n");
    } else {
        printf("TYPE %s ROW %d COLUMN %d\n", getTokenType(token.type), token.row, token.column);
    }
}

/*
 * 
 */
int main(int argc, char** argv) {
    
    if(argc < 2){
        fprintf(stderr, "Not enough parameters");
        //writeUsage();
        return 99;
    }

    /**
    initScanner(argv[1]);

    SToken token;
    do {
        token = getToken();
        printToken(token);
    } while (token.type != LEX_ENDOF);
    
    destroyScanner();
    */
    
    SString hello_world = stringInit("Hello World!");
    //SString look = stringInit("I dont know!");
    get_substring(hello_world, &hello_world, 6, 10);
    put_string(hello_world, NULL);
    //printf("size %d '%s'\n", look.stringSize, look.string);
    //put_string(look, NULL);

    stringDestroy(&hello_world);
    //stringDestroy(&look);
    return (EXIT_SUCCESS);
}

