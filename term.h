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
        BOOL = 4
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
<<<<<<< HEAD
<<<<<<< HEAD
=======
=======
>>>>>>> 237ce3a349ea73b4b0095d2f60c8cf68d30572dc
    
    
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

>>>>>>> init & destroy functions added
    
    bool boolval(STerm term);
    
    double doubleval(STerm term);
    
    int intval(STerm term);
    
    SString strval(STerm term);
    
    

#ifdef	__cplusplus
}
#endif

#endif	/* TERM_H */

