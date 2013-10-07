#ifndef TERM_H
#define	TERM_H

#include "sstring.h"

#ifdef	__cplusplus
extern "C" {
#endif

    enum DATA_TYPE {
        INT = 0,
        REAL = 1,
        STRING = 2,
        NULL = 3
    };

    //how to define null?

    union Data {
        int integer;
        double real;
        SString string;
    };

    /**
     * data union that stores data
     * type what type of data is stored
     */
    typedef struct STerm {
        Data data;
        int type;
    } STerm;

    
    bool boolval(STerm term){
        if(term == True)
            return term;
        else
            return False;
    }
    
    double doubleval(STerm term);
    
    int intval(STerm term);
    
    SString strval(STerm term);
    
    

#ifdef	__cplusplus
}
#endif

#endif	/* TERM_H */

