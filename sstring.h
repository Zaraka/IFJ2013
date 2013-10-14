#include <stdio.h>
#include <stdarg.h>

#ifndef SSTRING_H
#define	SSTRING_H

#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct s{
        char* string;
        int stringSize;
    } SString;

    SString stringInit(char ch);
    void stringDestroy(SString string);
    
    SString stringAddChar(SString string, char ch);
    SString stringRemoveChar(SString string);
    
    SString get_string();
    
    int put_string(SString string, ...);
    
    int strlen(char* ch);
    
    SString get_substring(SString string, int start, int stop);
    
    int find_string(SString source, SString look);
    
    SString sort_string(SString string);
    
    

#ifdef	__cplusplus
}
#endif

#endif	/* SSTRING_H */

