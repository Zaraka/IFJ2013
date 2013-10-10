#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


#include "io.h"

int fgetword(char *s, int max, FILE *f){
    char c;
    unsigned i=0;
    
    while((c=fgetc(f)) != EOF){
        if(i==0){
            while(isspace(c) != 0){
                    c=fgetc(f);
                }
        }
        if(isspace(c) != 0){
            break;
        }
        if(i == max-1){
            while(isspace(c) == 0)
                c=fgetc(f);
            break;
        }
        
        s[i]=c;
        i++;
    }
    if(c == EOF)
        return EOF;
    s[i]='\0';
    return i;
}
