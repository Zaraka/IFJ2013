#ifndef TERM_H
#define	TERM_H

#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "sstring.h"

#ifdef	__cplusplus
extern "C" {
#endif

    enum DATA_TYPE {
        INT = 0,
        REAL = 1,
        STRING = 2,
        NIL = 3,
        EMPTY = 4,
        BOOL = 5,
        FUNCTION
    };

    /*how to define null?
     * solved its nil!*/

    typedef union Data {
        int integer;
        double real;
        SString string;
        bool boolean;
    }Data;

    
    /**
     * data union that stores data
     * type what type of data is stored
     */
    typedef struct STerm {
        Data data;
        int type;
    } STerm;
    
    
    /**
     * @param string from what term will create
     * @param type DATA_TYPE
     * @return initializited term
     */
    STerm initTerm(STerm term);
    
    /**
     * 
     * @param size for newString what will be inicialized
     * @return allocated new string
     */
    STerm initNewString(int size);
    
    
    /**
     * will cleanup STerm
     */
    void destroyTerm(STerm term);
    
    bool boolval(STerm term);
    
    double doubleval(STerm term);
    
    int intval(STerm term);
    
    SString strval(STerm term);
    
    

#ifdef	__cplusplus
}
#endif

#endif	/* TERM_H */

