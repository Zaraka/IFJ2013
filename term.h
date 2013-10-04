#ifndef TERM_H
#define	TERM_H

#include "string.h"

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
        Sstring string;
    };

    /**
     * data union that stores data
     * type what type of data is stored
     */
    typedef struct Term {
        Data data;
        int type;
    } Term;

    
    bool boolval(Term term);
    
    double doubleval(Term term);
    
    int intval(Term term);
    
    Sstring strval(Term term);
    
    

#ifdef	__cplusplus
}
#endif

#endif	/* TERM_H */

