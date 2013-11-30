#ifndef PARSER_H
#define	PARSER_H

#include "scanner.h"


#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct SASSItem SASSItem;
    
    struct SASSItem {
        SToken token;
        //TODO data
        SASSItem *lItem;
        SASSItem *rItem;
    };
    
    typedef struct SASS {
        SASSItem *root;
    } SASS;
    
    int parse(const char* filename);
    
    enum NON_TERM {
        START,
        ST_LIST,
        STAT,
        IF_LIST,
        FUNC_LIST,
        ID_LIST,
        ASSIGN_LIST,
        IDID_LIST
    };

#ifdef	__cplusplus
}
#endif

#endif	/* PARSER_H */

