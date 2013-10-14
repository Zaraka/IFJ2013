#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#ifndef SSTRING_H
#define	SSTRING_H

#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct s{
        char* string;
        int stringSize;
    } SString;

    SString stringInit(char* str);
    void stringDestroy(SString *string);
    
    int stringAddChar(SString *string, char ch);
    int stringRemoveChar(SString *string);
    
    SString get_string();
    
    int put_string(SString string, ...);
    
    int stringStrlen(SString string);
    
    int get_substring(SString string, SString *outString, int start, int stop);
    
    int find_string(SString source, SString look);
    
    int sort_string(SString *string);
    
    

#ifdef	__cplusplus
}
#endif

#endif	/* SSTRING_H */

