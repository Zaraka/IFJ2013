#ifndef SSTRING_H
#define	SSTRING_H

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "ial.h"

#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct SString{
        char* string;
        int stringSize;
    } SString;

    SString stringInit(char* str);
        
    void stringDestroy(SString *string);
        
    int stringAddChar(SString *string, char ch);
        
    int stringRemoveChar(SString *string);
    
    SString get_string(int *err_code);
    
    int put_string(SString string, ...);
    
    int stringStrlen(SString string);
    
    int get_substring(SString string, SString *outString, int start, int stop);
    
    int find_string(SString source, SString look);
    
    SString sort_string(SString string);
    
    int compare_strings(SString fir,SString sec);
    
    SString concate_string(SString fir,SString sec);
    

#ifdef	__cplusplus
}
#endif

#endif	/* SSTRING_H */

