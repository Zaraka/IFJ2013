#ifndef PARSER_H
#define	PARSER_H

#include "scanner.h"


#ifdef	__cplusplus
extern "C" {
#endif

    typedef struct SASSItem SASSItem;
    
    enum ASS_TYPE{
        LEAF,
        TREE
    };
    
    struct SASSItem {
        SToken token;
        //TODO data
        int type;
        SASSItem *lItem;
        SASSItem *rItem;
    };
    
    typedef struct SASS {
        SASSItem *root;
    } SASS;
    
    SASSItem* createLeaf(SToken token);
    SASSItem* createTree(SToken token, SASSItem* left, SASSItem* right);
    
    //Will this be enough?
    SToken precAnalytics(SToken inputToken, int *result);
    
    int parse(const char* filename);
    
    /**
     * Well I don't really use this
     */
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

