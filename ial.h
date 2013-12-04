#ifndef IAL_H
#define	IAL_H

#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sstring.h"

#ifdef	__cplusplus
extern "C" {
#endif
    
    typedef struct SString{
        char* string;
        int stringSize;
    } SString;
    
        SString makeHeap(SString string);
        
        SString maxHeapify(SString string, int father);
        
        SString swap(SString string, int father, int son);
                
        SString heapSort(SString string);
        
        int checkStr(int lenght, int actlenght, SString source, SString look);

        int boyerMoore(SString source, SString look);
        
#ifdef	__cplusplus
}
#endif

#endif	/* IAL_H */