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
        NIL = 3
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
=======
    
    
    /**
     * @param string from what term will create
     * @param type DATA_TYPE
     * @return initializited term
     */
    STerm initTerm(SString str, int type);
    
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

