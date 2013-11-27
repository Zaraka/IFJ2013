#ifndef PARSER_H
#define	PARSER_H

#include "scanner.h"


#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct SASSItem {
        SToken token;
        //TODO data
        SASSItem *lItem;
        SASSItem *rItem;
    }SASSItem;
    
    typedef struct SASS {
        SASSItem *root;
    } SASS;


#ifdef	__cplusplus
}
#endif

#endif	/* PARSER_H */

